# func_01EE74F0 PAL follow-up

Best current attempt p1.c, stock BYTES 2/304 (2 words). The final virtual dispatch loads the table through v1 at +0x100/+0x108, while retail uses v0 for both loads. The void-expression return and the two caller-save/expensive-optimization profile changes produced the same raw body (body-hashes.json), so this is a repeated compiler tie. Turning off scheduling changed earlier working code to 50/304 or 26/304 off. p1.proof.json verifies all seven relocations in PAL main and frontbin, including the canonical diagnostic filename. All 49 PAL physical net.text copies have previously been shown identical.

The matching declaration for func_01EE98D8 is reused. Each nonnull registry element still needs a compatible virtual table and live receiver for slots +0x18/+0x20/+0x28. The archived nearby visitor uses a separate leading-table layout, so it does not establish these method signatures. Keep this as a near until provider construction and callback signatures can be corroborated.

Reproduce the retained C draft from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EE74F0__pal nonmatching/pal/net/func_01EE74F0.c --diff
```
