# func_01EC85B8 PAL near miss

Verdict: input extent and callback contract unresolved. No candidate was
compiled for the 560-byte function.

01EC5888 checks the outer record extent before forwarding it to 01EC5A10.
The latter calls 01EC85B8 with that total extent, the session context, the
record kind, and the input pointer. The decoders 01EA9800 and 01EA9850 copy
fixed-width fields and have no input extent parameter. The body's available
length tests do not establish that each selected header field, payload span,
or count-derived list is readable before use. The count-derived copy also
requires an independent bound against its automatic destination. The input
cursor comparison does not establish either bound.

The session callback at +0xB8 receives two borrowed stack buffers, their
counts, and the record subtype. The session lookup after the callback confirms
that the callback can change session state. Verify how its providers interpret
zero lengths, that they use only the initialized extents, and that they consume
the buffers synchronously. A defined reconstruction requires verified producer
limits or explicit extent checks before field reads and copies. Physical copy
identity recorded in the packet does not establish those contracts.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EC85B8 --where
```
