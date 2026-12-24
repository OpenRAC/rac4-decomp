#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x34 - 0x18];
    s32 f34;
    u8 pad38[0xB8 - 0x38];
    u8 fB8;
    u8 padB9[0xD8 - 0xB9];
    s32 fD8;
    u8 padDC[0xFD - 0xDC];
    u8 fFD;
    u8 padFE[0x258 - 0xFE];
    s32 f258;
} Setup;
typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x7E8 - 0xC];
    s32 f7E8[1];
} Board;
typedef struct {
    u8 pad0[0x50];
    void *f50;
} Glob;

extern Setup D_00172160;
extern Board D_001E0D78;
extern Glob *D_002233A4;
extern void func_L00_0077AE40(s32 *, s32 *, s32 *, s32 *);
extern s32 func_L00_0077AF10(s32, s32, s32);
extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern s32 func_L00_0077AD38(s32);
extern void func_L00_0077AF20(s32, s32 *, s32);
extern f32 func_L00_0077AB98(s32);
extern void func_L00_0077B1B8(s32 *, s32 *, s32, f32);
extern void func_0015BC70(u8 *, s32);
extern s32 func_L00_00772480(void *, s32, s32 *);

/* Writes the finished game's statistics to the player records and returns the next menu step. */
s32 func_L00_0077AFF0(void)
{
    s32 buf[100];
    s32 buf2[100];
    s32 a = 0;
    s32 b = 0;
    s32 c = -1;
    s32 d = -1;
    s32 arg = D_00172160.f14;

    if (D_00172160.f258) {
        return 1;
    }
    func_L00_0077AE40(&a, &b, &c, &d);
    if (func_L00_0077AF10(a, b, arg)) {
        void *obj = D_002233A4->f50;
        s32 found = func_L00_00772630(obj, D_00172160.f34, 0, buf);

        if (D_00172160.fB8 && D_00172160.fFD) {
            func_L00_00772630(obj, D_00172160.fD8, 1, buf2);
        }
        if (!found) {
            return 3;
        }
        {
            Board *board = &D_001E0D78;
            s32 column = func_L00_0077AD38(board->f8);
            s32 result;
            f32 value;

            func_L00_0077AF20(column, board->f7E8, buf[column]);
            value = func_L00_0077AB98(c);
            func_L00_0077B1B8(buf, buf2, c, value);
            func_0015BC70((u8 *)&D_00172160 + 0x160, 1);
            result = func_L00_00772480(obj, 0, buf);
            if (D_00172160.fB8 && D_00172160.fFD) {
                func_L00_00772480(obj, 1, buf2);
            }
            return !result ? 3 : 2;
        }
    } else {
        void *obj = D_002233A4->f50;

        if (!func_L00_00772630(obj, D_00172160.f34, 0, buf)) {
            return 3;
        }
        buf[10] = 0;
        return !func_L00_00772480(obj, 0, buf) ? 3 : 2;
    }
}
