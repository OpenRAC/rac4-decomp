/* cflags: @divpad */
#include "common.h"

typedef struct {
    s32 a;
    s32 pad[3];
} Ent16_46B918;

typedef struct {
    Ent16_46B918 e[64];
    s32 x400;
    s32 x404;
} Tbl_46B918;

typedef struct {
    s32 a;
    s32 pad[2];
} Ent12_46B918;

typedef struct {
    Ent12_46B918 e[64];
    s32 pad;
} Row_46B918;

extern s32 D_0021DE98;
s32 D_0021F218 = 0;
extern Tbl_46B918 D_002423A0;
extern Row_46B918 D_001F8878[];
extern s32 func_0045D348(void);
extern s32 func_0046BB48(s32, f32, f32, f32, f32);

s32 func_0046B918(u8 *obj) {
    s32 r;
    s32 x;

    if (func_0045D348() != 0) {
        return *(u16 *)(obj + 0xB6);
    }
    x = D_001F8878[(D_0021DE98 - 1) % 20].e[D_0021F218].a;
    r = func_0046BB48(*(u16 *)(obj + 0xB6), (f32)x, (f32)D_002423A0.e[D_0021F218].a,
                      (f32)D_002423A0.x400 / 100.0f, (f32)D_002423A0.x404 / 100.0f);
    D_001F8878[(D_0021DE98 - 1) % 20].e[D_0021F218].a += r;
    return r;
}
