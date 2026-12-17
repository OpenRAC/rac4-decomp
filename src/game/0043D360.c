/* cflags: */
/* C from the PAL source src/pal/game/0043D988.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z, w;
} Row;

typedef struct {
    Row r[3];
} Mat3;

typedef struct {
    u128 q0;
    u128 q10;
    u8 pad20[0x370];
    Mat3 m;
    Mat3 inv;
    u128 pos;
    u8 pad400[0x38];
    f32 fov;
    u8 pad43C[0xD];
    u8 mode;
    u8 pad44A[0x26];
} Cam;

typedef struct {
    u128 q0;
    u128 q10;
    Mat3 m;
} CamOut;

extern s32 D_00172174[];
extern Cam D_00229C80[];
extern CamOut D_00229BC0;
extern f32 D_002372F0[];
extern f32 func_00453940(f32);
extern f32 func_00453928(f32);
extern void func_004537D0(void *dst, void *src, s32 size);

void func_0043D360(s32 idx)
{
    Cam *c;
    u128 q;

    if (D_00172174[0] >= 2) {
        Cam *a = &D_00229C80[idx];

        if (a->mode == 1) {
            f32 h = a->fov * 0.5f;
            D_002372F0[0] = func_00453940(h) / func_00453928(h);
        } else {
            D_002372F0[0] = 0.62f;
        }
    }
    c = &D_00229C80[idx];
    c->inv.r[0].x = -c->m.r[1].x;
    c->inv.r[1].x = -c->m.r[1].y;
    c->inv.r[2].x = -c->m.r[1].z;
    c->inv.r[0].y = -c->m.r[2].x;
    c->inv.r[1].y = -c->m.r[2].y;
    c->inv.r[2].y = -c->m.r[2].z;
    q = c->q0;
    c->inv.r[0].z = c->m.r[0].x;
    c->inv.r[1].z = c->m.r[0].y;
    c->inv.r[2].z = c->m.r[0].z;
    c->pos = q;
    D_00229BC0.q0 = q;
    D_00229BC0.q10 = D_00229C80[idx].q10;
    func_004537D0(&D_00229BC0.m, &D_00229C80[idx].m, 0x30);
}
