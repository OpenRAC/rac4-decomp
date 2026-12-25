#include "common.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    f32 f0[8];
    f32 f20[8];
    f32 f40[8];
    f32 f60[8];
    u16 f80[8];
    u8 f90;
    u8 f91;
} Type1;

typedef struct Type2 {
    u8 f0[0x10];
} Type2;

typedef struct Type3 {
    u8 pad0[0x180];
    Type2 f180[4];
    u8 f1C0;
} Type3;

typedef struct Record {
    u8 pad0[0xA];
    u16 fA;
    u8 padC[2];
    u16 fE;
    u8 pad10[8];
    u16 f18;
    u8 pad1A[6];
    u32 f20;
    u8 pad24[0xC];
} Record;

extern Record D_24F120[];
extern s32 func_L01_00576530(s32, f32 *, void *, s32 *);
extern s32 func_L01_0056BF38(Type1 *, f32, f32, f32);
extern s32 cell_list_insert(Type1 *, u16, f32, f32, f32, f32);

/* For each id of ids except 0x801, sums the func_L01_00576530 values over source->f180 minus the fA/fE/f18 fields of
 * record D_24F120[id] (all scaled by 0.00195); if positive, inserts the unpacked record position into list when
 * func_L01_0056BF38 accepts it. */
void func_L01_0056D6B8(Type1 *list, Type3 *source, u16 *ids, s32 count)
{
    s32 i;
    s32 j;
    u16 id;
    f32 weight;
    f32 value;
    f32 x;
    f32 y;

    if (list == NULL || source == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        id = ids[i];
        if (id == 0x801) {
            continue;
        }
        weight = 0.0f;
        for (j = 0; j < source->f1C0; j++) {
            func_L01_00576530(id, &value, &source->f180[j], NULL);
            weight += value * 0.00195f;
        }
        weight += (f32)D_24F120[id].fE * -0.00195f;
        weight += (f32)D_24F120[id].f18 * -0.00195f;
        weight += (f32)D_24F120[id].fA * -0.00195f;
        if (weight <= 0.0f) {
            continue;
        }
        x = ((f32)(D_24F120[id].f20 & 0x1FF) - 0.5f) * 2.0f;
        y = ((f32)(D_24F120[id].f20 >> 9) - 0.5f) * 2.0f;
        if (func_L01_0056BF38(list, x, y, weight)) {
            cell_list_insert(list, id, weight, x, y, 0.0f);
        }
    }
}
