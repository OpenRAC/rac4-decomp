#include "common.h"
typedef struct {
    u8 pad[0x108];
    u8 *item;
    u8 gap[12];
    int state, action;
} Menu;
extern u8 *D_L00_002233A4;
extern Menu *D_L00_00220D14;
extern char D_L00_00220E40[];
extern char *func_0045E038(int);
extern int func_L00_00719A28(Menu *, char *, char *, int, int, int, int, f32);
int func_L00_00721568(u8 *p) {
    u8 *st = *(u8 **)(D_L00_002233A4 + 60);
    Menu *m = D_L00_00220D14;
    u8 *q, *active;
    if (p[0x390]) {
        q = m->item;
        active = NULL;
        if (q)
            active = (q[168] ^ 1) ? NULL : q;
        if (!active) {
            p[0x390] = 0;
            m->state = 27;
            return 1;
        }
    }
    if (st[48]) {
        q = m->item;
        active = NULL;
        if (q)
            active = (q[168] ^ 1) ? NULL : q;
        if (!active)
            m->action = 8;
        return 1;
    }
    if (*(int *)st < 0) {
        q = m->item;
        active = NULL;
        if (q)
            active = (q[168] ^ 1) ? NULL : q;
        if (!active) {
            func_L00_00719A28(m, func_0045E038(0x1732), D_L00_00220E40, 4, 0, 0, 0, 0.6f);
            m->state = 42;
        }
        return 1;
    }
    return 0;
}
