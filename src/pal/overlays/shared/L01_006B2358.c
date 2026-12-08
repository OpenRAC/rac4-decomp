/* cflags: @divpad */
#include "common.h"
#include "pal/difficulty.h"

typedef struct Stats {
    f32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
} Stats;

typedef struct Obj {
    u8 pad0[0x2B0];
    void *f2B0;
    u8 pad2B4[0x318 - 0x2B4];
    f32 f318;
    f32 f31C;
    u8 pad320[0x338 - 0x320];
    f32 f338;
} Obj;

extern void *func_00476690(void *);
extern s32 func_0045CB50(void);
extern s32 D_0021E8A4;
extern s32 D_0021EC64;
extern s32 D_0021DE98;
extern f32 D_L01_003BACA0[];
extern f32 D_L01_003BAC20[];
extern f32 D_L01_003BDC30[][5];
extern f32 D_L01_003BD588[][9];

/* Stores v divided by float 2 of the difficulty entry and multiplied by the first float of the next entry. */
static inline void func_L01_006B2358_scale(f32 *dst, f32 v)
{
    f32 from = D_L01_003BD588[D_0021DF64][2];
    f32 to = D_L01_003BD588[D_0021DF64][9];

    *dst = v / from * to;
}

/* Clamps a level index to the last table row. */
static inline s32 func_L01_006B2358_row(s32 n)
{
    return n < 10 ? n : 9;
}

/* Sets an object's stats from the given values, scaled by the difficulty tables. */
void func_L01_006B2358(Obj *obj, f32 a, f32 b, f32 c)
{
    Stats *s = func_00476690(obj->f2B0);

    if (D_0021E8A4 == 1) {
        s->f4 = (s32)a;
        s->f0 = a;
        obj->f318 = b;
        obj->f31C = c;
        obj->f338 = 1.0f;
        return;
    }
    if (s->f4 >= 2) {
        s->f0 = (f32)s->f4;
    } else {
        s->f0 = a;
        if (func_0045CB50() != 0) {
            s->f0 *= D_L01_003BACA0[(D_0021DE98 - 1) % 20];
        }
        s->f4 = (s32)s->f0;
    }
    s->f4 = (s32)((f32)s->f4 * D_L01_003BDC30[func_L01_006B2358_row(D_0021EC64)][D_0021DF64]);
    if (s->f8 >= 2) {
        obj->f318 = (f32)s->f8;
    } else {
        obj->f318 = b;
        if (func_0045CB50() != 0) {
            obj->f318 *= D_L01_003BAC20[(D_0021DE98 - 1) % 20];
        }
    }
    if (s->f9 >= 2) {
        obj->f31C = (f32)s->f9;
    } else {
        obj->f31C = c;
        if (func_0045CB50() != 0) {
            obj->f318 *= D_L01_003BAC20[(D_0021DE98 - 1) % 20];
        }
    }
    func_L01_006B2358_scale(&obj->f318, obj->f318);
    func_L01_006B2358_scale(&obj->f31C, obj->f31C);
    func_L01_006B2358_scale(&obj->f338, 1.0f);
    if (func_0045CB50() != 0) {
        obj->f338 *= D_L01_003BAC20[(D_0021DE98 - 1) % 20];
    }
}
