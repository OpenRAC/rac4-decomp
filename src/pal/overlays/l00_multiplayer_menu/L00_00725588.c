#include "common.h"
typedef struct {
    u8 pad[0x108];
    u8 *item;
    u8 gap[12];
    int state, action;
} Menu;
extern u8 *D_L00_002234A4;
extern Menu *D_L00_00220DD4;
extern char D_L00_00220F08[];
extern char *func_0045E850(int);
extern int func_L00_00719A28(Menu *, char *, char *, int, int, int, int, f32);
int func_L00_00725588(u8 *p) {
    u8 *st = *(u8 **)(D_L00_002234A4 + 60);
    Menu *m = D_L00_00220DD4;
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
            func_L00_00719A28(m, func_0045E850(0x1732), D_L00_00220F08, 4, 0, 0, 0, 0.6f);
            m->state = 42;
        }
        return 1;
    }
    return 0;
}
