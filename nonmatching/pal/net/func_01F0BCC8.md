# func_01F0BCC8 PAL follow-up

The selected investigation draft stores the document and class address as words at +0x00 and +0xA0. Stock verdict BYTES 6/260 (two words differ). The highlight-default store and the document load appear in opposite order at +0x6C and +0x7C. This is a scheduling difference outside the relocation fields.

Eight variants exhausted the budget. The document snapshots in p1 and p2 yielded BYTES 18/260 and 12/260 respectively. The explicit color field pointer in p3 grew the body to 264 bytes. The pointer view in p4 yielded BYTES 6/260. The aggregate color assignment in p5 grew it to 296 bytes. The ABI storage corrections in p6 retained the p4 result. Storing the text default before the highlight default in p7 and qualifying both defaults in p8 each yielded BYTES 10/260.

The allocation path through func_01F0BB00 supplies a 0xC8-byte record and passes three arguments. func_01EF382C initializes its document word at +0x00, and func_01F0BBF8 initializes the record defaults. The parse helpers receive literal keys and output addresses. func_01EF339C stores a word through its output argument at +0xA0. The optional child string is passed to the in-place func_01F06988 only when present and nonzero. The reconstruction relies on live record storage, a valid parse context, the default initializer's field coverage, and writable NUL-terminated child text. Several linked declarations still expose addresses as 32-bit words. Their shared C types need confirmation before integration.

The scratch relocation audit records 20 successful relocation checks each for physical main and frontbin after seven proposed bindings were supplied to the checker in memory. The stock maps lack the six literal keys and resolve the method table to the wrong address. The proposed PAL method-table binding also agrees with func_01F0BC60. The audit verified another 47 identical physical NET copies. The candidate remains nonmatching.

The established archive C is preserved. Its original relocation caveats still apply. The proposed font and display-length key identities must stay distinct from the separate 01F0AAC8 storage.

Reproduce the retained C draft from the clone root.

```sh
python3 tools/check_func.py --version pal func_01F0BCC8__pal nonmatching/pal/net/func_01F0BCC8.c --diff
```
