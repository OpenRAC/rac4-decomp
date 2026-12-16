#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4 __attribute__((aligned(16)));

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 fC;
    u8 f10[8][128];
} Type1;


extern Vec4 D_00229BC0;
extern Type1 *D_00221320;
extern s32 D_00221324;
extern s32 D_0022132C;
extern u8 *D_00221330[2];
extern s32 D_0021DD9C;
extern u8 D_0023A880[128];
extern u8 D_0023A900[][128];

extern u8 *func_004473C0(s32, s32, s32);
extern u8 *func_00447498(s32, s32, s32, s32, s32, s32, f32);
extern void func_004537D0(u8 *, u8 *, s32);
extern void func_00453630(u8 *, s32);
extern void func_00453838(u8 *, u8 *, u8 *, s32);
extern void func_00453608(u8 *, s32, s32);

/* Picks the 128-byte cell for the position in D_00229BC0 (or blends its neighbours) into D_0023A880. */
void func_00447550(void) {
    Vec4 pos = D_00229BC0;
    s32 ix = pos.x * 0.25f;
    s32 iy = pos.y * 0.25f;
    s32 iz = pos.z * 0.25f;
    u8 *cell;
    u8 *a;
    u8 *b;
    u8 *c;
    Type1 *p;
    u8 *e;
    s32 i;
    s32 j;
    s32 k;

    cell = func_004473C0(ix, iy, iz);
    if (cell != 0) {
        D_0022132C = 0;
        func_004537D0(D_0023A880, cell, 0x80);
        D_00221330[D_0021DD9C] = cell;
    } else {
        D_0022132C = 1;
        if (D_00221324 == 0) {
            a = func_00447498(ix - 1, iy, iz, ix + 1, iy, iz, pos.x * 0.25f - ix);
            b = func_00447498(ix, iy - 1, iz, ix, iy + 1, iz, pos.y * 0.25f - iy);
            c = func_00447498(ix, iy, iz - 1, ix, iy, iz + 1, pos.z * 0.25f - iz);
            if (a != 0 || b != 0 || c != 0) {
                func_00453630(D_0023A900[D_0021DD9C], 0x80);
                if (a != 0) {
                    func_00453838(D_0023A900[D_0021DD9C], D_0023A900[D_0021DD9C], a, 0x80);
                }
                if (b != 0) {
                    func_00453838(D_0023A900[D_0021DD9C], D_0023A900[D_0021DD9C], b, 0x80);
                }
                if (c != 0) {
                    func_00453838(D_0023A900[D_0021DD9C], D_0023A900[D_0021DD9C], c, 0x80);
                }
                cell = D_0023A900[D_0021DD9C];
                D_00221330[D_0021DD9C] = cell;
                func_004537D0(D_0023A880, cell, 0x80);
            }
        }
        if (cell == 0) {
            switch (D_00221324) {
            case 2:
                p = D_00221320;
                if (p != 0) {
                    i = pos.x - p->x > 0.0f;
                    j = pos.y - p->y > 0.0f;
                    k = pos.z - p->z > 0.0f;
                    func_004537D0(D_0023A880, p->f10[k + j * 2 + i * 4], 0x80);
                    break;
                }
            case 0:
                e = D_00221330[D_0021DD9C];
                if (e != 0) {
                    func_004537D0(D_0023A880, e, 0x80);
                    break;
                }
            case 1:
                func_00453608(D_0023A880, -1, 0x80);
                break;
            case 3:
            case 4:
                e = D_00221330[D_0021DD9C];
                if (e != 0) {
                    func_004537D0(D_0023A880, e, 0x80);
                } else {
                    func_00453608(D_0023A880, -1, 0x80);
                }
                break;
            }
        }
    }
    D_0023A880[0x7F] |= 0x80;
}
