/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 func_01EE6B80();
extern s32 func_01EE7B78(void *arg0);
extern s32 func_01EE7FDC(u8 *arg0);
extern s32 func_01EE8010(u8 *arg0);
extern s32 func_01EE944C(u8 *arg0);
extern s32 func_01EE94F8(u8 *arg0);
extern void *func_01EE98D8(void *arg0, s32 arg1);
extern u8 *func_01EEE12C(void);
extern u8 *func_01EEE2DC(void);
extern u8 *func_01EEE33C(void);
extern char *func_01EEFC44();
extern void func_01EF081C();
extern s32 func_01EF094C();
extern s32 func_01EF09DC();
extern void func_01EF3D40(u8 *arg0);
extern char D_0019B470[];
extern char D_0019B680[];

/* Updates every element of the page, then handles input, refresh timer and pending requests.
   Returns 0 when an element or a history step stops the frame. */
s32 func_01EE7C34(u8 *page) {
    s32 keep_going;
    s32 i;
    u8 *element;
    u8 *s;
    char *q;

    keep_going = 1;
    if (func_01EE7B78(page) != 0) {
        i = 0;
        while (i < 0x100 && func_01EE98D8(page, i) != NULL && keep_going != 0) {
            element = func_01EE98D8(page, i);
            i++;
            func_01EF3D40(element);
            keep_going = (*(s32 (**)(u8 *, u8 *))(*(u8 **)(element + 0xB0) + 0xC))(element, page);
        }
        if (keep_going != 0) {
            if (*(s32 *)(page + 0x3A2C) == 0) {
                element = func_01EEE2DC();
            } else {
                element = func_01EEE33C();
            }
            if ((*(s32 (**)(u8 *))(*(u8 **)(element + 0xD8) + 0x38))(element) != 0
                && *(s32 *)(func_01EEE12C() + 0x24) == 0
                && *(s32 *)(func_01EEE12C() + 0x28) == 0) {
                s = page + 0x3AD8;
                i = func_01EF09DC(s);
                if (func_01EF094C(s) == 0 && *(s32 *)(page + 0x3A2C) != 0) {
                    func_01EE94F8(page);
                    return 0;
                }
                q = func_01EEFC44(func_01EEE12C());
                if (q == NULL || libc_strcmp(q, D_0019B680) != 0) {
                    if (func_01EE6B80(page, func_01EF09DC(s), 0, 0, 0, D_0019B470) == 0) {
                        func_01EF081C(s, i);
                    }
                }
            } else {
                if ((*(s32 (**)(u8 *))(*(u8 **)(element + 0xD8) + 0x3C))(element) != 0 || func_01EE944C(page) != 0) {
                    func_01EE6B80(page, func_01EF09DC(page + 0x3AD8), 0, 0, 0, D_0019B470);
                }
            }
            func_01EE7FDC(page);
            func_01EE8010(page);
        }
    }
    return keep_going;
}
