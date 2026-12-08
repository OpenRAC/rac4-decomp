/* cflags: @ee296 -O2 -G0 */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_01E9B700 declared unprototyped and called with three arguments.
 * Retail passes three arguments to func_01E9B700, which src/net/01E9B700.c defines with one
 * (u8 *), so this extern disagrees with its definition and the file cannot go to src/.
 * Reproduce: python3 tools/check_func.py --version pal func_01E9C678 nonmatching/pal/net/func_01E9C678.c --diff
 */
#include "common.h"

typedef struct Node {
    char _p0[0x10];
    s32 f10;
    char _p14[4];
    s32 f18;
    s32 f1C;
    char _p20[0xC];
    struct Node *f2C;
    char _p30[4];
    s32 f34;
    struct Node *f38;
    struct Node *f3C;
} Node;

extern Node *D_00167EEC;
extern Node *D_00167EF0;
extern s32 D_00167EF4;

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9D828(void *, s32, void *);
extern s32 func_01E9B700();
extern s32 func_01E9DD18(void *p);

/* Sends a request for p's id, releases each of p's pending entries, unlinks the node with p's id from the
 * D_00167EEC list (fixing the tail D_00167EF0) and releases p. */
s32 func_01E9C678(void *arg0, void *arg1, Node *p, s32 arg3) {
    s32 request[4];
    s32 response[20];
    Node *n = D_00167EEC;
    Node *next;
    s32 ret;

    response[17] = 0;
    response[16] = 0;
    func_0011A518(request, 0, 12);
    request[0] = 4;
    request[1] = p->f10;
    ret = func_01E9D828(request, 12, response);
    while (p->f38 != 0) {
        func_01E9B700(D_00167EF4, p->f38->f18, p->f38->f1C);
        p->f38 = p->f38->f2C;
    }
    if (n->f10 == p->f10) {
        D_00167EEC = n->f3C;
        if (n->f3C == 0) {
            D_00167EF0 = 0;
        }
    } else {
        while (n != 0 && (next = n->f3C) != 0) {
            if (next->f10 == p->f10) {
                n->f3C = next->f3C;
                if (D_00167EF0 == next) {
                    D_00167EF0 = n;
                }
                break;
            }
            n = next;
        }
    }
    if (p->f34 != 0) {
        func_01E9DD18(&p->f34);
    }
    func_01E9DD18(&p);
    return ret;
}
