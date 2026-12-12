/* Not matching yet: BYTES 22/176 (tools/try_func.py func_01EBA5D0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
typedef struct {
    u8 f0;
    u8 f1;
    u8 b;
    u8 f3;
} Type1;

extern s32 func_01EBC2E8(void *, void *, u16);

/* Claims slot `slot` of entry b's table (when the owner's current slot is set and `slot` is free), counts it and registers it with func_01EBC2E8. */
s32 func_01EBA5D0(u8 *owner, u16 slot, Type1 *input) {
    Type1 packet;
    u8 *entries;
    u8 *entry;
    void **table;
    u16 idx;
    u32 i;
    s32 r;

    if (owner == 0) {
        return 2;
    }
    entries = *(u8 **)(owner + 0x188);
    packet = *input;
    idx = *(u16 *)(owner + 0x1A4);
    if (entries != 0) {
        i = packet.b;
        entry = (u8 *)((((i << 1) + i) << 3) + (u32)entries);
        table = *(void ***)entry;
        if (table[idx] != 0 && table[slot] == 0) {
            table[slot] = *(u8 **)(owner + 0x184) + slot * 0x50;
            *(s32 *)(entry + 0x10) += 1;
            r = func_01EBC2E8(owner, entry, idx);
            if (r != 0) {
                return r;
            }
        }
    }
    return 0;
}
