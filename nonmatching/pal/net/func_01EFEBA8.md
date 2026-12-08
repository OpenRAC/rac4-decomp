# func_01EFEBA8 PAL near miss

The compiled drafts rely on unverified non-null and name-size preconditions for dereferences and an unbounded copy.

Best compiled investigation draft: SIZE ours 404 / disc 412.

p4.c gives SIZE ours 404 / disc 412. The typed 0x184-byte groups capture 64 member pointers, an 0x80-byte name and the per-group count. In the new-group path, registration increments the registry's +0xB4 count; the older draft incorrectly increments the registrant's field. p8 reaches 412 bytes but its smaller 0x40 frame and its row/index registers differ from retail's 0x50 frame and independent offsets. EFC callbacks are not involved; this specifically needs the registrant's +0xB0 vtable and +0x3C name provider contract. A nonnull object and valid bounded name are entry preconditions because logging neither guards the dereference nor bounds the original string copy. D_0019DA58 at PAL 0019DAD8 is independently corroborated by the related retained registrar draft. Reconcile the prefix view with the shared NetworkRegistry definition and prove the provider/name invariant before landing.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EFEBA8__pal --where
```
