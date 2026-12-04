/* PAL SCES_532.85 near miss.
 * SIZE 464/472. Two early loop exits share the result assignment, and the cursor check moves ahead of the ID and null checks.
 * Reproduce: python3 tools/check_func.py --version pal func_L07_0049BA20 nonmatching/pal/l07_valix_lighthouse/func_L07_0049BA20.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void *D_00362A38[];
extern u16 *D_00298A20[];
extern u8 *D_00222694;
extern s32 D_002226E0;
extern u8 *D_00222594;
extern s32 func_L07_0049B918(u8 *moby, void *other);
extern u8 *func_0047DE20(void);
extern void func_L01_005A56E8(s32 slot);
extern s32 func_0047C378(u128 quad, s32 slot);

/* Return 1 when a watched moby, list entry, or slot pair matches this moby. */
s32 func_L07_0049BA20(u8 *moby) {
    u8 *vars;
    void *entry;
    u16 *cursor;
    s32 i;
    s32 id;
    s32 slot;
    s32 count;
    u8 *rec;
    u8 *other;
    u16 tag;

    vars = *(u8 **)(moby + 0xAC);
    for (i = 0; i < 10; i++) {
        entry = D_00362A38[i];
        if (entry != NULL && func_L07_0049B918(moby, *(void **)((u8 *)entry + 0x2EF0)) != 0) {
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        entry = *(void **)(func_0047DE20() + (i << 2) + 0x1D0);
        if (entry != NULL && func_L07_0049B918(moby, entry) != 0) {
            return 1;
        }
    }
    id = *(s32 *)(vars + 0x2C);
    if (id >= 0) {
        cursor = D_00298A20[id];
        goto test;
        do {
            tag = *cursor;
            other = D_00222694 + ((tag & 0x7FFF) << 8);
            if (other == NULL) {
                break;
            }
            if (func_L07_0049B918(moby, other) != 0) {
                return 1;
            }
            id = *(s32 *)(vars + 0x2C);
            cursor += 1;
        test:
            ;
        } while ((id & 0xFF) != 0xFF && D_002226E0 >= id && cursor != NULL &&
                 ((s16)cursor[-1] >= 0 || cursor == D_00298A20[id]));
    }
    slot = *(s32 *)(vars + 0x28);
    if (slot < 0) {
        return 0;
    }
    if (*(s32 *)(vars + 0x30) < 0) {
        return 0;
    }
    func_L01_005A56E8(*(s32 *)(vars + 0x30));
    rec = D_00222594 + *(s32 *)(vars + 0x30) * 0xE0;
    count = rec[4];
    if (count <= 0) {
        return 0;
    }
    while (count > 0) {
        other = *(u8 **)rec;
        if (*(s16 *)(other + 0xBC) == *(s32 *)(vars + 0x28)) {
            func_0047C378(*(u128 *)(other + 0x10), *(s32 *)(vars + 0x30));
            return 1;
        }
        count--;
        rec += 8;
    }
    return 0;
}
