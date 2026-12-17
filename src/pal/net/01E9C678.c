/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_transfer.h"

typedef struct Node {
    char _p0[0x10];
    s32 f10;
    char _p14[4];
    u8 *first;
    u8 *second;
    char _p20[0xC];
    struct Node *f2C;
    char _p30[4];
    s32 f34;
    struct Node *f38;
    struct Node *f3C;
} Node;

extern Node *D_00167F6C__pal;
extern Node *D_00167F70__pal;
extern u8 *D_00167F74__pal;

extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9B700(u8 *, u8 *, u8 *);
extern s32 func_01E9DD18(void *p);

/* Sends a request for p's id, releases each of p's pending entries, unlinks the node with p's id from the
 * D_00167F6C__pal list (fixing the tail D_00167F70__pal) and releases p. */
s32 func_01E9C678__pal(void *arg0, void *arg1, Node *p, s32 arg3) {
    s32 request[4];
    s32 response[20];
    Node *n = D_00167F6C__pal;
    Node *next;
    s32 ret;

    response[17] = 0;
    response[16] = 0;
    func_0011A518(request, 0, 12);
    request[0] = 4;
    request[1] = p->f10;
    ret = func_01E9D828(request, 12, response);
    while (p->f38 != 0) {
        func_01E9B700(D_00167F74__pal, p->f38->first, p->f38->second);
        p->f38 = p->f38->f2C;
    }
    if (n->f10 == p->f10) {
        D_00167F6C__pal = n->f3C;
        if (n->f3C == 0) {
            D_00167F70__pal = 0;
        }
    } else {
        while (n != 0 && (next = n->f3C) != 0) {
            if (next->f10 == p->f10) {
                n->f3C = next->f3C;
                if (D_00167F70__pal == next) {
                    D_00167F70__pal = n;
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
