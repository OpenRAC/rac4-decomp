/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_0011A5D0(void *, void *);
extern void func_0011A9EC(void *, void *);
extern void func_01F0C090(char *, s32);
extern char D_0019B4E0[];
extern s8 D_0019B778[];
extern s8 D_0019B788[];
extern s8 D_0019B798[];
extern s8 D_0019B7A8[];
extern s8 D_0019B7B8[];
extern s8 D_0019B7C8[];
extern s8 D_0019B7D8[];
extern s8 D_0019B7E8[];
extern s8 D_0019B7F8[];
extern s8 D_0019B810[];
extern s8 D_0019B828[];
extern s8 D_0019B840[];
extern s8 D_0019B850[];
extern s8 D_0019B868[];

/* Builds "OLD --> NEW" from the names of the current state at 0x5B10 and of arg1, then stores arg1 as the state. */
void func_01EE955C__pal(u8 *arg0, s32 arg1) {
    u8 line[0x80];
    s8 from[0x40];
    s8 to[0x40];

    func_0011A518(line, 0, 0x78);
    switch (*(s32 *)(arg0 + 0x5B10)) {
    case -1:
        func_0011D920(from, D_0019B778);
        break;
    case 0:
        func_0011D920(from, D_0019B788);
        break;
    case 1:
        func_0011D920(from, D_0019B798);
        break;
    case 11:
        func_0011D920(from, D_0019B7A8);
        break;
    case 2:
        func_0011D920(from, D_0019B7B8);
        break;
    case 3:
        func_0011D920(from, D_0019B7C8);
        break;
    case 4:
        func_0011D920(from, D_0019B7D8);
        break;
    case 5:
        func_0011D920(from, D_0019B7E8);
        break;
    case 6:
        func_0011D920(from, D_0019B7F8);
        break;
    case 8:
        func_0011D920(from, D_0019B810);
        break;
    case 9:
        func_0011D920(from, D_0019B828);
        break;
    case 10:
        func_0011D920(from, D_0019B840);
        break;
    case 12:
        func_0011D920(from, D_0019B850);
        break;
    default:
        func_01F0C090(D_0019B4E0, 0x9EC);
        break;
    }
    func_0011A9EC(line, from);
    func_0011A5D0(line, D_0019B868);
    switch (arg1) {
    case -1:
        func_0011D920(to, D_0019B778);
        break;
    case 0:
        func_0011D920(to, D_0019B788);
        break;
    case 11:
        func_0011D920(to, D_0019B7A8);
        break;
    case 1:
        func_0011D920(to, D_0019B798);
        break;
    case 2:
        func_0011D920(to, D_0019B7B8);
        break;
    case 3:
        func_0011D920(to, D_0019B7C8);
        break;
    case 4:
        func_0011D920(to, D_0019B7D8);
        break;
    case 5:
        func_0011D920(to, D_0019B7E8);
        break;
    case 6:
        func_0011D920(to, D_0019B7F8);
        break;
    case 8:
        func_0011D920(to, D_0019B810);
        break;
    case 9:
        func_0011D920(to, D_0019B828);
        break;
    case 10:
        func_0011D920(to, D_0019B840);
        break;
    case 12:
        func_0011D920(to, D_0019B850);
        break;
    default:
        func_01F0C090(D_0019B4E0, 0xA1C);
        break;
    }
    func_0011A5D0(line, to);
    *(s32 *)(arg0 + 0x5B10) = arg1;
}
