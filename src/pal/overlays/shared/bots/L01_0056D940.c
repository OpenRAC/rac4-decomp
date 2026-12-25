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

typedef struct Type3 {
    f32 f0[4];
} Type3;

typedef struct Type2 {
    u8 pad0[0x180];
    Type3 f180[4];
    u8 f1C0;
} Type2;

typedef struct Type4 {
    u8 pad0[0x8];
    u16 f8;
    u8 padA[2];
    u16 fC;
    u16 fE;
    u8 pad10[8];
    u16 f18;
    u8 pad1A[6];
    u32 f20;
    u8 pad24[0xC];
} Type4;

extern Type4 D_24F120[];

s32 func_L01_00576530(u16 id, f32 *out, Type3 *ref, s32 arg3);
s32 func_L01_0056BF38(Type1 *entries, f32 x, f32 y, f32 z);
s32 cell_list_insert(Type1 *o, u16 id, f32 key, f32 a, f32 b, f32 c);

/* Scores each listed entry against the references of arg1 and the entry's own weights, and
 * inserts the ones with a positive score into the list at arg0 at their packed position. */
void func_L01_0056D940(Type1 *list, Type2 *src, u16 *ids, s32 count)
{
    s32 i;
    s32 j;
    u16 id;
    f32 score;
    f32 x;
    f32 y;
    f32 value;

    if (list == NULL || src == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        id = ids[i];
        if (id == 0x801) {
            continue;
        }
        score = 0.0f;
        for (j = 0; j < src->f1C0; j++) {
            func_L01_00576530(id, &value, &src->f180[j], 0);
            score += value * 0.00781f;
        }
        score += D_24F120[id].fE * -0.00195f;
        score += D_24F120[id].f18 * -0.00195f;
        score += D_24F120[id].f8 * -0.000488f;
        score += D_24F120[id].fC * -0.00097f;
        if (score <= 0.0f) {
            continue;
        }
        x = ((f32)(D_24F120[id].f20 & 0x1FF) - 0.5f) * 2.0f;
        y = ((f32)(D_24F120[id].f20 >> 9) - 0.5f) * 2.0f;
        if (func_L01_0056BF38(list, x, y, score) != 0) {
            cell_list_insert(list, id, score, x, y, 0.0f);
        }
    }
}
