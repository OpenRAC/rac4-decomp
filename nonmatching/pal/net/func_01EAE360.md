# `func_01EAE360` PAL attempt

Stopped before compilation.

The 256-byte permutation initializer uses two dead register writes, an explicit materialization sequence and empty delay slots. The 4-byte seed and 64-byte key passes were identified, but plain C does not explain the handwritten register setup.

Locate the retail catalogue entry from the clone root:

```sh
python3 tools/check_func.py --version pal --where func_01EAE360
```
