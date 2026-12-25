/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Transport Transport;

typedef struct {
    u8 pad0[0x10];
    void (*f10)(Transport *);
    s32 (*f14)(Transport *);
} TransportMethods;

struct Transport {
    TransportMethods *methods;
};

typedef struct {
    u8 pad0[0x4D0];
    s32 f4D0;
} Forward;

typedef struct {
    u8 pad0[0x1A78];
    s32 f1A78;
    u8 pad1A7C[0x3514 - 0x1A7C];
    s32 f3514;
    u8 pad3518[0x3538 - 0x3518];
    Forward f3538;
    u8 pad3A0C[0x5B10 - 0x3A0C];
    s32 f5B10;
    u8 pad5B14[0x5B20 - 0x5B14];
    Transport *f5B20;
    u8 pad5B24[0x6370 - 0x5B24];
    s32 f6370;
    s32 f6374;
} Page;

extern char D_0019B460[];
extern s32 func_01EA7538(void);
extern void func_01EE66B0(Page *, s32);
extern s32 func_01EE83D8(Page *, s32);
extern s32 func_01EE8D18(Page *, s32 *, s32 *);
extern void func_01EE955C(Page *, s32);
extern void *func_01EE98D8(void *, s32);
extern s32 web_get_error(void);
extern s32 web_get_heap(void);
extern s32 func_01EF072C(s32);
extern void assert_fail(char *, s32);

static __inline__ s32 busy(Forward *f) {
    return f->f4D0;
}
/* Whether a request is waiting. */
static inline s32 is_waiting(Page *page)
{
    return page->f1A78 != 0;
}

/* Runs the page loader once: lets the transport work, acts on the state the page is in and
   returns the new state, or -1 when there is a network error. */
s32 func_01EE635C(Page *page) {
    s32 state;
    s32 data;
    s32 length;

    func_01EA7538();
    state = page->f5B10;
    if (web_get_error() != 0) {
        func_01EE955C(page, -1);
        return -1;
    }
    func_01EF072C(web_get_heap());
    if (page->f5B20 != NULL) {
        page->f5B20->methods->f10(page->f5B20);
    }
    func_01EF072C(web_get_heap());
    switch (state) {
    case -1:
    case 0:
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
        break;
    case 1:
        func_01EE66B0(page, 1);
        if (page->f5B20 == NULL) {
            assert_fail(D_0019B460, 0x169);
        }
        if (page->f5B20->methods->f14(page->f5B20) == 0) {
            func_01EE8D18(page, &page->f6370, &page->f6374);
            if (func_01EE98D8(page, 0) != NULL) {
                if (busy(&page->f3538) == 0 && is_waiting(page)) {
                    if (func_01EE83D8(page, 1) != 1) {
                        func_01EE955C(page, 9);
                    }
                }
            } else if (busy(&page->f3538) == 0 && is_waiting(page)) {
                if (func_01EE83D8(page, 1) != 1) {
                    func_01EE955C(page, 8);
                }
            } else if (page->f6370 == 0) {
                func_01EE955C(page, 0);
            }
        }
        break;
    case 10:
        if (page->f5B20->methods->f14(page->f5B20) == 0) {
            func_01EE8D18(page, &data, &length);
            if (page->f3538.f4D0 == 0 && page->f3514 != 0) {
                if (func_01EE83D8(page, 2) == 1) {
                    func_01EE955C(page, 1);
                }
            } else {
                func_01EE955C(page, 0);
            }
        }
        break;
    case 6:
        if (page->f5B20->methods->f14(page->f5B20) == 0) {
            func_01EE8D18(page, &data, &length);
            if (page->f3538.f4D0 == 0 && page->f3514 != 0) {
                if (func_01EE83D8(page, 2) == 1) {
                    func_01EE955C(page, 1);
                }
            } else {
                func_01EE955C(page, 3);
            }
        }
        break;
    case 9:
        if (page->f5B20->methods->f14(page->f5B20) == 0) {
            func_01EE8D18(page, &data, &length);
            if (page->f3538.f4D0 == 0 && is_waiting(page)) {
                if (func_01EE83D8(page, 1) == 1) {
                    func_01EE955C(page, 1);
                }
            } else {
                func_01EE955C(page, 2);
            }
        }
        break;
    case 8:
        if (page->f5B20->methods->f14(page->f5B20) == 0) {
            func_01EE8D18(page, &data, &length);
            if (state == page->f5B10 && (page->f3538.f4D0 != 0 || page->f1A78 == 0)) {
                func_01EE955C(page, 11);
            } else if (func_01EE83D8(page, 1) == 1) {
                func_01EE955C(page, 1);
            }
        }
        break;
    default:
        assert_fail(D_0019B460, 0x212);
        break;
    }
    if (web_get_error() != 0) {
        func_01EE955C(page, -1);
    }
    return page->f5B10;
}
