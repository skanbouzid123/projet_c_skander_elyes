// Runs the C program (WASI) with the lines typed so far. Each read gives one line
// and echoes it, like a real terminal. When input runs out, execution stops.
function runRouter(module, lines) {
  let out = "", idx = 0, mem;
  const dec = new TextDecoder(), enc = new TextEncoder();
  class Stop extends Error {}
  class Exit extends Error {}
  const u32 = () => new DataView(mem.buffer);
  const wasi = {
    fd_write(fd, iovs, n, nw) {
      const v = u32(); let total = 0;
      for (let i = 0; i < n; i++) {
        const p = v.getUint32(iovs + i * 8, true), l = v.getUint32(iovs + i * 8 + 4, true);
        out += dec.decode(new Uint8Array(mem.buffer, p, l)); total += l;
      }
      v.setUint32(nw, total, true); return 0;
    },
    fd_read(fd, iovs, n, nr) {
      if (idx >= lines.length) throw new Stop();
      const bytes = enc.encode(lines[idx] + "\n");
      out += lines[idx] + "\n"; idx++;
      const v = u32(); let off = 0;
      for (let i = 0; i < n && off < bytes.length; i++) {
        const p = v.getUint32(iovs + i * 8, true), l = v.getUint32(iovs + i * 8 + 4, true);
        const k = Math.min(l, bytes.length - off);
        new Uint8Array(mem.buffer, p, k).set(bytes.subarray(off, off + k)); off += k;
      }
      v.setUint32(nr, off, true); return 0;
    },
    fd_fdstat_get(fd, buf) { const v = u32(); v.setUint8(buf, 2); v.setUint16(buf + 2, 0, true); v.setBigUint64(buf + 8, 0n, true); v.setBigUint64(buf + 16, 0n, true); return 0; },
    fd_seek() { return 70; }, fd_close() { return 0; },
    proc_exit() { throw new Exit(); },
  };
  const inst = new WebAssembly.Instance(module, { wasi_snapshot_preview1: wasi });
  mem = inst.exports.memory;
  let finished = false;
  try { inst.exports._start(); finished = true; }
  catch (e) { if (e instanceof Exit) finished = true; else if (!(e instanceof Stop)) throw e; }
  return { out, finished };
}
if (typeof module !== "undefined") module.exports = runRouter;
