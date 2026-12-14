# Browser version

`index.html` runs the same C files in a web browser: just open it (double-click).

It was built by compiling the project to WebAssembly with zig:

```
zig cc -target wasm32-wasi -Os -s -Dsystem=wasm_system -include web/shim.h -I. -o router.wasm *.c web/shim.c
```

`shim.c` only replaces `system("cls")` (which doesn't exist in a browser) and makes
the output unbuffered. `runner.js` gives the program its keyboard input and shows
its output. The wasm file is embedded in `index.html`.
