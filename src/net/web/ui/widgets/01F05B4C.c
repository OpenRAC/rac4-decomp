/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x254];
    s32 f254;
    s32 f258;
    s32 f25C;
    s32 f260;
} Ring;

extern char D_0019E200[];
extern char D_0019E258[];
extern s32 func_01EEE39C(void);
extern void assert_fail(char *arg0, s32 arg1);

/* Moves the ring cursor by dir (-1 or 1) with wrap-around, keeps the window around it, and notifies when it moved. */
void func_01F05B4C(Ring *r, s32 dir)
{
    s32 old;
    s32 cur;
    s32 start;
    s32 size;
    s32 obj;

    if (r->f258 == 0) {
        return;
    }
    old = r->f25C;
    if (old < r->f260) {
        assert_fail(D_0019E200, 0x1C3);
    }
    if (r->f25C >= r->f260 + r->f254) {
        assert_fail(D_0019E200, 0x1C4);
    }
    cur = r->f25C;
    start = r->f260;
    switch (dir) {
    case -1:
        size = r->f258;
        if (cur == -1) {
            r->f25C = size - 1;
        } else {
            s32 n = (cur + dir + size) % size;
            r->f25C = n;
            if (n < start) {
                r->f260 = n;
            } else if (n >= start + r->f254) {
                r->f260 = start + (size - r->f254);
            }
        }
        break;
    case 1:
        if (cur == -1) {
            r->f25C = 0;
        } else {
            s32 n;
            size = r->f258;
            n = (cur + dir + size) % size;
            r->f25C = n;
            if (n < start) {
                r->f260 = n;
            } else if (n >= start + r->f254) {
                r->f260 = start + dir;
            }
        }
        break;
    }
    if (r->f25C < r->f260) {
        assert_fail(D_0019E200, 0x1EF);
    }
    if (r->f25C >= r->f260 + r->f254) {
        assert_fail(D_0019E200, 0x1F0);
    }
    if (old != r->f25C) {
        obj = func_01EEE39C();
        ((void (*)(s32, s32, char *))(*(s32 **)obj)[3])(obj, 5, D_0019E258);
    }
}
