/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 {
    struct {
        u8 pad0[0x68];
        s32 (*f68)(struct Type1 *);
        s32 (*f6C)(struct Type1 *);
    } *f0;
} Type1;

typedef struct Type2 {
    u8 pad0[0x3514];
    s32 f3514;
    u8 pad3518[0x3A08 - 0x3518];
    s32 f3A08;
    u8 pad3A0C[0x3A3C - 0x3A0C];
    s32 f3A3C;
    u32 f3A40;
    u8 pad3A44[0x5B10 - 0x3A44];
    s32 f5B10;
    u8 pad5B14[0x5B24 - 0x5B14];
    u8 f5B24[0x6368 - 0x5B24];
    void (*f6368)(s32, s32, s32, struct Type2 *, s32);
    u8 pad636C[4];
    s32 f6370;
    s32 f6374;
} Type2;

typedef struct {
    Type1 *f0;
    s32 f4, f8, fC, f10, f14;
} Type3;

extern Type3 web_element_context;
extern char D_0019B460[];
extern s32 func_01EE83D8(Type2 *, s32);
extern void func_01EE9270(Type2 *);
extern void func_01EE955C(Type2 *, s32);
extern void assert_fail(char *, s32);
extern void func_01F0C4EC(void *);

/* Takes the page loader one step further: asks the connection for the result of the state it waits in, and
 * at the end of a transfer hands the page to its callback and moves to the next state. */
void func_01EE7620(Type2 *page) {
    switch (page->f5B10) {
    case 12:
        web_element_context.f0->f0->f68(web_element_context.f0);
        break;
    case 6:
        if (web_element_context.f0->f0->f6C(web_element_context.f0) == 1) {
            func_01EE955C(page, 10);
        }
        break;
    case 3:
        if (web_element_context.f0->f0->f6C(web_element_context.f0) == 1) {
            func_01EE955C(page, 0);
        }
        break;
    case 2:
        if (web_element_context.f0->f0->f68(web_element_context.f0) == 1) {
            func_01EE955C(page, 11);
        }
        break;
    case 11:
        switch (page->f3A40) {
        case 0:
        case 1:
            page->f6368(page->f3A3C, page->f6370, page->f6374, page, 1);
            func_01F0C4EC(page->f5B24);
            func_01EE9270(page);
            if (page->f3A08 == 0 && page->f3514 != 0) {
                if (func_01EE83D8(page, 2) == 1) {
                    func_01EE955C(page, 1);
                } else {
                    func_01EE955C(page, 6);
                }
            } else {
                func_01EE955C(page, 3);
            }
            break;
        case 4:
            page->f3A40 = 1;
            break;
        case 2:
            break;
        case 8:
            assert_fail(D_0019B460, 0x519);
            break;
        case 0xFFFFFFFF:
            assert_fail(D_0019B460, 0x51C);
            break;
        default:
            assert_fail(D_0019B460, 0x51F);
            break;
        }
        break;
    }
}
