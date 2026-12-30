import { readFile } from 'node:fs/promises';
import { createHash, pbkdf2 } from 'node:crypto';
import { promisify } from 'node:util';
import { Worker, isMainThread, parentPort, workerData } from 'node:worker_threads';
import { getHeapStatistics } from 'node:v8';
import { monitorEventLoopDelay, performance } from 'node:perf_hooks';
import { setTimeout as sleep } from 'node:timers/promises';

const derive = promisify(pbkdf2);

async function execution() {
    function square(value) { return value * value; }
    let sum = 0;
    for (let i = 1; i <= 100; i++) sum += square(i);
    return { node: process.version, v8: process.versions.v8, sum };
}

async function memory() {
    const before = process.memoryUsage();
    const retained = Array.from({ length: 10000 }, (_, i) => ({ index: i }));
    const after = process.memoryUsage();
    return { before, after, heap: getHeapStatistics(), retained: retained.length };
}

async function eventLoop() {
    const order = ['sync'];
    await new Promise(resolve => {
        queueMicrotask(() => order.push('microtask'));
        Promise.resolve().then(() => order.push('promise'));
        setTimeout(() => { order.push('timer'); resolve(); }, 0);
    });
    return { order };
}

async function io() {
    const input = new URL(import.meta.url);
    const bytes = await readFile(input);
    return { libuv: process.versions.uv, bytes: bytes.length,
        sha256: createHash('sha256').update(bytes).digest('hex') };
}

function workerResult() {
    return new Promise((resolve, reject) => {
        const worker = new Worker(new URL(import.meta.url), { workerData: 100 });
        let value;
        worker.once('message', message => { value = message; });
        worker.once('error', reject);
        worker.once('exit', code => {
            if (code !== 0 || value === undefined) reject(new Error('worker failed'));
            else resolve(value);
        });
    });
}

async function workers() {
    const [sum, key] = await Promise.all([
        workerResult(), derive('educational', 'fixed-test-salt', 1000, 16, 'sha256')
    ]);
    return { workerSum: sum, threadPoolBytes: key.length };
}

async function diagnostics() {
    const histogram = monitorEventLoopDelay({ resolution: 10 });
    histogram.enable();
    const start = performance.eventLoopUtilization();
    try {
        await sleep(80);
        const usage = performance.eventLoopUtilization(start);
        return { utilization: usage.utilization, count: Number(histogram.count),
            meanNs: Number.isFinite(histogram.mean) ? histogram.mean : null,
            maxNs: histogram.max };
    } finally {
        histogram.disable();
    }
}

if (!isMainThread) {
    let sum = 0;
    for (let i = 1; i <= workerData; i++) sum += i * i;
    parentPort.postMessage(sum);
} else {
    const modes = new Map([
        ['execution', execution], ['memory', memory], ['event-loop', eventLoop],
        ['io', io], ['workers', workers], ['diagnostics', diagnostics]
    ]);
    try {
        const mode = modes.get(process.argv[2]);
        if (process.argv.length !== 3 || !mode) throw new Error('Usage: node runtime.mjs execution|memory|event-loop|io|workers|diagnostics');
        console.log(JSON.stringify(await mode(), null, 2));
    } catch (error) {
        console.error(error.message);
        process.exitCode = 1;
    }
}
