# `func_01EADE5C` PAL attempt

Stopped before compilation.

The limb multiply stages products in a 512-byte scratch area. The existing zeroing helper covers only the clear loop, while inconsistent register-copy forms, reuse of a scalar spill slot as the array base, and explicit loop delay handling indicate a handwritten body.

Locate the retail catalogue entry from the clone root:

```sh
python3 tools/check_func.py --version pal --where func_01EADE5C
```
