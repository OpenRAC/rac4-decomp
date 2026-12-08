# `func_01EB31D8` PAL attempt

Stopped before compilation.

The record is cleared before the null check. The allocator explicitly writes a null result on failure. Prove allocation success on every reachable path or find a defined reconstruction before retrying. The canonical D_0016819C load points to PAL 0x0016821C.

Locate the retail catalogue entry from the clone root:

```sh
python3 tools/check_func.py --version pal --where func_01EB31D8
```
