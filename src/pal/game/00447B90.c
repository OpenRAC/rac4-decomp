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


extern Vec4 D_00229CC0;
extern Type1 *D_00221420;
extern s32 D_00221424;
extern s32 D_0022142C;
extern u8 *D_00221430[2];
extern s32 D_0021DE24;
extern u8 D_0023A980[128];
extern u8 D_0023AA00[][128];

extern u8 *func_00447A00(s32, s32, s32);
extern u8 *func_00447498(s32, s32, s32, s32, s32, s32, f32);
extern void func_00453FE8(u8 *, u8 *, s32);
extern void func_00453E48(u8 *, s32);
extern void func_00454050(u8 *, u8 *, u8 *, s32);
extern void func_00453E20(u8 *, s32, s32);

/* Picks the 128-byte cell for the position in D_00229CC0 (or blends its neighbours) into D_0023A980. */
void func_00447B90(void) {
    Vec4 pos = D_00229CC0;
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

    cell = func_00447A00(ix, iy, iz);
    if (cell != 0) {
        D_0022142C = 0;
        func_00453FE8(D_0023A980, cell, 0x80);
        D_00221430[D_0021DE24] = cell;
    } else {
        D_0022142C = 1;
        if (D_00221424 == 0) {
            a = func_00447498(ix - 1, iy, iz, ix + 1, iy, iz, pos.x * 0.25f - ix);
            b = func_00447498(ix, iy - 1, iz, ix, iy + 1, iz, pos.y * 0.25f - iy);
            c = func_00447498(ix, iy, iz - 1, ix, iy, iz + 1, pos.z * 0.25f - iz);
            if (a != 0 || b != 0 || c != 0) {
                func_00453E48(D_0023AA00[D_0021DE24], 0x80);
                if (a != 0) {
                    func_00454050(D_0023AA00[D_0021DE24], D_0023AA00[D_0021DE24], a, 0x80);
                }
                if (b != 0) {
                    func_00454050(D_0023AA00[D_0021DE24], D_0023AA00[D_0021DE24], b, 0x80);
                }
                if (c != 0) {
                    func_00454050(D_0023AA00[D_0021DE24], D_0023AA00[D_0021DE24], c, 0x80);
                }
                cell = D_0023AA00[D_0021DE24];
                D_00221430[D_0021DE24] = cell;
                func_00453FE8(D_0023A980, cell, 0x80);
            }
        }
        if (cell == 0) {
            switch (D_00221424) {
            case 2:
                p = D_00221420;
                if (p != 0) {
                    i = pos.x - p->x > 0.0f;
                    j = pos.y - p->y > 0.0f;
                    k = pos.z - p->z > 0.0f;
                    func_00453FE8(D_0023A980, p->f10[k + j * 2 + i * 4], 0x80);
                    break;
                }
            case 0:
                e = D_00221430[D_0021DE24];
                if (e != 0) {
                    func_00453FE8(D_0023A980, e, 0x80);
                    break;
                }
            case 1:
                func_00453E20(D_0023A980, -1, 0x80);
                break;
            case 3:
            case 4:
                e = D_00221430[D_0021DE24];
                if (e != 0) {
                    func_00453FE8(D_0023A980, e, 0x80);
                } else {
                    func_00453E20(D_0023A980, -1, 0x80);
                }
                break;
            }
        }
    }
    D_0023A980[0x7F] |= 0x80;
}
