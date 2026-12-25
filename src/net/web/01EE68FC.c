/* cflags: @ee296 @eeas -Os -fno-rerun-cse-after-loop -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern char D_0019B460[];
extern char D_0019B470[];
extern s32 func_01EE67DC(u8 *, char *, char *);
extern char *func_01EE6B4C(u8 *);
extern s32 func_01EE6B80(u8 *, char *, void *, s32, s32, char *);
extern s32 func_01EE8090(u8 *, char *);
extern s32 func_01EE94F8(u8 *);
extern void *web_copy_string(void *, const void *, s32);
extern u8 *func_01EEE12C(void);
extern char *func_01EF09DC(void *);
extern void assert_fail(const char *, s32);

/* Opens an address in the page that its target names, first made absolute with the path of the page it stands on.
 * The do { } while (0) keeps the address and the path in registers of their own. */
s32 func_01EE68FC(u8 *page, char *address, u32 target) {
    char full[0x101];
    char *path;
    u8 *window;
    s32 keep;
    s32 i;

    if (address == NULL) {
        assert_fail(D_0019B460, 0x2BF);
    }
    keep = 1;
    for (i = 0; i < 0x101; i++) {
        full[i] = 0;
    }
    path = address;
    window = page;
    switch (target) {
    case 0:
    case 1:
        break;
    case 3:
        window = *(u8 **)(func_01EEE12C() + 0xA8);
        break;
    case 2:
        if (func_01EE8090(page, address) == 0) {
            web_copy_string(full, func_01EE6B4C(*(u8 **)(func_01EEE12C() + 0xA4)), 0x101);
            func_01EE67DC(page, full, address);
            path = full;
        } else {
            path = address;
        }
        window = *(u8 **)(func_01EEE12C() + 0xA8);
        *(s32 *)(window + 0x3A30) = 1;
        break;
    case 5:
        web_copy_string(full, func_01EF09DC(*(u8 **)(func_01EEE12C() + 0xA4) + 0x3AD8), 0x101);
        path = full;
        window = *(u8 **)(func_01EEE12C() + 0xA4);
        func_01EE94F8(page);
        break;
    case 6:
        do {
            path = address;
            web_copy_string(full, func_01EF09DC(*(u8 **)(func_01EEE12C() + 0xA8) + 0x3AD8), 0x101);
        } while (0);
        if (func_01EE8090(page, address) == 0) {
            func_01EE67DC(page, full, address);
            path = full;
        }
        window = *(u8 **)(func_01EEE12C() + 0xA4);
        func_01EE94F8(page);
        break;
    case 4:
        func_01EE94F8(page);
        return 1;
    case 7:
    case 8:
        keep = 0;
        break;
    default:
        assert_fail(D_0019B460, 0x301);
        break;
    }
    return func_01EE6B80(window, path, NULL, 0, keep, D_0019B470);
}
