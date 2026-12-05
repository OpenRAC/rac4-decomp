/* Not matching yet: BYTES 102/176 (36 words differ). The packed ID copy, argument preparation and saved registers differ. */
/* Reproduce with python tools/check_func.py --version pal func_L00_0070C3C0 nonmatching/pal/l00_multiplayer_menu/func_L00_0070C3C0.c --diff */
#include "common.h"

typedef struct {
    s32 f0, f4;
} NetworkId;

typedef struct {
    NetworkId ids[16];
    s32 count;
    s32 status;
} MenuIdList;

typedef struct __attribute__((packed)) {
    NetworkId id;
} PackedId;

extern s32 func_01EA8C08(u8 *, NetworkId);
extern void func_0011AFC8(u8 *, const u8 *, s32);
extern u8 D_L00_002234A8[16];
extern u8 D_L00_00220A99;
extern s32 D_L00_00220A9C;

void func_L00_0070C3C0(MenuIdList *list) {
    s32 status = list->status;
    s32 i;
    PackedId *ids;
    u8 name[16];
    PackedId id;

    D_L00_00220A99 = 0;
    D_L00_00220A9C = status;
    if (status == 0 && list->count > 0) {
        i = 0;
        ids = (PackedId *)list->ids;
        do {
            id = *ids;
            func_01EA8C08(name, id.id);
            if (i == 0) {
                func_0011AFC8(D_L00_002234A8, name, 16);
                D_L00_002234A8[15] = 0;
            }
            i++;
            ids++;
        } while (i < list->count);
    }
}
