# func_01EEF414 PAL follow-up

The corrected source received one stock archive check and measured SIZE 652/660. The earlier 18/660 score and its relocation results apply only to the experimental draft with extra operands.

Uses the provider arities for 01EEF28C, 01F09218 and 01EF072C and applies the evidenced signed option-word contract.

Stopped after p3, p4 and p7 produced identical 660-byte code (SHA-256 a661c584dfa73b7c6919830579438d48590798ee7870f72599fdab6ae6ee47cc). Best measured p5 is BYTES 18/660 (10 words), improved from the retained 128/660. Loading the selected-channel word before branching and separating the callback argument setup keeps all calls at retail offsets. The remaining words are swapped a0/a1 preparation around 01EEF28C, and two selected-address lw/branch-register and normal versus likely branch differences. Stock audits on p5 check 27/27 in PAL main and frontbin, with no mismatches or unresolved refs. All 49 PAL NET copies are byte-identical.
p5 still models the extra machine-call operands explicitly and is not landing-ready. PAL 01EEF28C never reads the third operand, 01F09218 overwrites incoming a1 before it reads it, and 01EF072C ignores its argument and returns one. Corrected uncompiled faithful.c follows the compiled provider arities and uses a signed option word with the correct unsigned range check. The module, router, options, and anonymous clock callback views still need one shared provider-backed contract; the two channel objects must be valid after a returning diagnostic. To unblock, recover a compiler source form that keeps the selected-address test in v0 and the later argument reload in a1 without barriers, then reconcile the shared call/callback interface.

Reproduce from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EEF414 nonmatching/pal/net/func_01EEF414.c --diff
```
