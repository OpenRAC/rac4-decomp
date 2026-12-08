# `func_01EAD714` PAL attempt

Stopped before compilation.

The 128-word right shift is a leaf with explicit quadword preservation of caller-saved registers and reloads the input pointer from the saved a0 slot. Stock C could not reproduce that convention; investigate assembly retention.

Locate the retail catalogue entry from the clone root:

```sh
python3 tools/check_func.py --version pal --where func_01EAD714
```
