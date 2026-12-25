#include "common.h"

extern void func_00158568(void);
extern void func_004F2530(const void *request, s32 *result, u32 destination, u32 size);
extern u8 D_001D2200[];
extern u8 *D_0023AB20[];
extern s32 D_00328890[];
extern s32 D_003288D0[];
extern s32 D_00328910[];

/* Loads a list of banks, probably sound banks, into consecutive addresses from 0x5040 and
   records each one's handle. With no list it loads the first count banks. */
void func_004F3220(s32 bank_count, s32 *bank_ids)
{
    s32 order[16];
    u8 *base = D_0023AB20[0];
    u8 *data = base + *(s32 *)(base + 8);
    s32 i;
    u32 address;
    s32 *offsets;
    u8 *entries;
    u8 *hdr;

    for (i = 15; i >= 0; i--) {
        D_003288D0[15 - i] = -1;
        D_00328910[15 - i] = -1;
    }
    if (bank_ids == 0) {
        for (i = 0; i < bank_count; i++) {
            order[i] = i;
        }
        bank_ids = order;
    }
    address = 0x5040;
    hdr = D_001D2200;
    *(u32 *)(hdr + 0x29C) = 0xFFFFFFFF;
    i = 0;
    if (bank_count > 0) {
    offsets = (s32 *)(base + 0xB4);
    entries = data + 0x18;
    do {
        s32 bank_id = bank_ids[i];
        s32 off;
        s32 size;
        s32 o4;
        D_003288D0[bank_id] = i;
        o4 = bank_id * 4;
        off = *(s32 *)((u8 *)offsets + o4);
        size = *(s32 *)(entries + off + 0x2C);
        func_004F2530(data + off, &D_00328890[i], address, size);
        address += size;
        i++;
    } while (i < bank_count);
    }
    func_00158568();
}
