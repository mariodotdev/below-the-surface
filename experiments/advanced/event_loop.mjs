import { setTimeout as sleep } from 'node:timers/promises';

const [mode, raw] = process.argv.slice(2);
const count = Number(raw);
if (process.argv.length !== 4 || !['idle', 'work'].includes(mode) ||
    !/^[1-9][0-9]*$/.test(raw ?? '') || !Number.isSafeInteger(count) || count > 10000) {
    console.error('Usage: node event_loop.mjs idle|work samples');
    process.exitCode = 1;
} else {
    console.log('elapsed_ns');
    for (let i = 0; i < count; i++) {
        const start = process.hrtime.bigint();
        const timer = sleep(1);
        if (mode === 'work') {
            const end = start + 2_000_000n;
            while (process.hrtime.bigint() < end) { /* deliberate bounded synchronous work */ }
        }
        await timer;
        console.log(String(process.hrtime.bigint() - start));
    }
}
