# `func_01EAD840` PAL attempt

Stopped before compilation.

The 128-word left shift uses a handwritten frame preserving a0-a3 and t0-t1 in quadwords, with empty loop delay slots. Stock C could not reproduce that convention; investigate assembly retention.

Locate the retail catalogue entry from the clone root:

```sh
python3 tools/check_func.py --version pal --where func_01EAD840
```
