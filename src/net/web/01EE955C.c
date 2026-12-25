/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_0011A5D0(void *, void *);
extern void libc_strcpy(void *, void *);
extern void assert_fail(char *, s32);
extern char D_0019B460[];
extern s8 D_0019B6F8[];
extern s8 D_0019B708[];
extern s8 D_0019B718[];
extern s8 D_0019B728[];
extern s8 D_0019B738[];
extern s8 D_0019B748[];
extern s8 D_0019B758[];
extern s8 D_0019B768[];
extern s8 D_0019B778[];
extern s8 D_0019B790[];
extern s8 D_0019B7A8[];
extern s8 D_0019B7C0[];
extern s8 D_0019B7D0[];
extern s8 D_0019B7E8[];

/* Builds "OLD --> NEW" from the names of the current state at 0x5B10 and of arg1, then stores arg1 as the state. */
void func_01EE955C(u8 *arg0, s32 arg1) {
    u8 line[0x80];
    s8 from[0x40];
    s8 to[0x40];

    libc_memset(line, 0, 0x78);
    switch (*(s32 *)(arg0 + 0x5B10)) {
    case -1:
        libc_sprintf(from, D_0019B6F8);
        break;
    case 0:
        libc_sprintf(from, D_0019B708);
        break;
    case 1:
        libc_sprintf(from, D_0019B718);
        break;
    case 11:
        libc_sprintf(from, D_0019B728);
        break;
    case 2:
        libc_sprintf(from, D_0019B738);
        break;
    case 3:
        libc_sprintf(from, D_0019B748);
        break;
    case 4:
        libc_sprintf(from, D_0019B758);
        break;
    case 5:
        libc_sprintf(from, D_0019B768);
        break;
    case 6:
        libc_sprintf(from, D_0019B778);
        break;
    case 8:
        libc_sprintf(from, D_0019B790);
        break;
    case 9:
        libc_sprintf(from, D_0019B7A8);
        break;
    case 10:
        libc_sprintf(from, D_0019B7C0);
        break;
    case 12:
        libc_sprintf(from, D_0019B7D0);
        break;
    default:
        assert_fail(D_0019B460, 0x9EC);
        break;
    }
    libc_strcpy(line, from);
    func_0011A5D0(line, D_0019B7E8);
    switch (arg1) {
    case -1:
        libc_sprintf(to, D_0019B6F8);
        break;
    case 0:
        libc_sprintf(to, D_0019B708);
        break;
    case 11:
        libc_sprintf(to, D_0019B728);
        break;
    case 1:
        libc_sprintf(to, D_0019B718);
        break;
    case 2:
        libc_sprintf(to, D_0019B738);
        break;
    case 3:
        libc_sprintf(to, D_0019B748);
        break;
    case 4:
        libc_sprintf(to, D_0019B758);
        break;
    case 5:
        libc_sprintf(to, D_0019B768);
        break;
    case 6:
        libc_sprintf(to, D_0019B778);
        break;
    case 8:
        libc_sprintf(to, D_0019B790);
        break;
    case 9:
        libc_sprintf(to, D_0019B7A8);
        break;
    case 10:
        libc_sprintf(to, D_0019B7C0);
        break;
    case 12:
        libc_sprintf(to, D_0019B7D0);
        break;
    default:
        assert_fail(D_0019B460, 0xA1C);
        break;
    }
    func_0011A5D0(line, to);
    *(s32 *)(arg0 + 0x5B10) = arg1;
}
