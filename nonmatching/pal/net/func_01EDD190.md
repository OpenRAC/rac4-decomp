# func_01EDD190 PAL near miss

No draft was compiled. The transmitted stack record can contain unwritten bytes.

Stock verdict: No candidate compiled.

No candidate compiled. The routine sends 0x1FC bytes of a stack record through 01ED5DD0, whose assembly forwards the supplied byte count and data pointer. Retail initializes the header and a short text field. The initial data area is filled only conditionally, the taken path can copy less than the entire area, and the optional callback can be absent (01EDD22C). The final bytes following the text field are also unwritten on the no-callback path. A defensible candidate cannot reproduce these paths with an uninitialized local object. To reopen the match, establish an unconditional producer or a downstream serialization contract that excludes the unwritten bytes. Otherwise explicit initialization would be a behavior-changing reconstruction and should be considered separately. Main-only PAL body.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EDD190 --where
```
