/* PAL SCES_532.85 near miss.
 * SIZE 468/472. A pointer increment occupies the first return delay slot and the following loop loses its alignment nop.
 * Reproduce: python3 tools/check_func.py --version pal func_L14_003E9C98 nonmatching/pal/l14_ghost_station/func_L14_003E9C98.c --diff
 */
#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

extern u8 *D_00362C78[];
extern s16 *D_00288C60[];
extern u8 *D_00222894;
extern s32 D_00222794;
s32 D_002228E0 = 0;
extern s32 func_L14_003E9B90(u8 *, void *);
extern u8 *func_0047DE20(void);
extern void func_L01_005A56E8(s32);
extern s32 func_0047C378(Quadword, s32);

/* Scan the moby's linked lists and region, returning 1 when one accepts it. */
s32 func_L14_003E9C98(u8 *moby) {
    u8 **slot;
    u8 *entry;
    u8 *vars;
    u8 *block;
    u8 *region;
    u8 *obj;
    s16 *list;
    s32 i;
    s32 index;
    s32 count;
    u32 object;

    vars = *(u8 **)(moby + 0xAC);
    slot = D_00362C78;
    entry = slot[0];
    for (i = 0; i < 10; i++) {
        if (entry != 0) {
            if (func_L14_003E9B90(moby, *(void **)(entry + 0x2EF0)) != 0) {
                return 1;
            }
        }
        slot += 1;
        entry = slot[0];
    }
    for (i = 0; i < 4; i++) {
        block = func_0047DE20();
        entry = *(u8 **)(block + (i << 2) + 0x1D0);
        if (entry != 0 && func_L14_003E9B90(moby, entry) != 0) {
            return 1;
        }
    }
    index = *(s32 *)(vars + 0xC);
    if (index >= 0) {
        list = D_00288C60[index];
        for (;;) {
            index = *(s32 *)(vars + 0xC);
            if ((index & 0xFF) == 0xFF) {
                break;
            }
            if (D_002228E0 < index) {
                break;
            }
            if (list == 0) {
                break;
            }
            if (list[-1] < 0 && list != D_00288C60[index]) {
                break;
            }
            object = (u32)D_00222894 + ((*(u16 *)list & 0x7FFF) << 8);
            if (object == 0) {
                break;
            }
            if (func_L14_003E9B90(moby, (void *)object) != 0) {
                return 1;
            }
            list += 1;
        }
    }
    index = *(s32 *)(vars + 8);
    if (index < 0) {
        return 0;
    }
    index = *(s32 *)(vars + 0x10);
    if (index < 0) {
        return 0;
    }
    func_L01_005A56E8(index);
    region = (u8 *)((u32)D_00222794 + *(s32 *)(vars + 0x10) * 0xE0);
    count = *(u8 *)(region + 4);
    if (count <= 0) {
        return 0;
    }
    do {
        obj = *(u8 **)region;
        if (*(s16 *)(obj + 0xBC) != *(s32 *)(vars + 8)) {
            goto next;
        }
        func_0047C378(*(Quadword *)(obj + 0x10), *(s32 *)(vars + 0x10));
        return 1;
next:
        count -= 1;
        region += 8;
    } while (count > 0);
    return 0;
}
