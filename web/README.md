# Web application (PacketFlow)

`app.html` is the web application: open it in a browser (double-click).
You enter the packet ID, its urgency and its data, then transmit packets.

The logic is not rewritten in JavaScript: `api.c` is a small bridge that calls
our functions (`push`, `pop`, `enqueue`, `dequeue`...), and it is compiled with
`stack.c`, `queue.c` and `packet.c` to WebAssembly, embedded in the page:

```
zig cc -target wasm32-wasi -mexec-model=reactor -Os -s -Wl,--export=api_init ... -o engine.wasm web/api.c stack.c queue.c packet.c
```

`index.html` is the older version: the console program itself running in the browser.

## Console version (index.html)

`index.html` runs the same C files in a web browser: just open it (double-click).

It was built by compiling the project to WebAssembly with zig:

```
zig cc -target wasm32-wasi -Os -s -Dsystem=wasm_system -include web/shim.h -I. -o router.wasm *.c web/shim.c
```

`shim.c` only replaces `system("cls")` (which doesn't exist in a browser) and makes
the output unbuffered. `runner.js` gives the program its keyboard input and shows
its output. The wasm file is embedded in `index.html`.
