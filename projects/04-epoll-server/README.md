# Epoll Line Echo Server

```bash
build/presets/gcc-debug/bin/epoll_server 0 1
```

Arguments: port (0 selects an ephemeral port) and number of completed requests.
The server prints its port. In another terminal, substitute that port:

```bash
printf 'hello\n' | nc 127.0.0.1 PORT
```

The service binds only to loopback. Each connection receives one bounded
newline-terminated request, echoes it, then closes. Nonblocking I/O handles
partial reads and writes; epoll provides readiness. Client count and request
size are bounded and the server exits on idle timeout. No authentication,
TLS, public exposure or production load handling is provided. A test opens two
concurrent connections and fragments one request.
