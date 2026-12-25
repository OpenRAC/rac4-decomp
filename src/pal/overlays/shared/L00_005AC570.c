/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Type1_5AC570;

typedef struct {
    u8 pad0[0x24];
    Type1_5AC570 *f24;
    u8 pad28[0xBC - 0x28];
    s16 fBC;
} Obj_5AC570;

typedef struct {
    f32 f0;
    s32 f4;
    u8 f8[4];
} Info_5AC570;

extern s32 current_level;
extern f32 D_004CC6A0[];
extern f32 D_004CC720[];
extern s32 func_0045CB50(void);
extern void *func_00476690(void *object);

// Scales the record of obj by factors read from D_004CC6A0/D_004CC720 at (`current_level` - 1) % 20 (swapped when obj->f24 is
// of kind 0xD; fixed factors for four classes): f4 and f0 by one, the four bytes at f8 by the other,
// clamped to 0xFF.
void func_L00_005AC570(Obj_5AC570 *obj)
{
    Info_5AC570 *info;
    f32 scale;
    f32 mul;
    s32 i;
    s32 v;

    if (func_0045CB50() == 0) {
        return;
    }
    if (obj->fBC == 0x1F4 || obj->fBC == 0x1F6 || obj->fBC == 0x1F9 || obj->fBC == 0x200) {
        return;
    }
    if (current_level >= 0x50) {
        return;
    }
    info = func_00476690(obj);
    if (info == NULL) {
        return;
    }
    if (obj->f24 != NULL && obj->f24->f46 == 0xD) {
        mul = D_004CC720[(current_level - 1) % 20];
        scale = D_004CC6A0[(current_level - 1) % 20];
    } else {
        mul = D_004CC6A0[(current_level - 1) % 20];
        scale = D_004CC720[(current_level - 1) % 20];
    }
    if (obj->fBC == 0x20BE) {
        mul = scale = 3.0f;
    } else if (obj->fBC == 0x24BA) {
        mul = scale = 2.5f;
    } else if (obj->fBC == 0x2510) {
        mul = scale = 2.2f;
    } else if (obj->fBC == 0x2606) {
        mul = scale = 2.0f;
    }
    info->f4 = (s32)((f32)info->f4 * mul);
    info->f0 = (f32)info->f4;
    for (i = 0; i < 4; i++) {
        v = (s32)((f32)info->f8[i] * scale);
        if (v >= 0x100) {
            v = 0xFF;
        }
        info->f8[i] = v;
    }
}
