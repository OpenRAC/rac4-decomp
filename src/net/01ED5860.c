/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern char D_001981E8[];
extern char D_00198208[];
extern char D_00198218[];
extern char D_00198238[];
extern char D_00198250[];
extern char D_00198268[];
extern char D_00198280[];
extern char D_00198298[];
extern char D_001982A8[];
extern char D_001982C0[];
extern char D_001982E0[];
extern char D_00198300[];
extern char D_00198320[];
extern char D_00198340[];
extern char D_00198358[];
extern u8 D_001B7878[];
extern void (*D_001BCA40)(void *, s32);
extern s32 D_001BC848;

extern s32 func_0011D5D8(const char *, ...);
extern void func_01ED4380(char *, s32);
extern void func_01ED43E8(char *, s32);
extern s32 func_01ED66B0(void *);
extern s32 func_0011A518(void *, s32, s32);

void func_01ED5860(void *arg0, s32 *arg1) {
    char buf[0x40];
    u8 evt[0xC4];
    s32 code = -0x3E3;
    s32 ok;

    (void)arg0;
    func_0011D5D8(D_001981E8);
    func_01ED4380(buf, 0x40);
    func_0011D5D8(D_00198208, buf);
    func_01ED43E8(buf, 0x40);
    func_0011D5D8(D_00198208, buf);
    func_0011D5D8(D_00198218, *arg1);

    switch (*arg1) {
    case 0:
        func_0011D5D8(D_00198238);
        ok = 0;
        break;
    case 1:
        func_0011D5D8(D_00198250);
        ok = 0;
        break;
    case 2:
        func_0011D5D8(D_00198268);
        ok = 1;
        break;
    case 3:
        func_0011D5D8(D_00198280);
        ok = 1;
        break;
    case 4:
        code = -0x3E5;
        func_0011D5D8(D_00198298);
        ok = 0;
        break;
    case 5:
        code = -0x3BA;
        func_0011D5D8(D_001982A8);
        ok = 0;
        break;
    case 6:
        code = -0x3E6;
        func_0011D5D8(D_001982C0);
        ok = 0;
        break;
    case 7:
        code = -0x3D2;
        func_0011D5D8(D_001982E0);
        ok = 0;
        break;
    case 8:
        func_0011D5D8(D_00198300);
        ok = 0;
        break;
    case 9:
        func_0011D5D8(D_00198320);
        ok = 0;
        break;
    case 10:
        func_0011D5D8(D_00198340);
        ok = 0;
        break;
    default:
        func_0011D5D8(D_00198358);
        ok = 0;
        break;
    }

    if (!ok || func_01ED66B0(D_001B7878) != 0) {
        func_0011A518(evt, 0, 0xC4);
        *(s32 *)(evt + 0x18) = code;
        if (D_001BCA40 != 0) {
            D_001BCA40(evt, D_001BC848);
        }
    }
}
