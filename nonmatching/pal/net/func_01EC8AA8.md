# func_01EC8AA8 PAL near miss

Stopped before compilation under the joined-body rule. The 856-byte PAL catalogue extent contains two independently installed handlers. The 256-byte first body at 01EC8AA8 has its own 0x50-byte frame and complete return; all later blocks in that first handler return through its own epilogue. The succeeding 600-byte body at 01EC8BA8 starts a separate 0x28B0-byte frame and has a separate epilogue and return. Dispatcher 01EC5A10 selects a distinct function pointer for each address.

The first handler's +0xBC callback receives context, key, a pointer to three widened halfwords, and a count. The second calls the same slot for each selected element and has distinct buffer and input-span requirements. The shared slot is installed from options +0x54 by 01EC4318. A future catalogue split must derive both sizes and preserve both dispatch entries across the duplicated PAL NET sections before attempting typed C for either. No candidate retained.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EC8AA8 --where
```
