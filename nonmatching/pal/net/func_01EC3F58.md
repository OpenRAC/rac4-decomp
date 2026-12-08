# `func_01EC3F58` PAL attempt

Stopped before compilation.

The 364-byte catalogue span contains two independent stack frames and returns. The first body ends before the separate prologue at 0x01EC3FF8. Correct the boundary before compiling the two entries independently.

Locate the retail catalogue entry from the clone root:

```sh
python3 tools/check_func.py --version pal --where func_01EC3F58
```
