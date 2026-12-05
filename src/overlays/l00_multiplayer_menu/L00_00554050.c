/* cflags: @ee29 -O2 -G0 */
#include "menu_node_pool.h"

extern void func_0011A518(void *, s32, s32);
extern void *func_004FAD00(void *, s32, s32);
extern void *func_L00_004FACD8(unsigned int);

/* grows a pool of 40-byte nodes, rebasing the node links after a realloc */
s32 func_L00_00554050(MenuNodePool *arg0, u32 arg1) {
    MenuNode *old;
    MenuNode *end;
    MenuNode *p;
    u32 i;
    u32 q;
    s32 moved;

    if (arg0->count >= arg1) {
        return 0;
    }
    if (arg0->ownership & 2) {
    if (arg0->nodes == 0) {
        moved = 0;
        p = func_L00_004FACD8(arg1 * sizeof(MenuNode));
        func_0011A518(p, 0, arg1 * sizeof(MenuNode));
    } else {
        moved = 1;
        p = func_004FAD00(arg0->nodes, arg1 * sizeof(MenuNode), arg0->capacity * sizeof(MenuNode));
        func_0011A518(&p[arg0->capacity], 0, (arg1 - arg0->capacity) * sizeof(MenuNode));
    }
    if (p == 0) {
        return 5;
    }
    old = arg0->nodes;
    if (old != p && moved) {
        end = &old[arg0->count];
        for (i = 0; i < arg0->count; i++) {
            q = p[i].f18;
            if (q >= (u32)old && q <= (u32)end) {
                q = (u32)&p[(MenuNode *)q - old];
                p[i].f18 = q;
            }
            q = p[i].f1C;
            if (q >= (u32)old && q <= (u32)end) {
                q = (u32)&p[(MenuNode *)q - old];
                p[i].f1C = q;
            }
            q = p[i].f20;
            if (q >= (u32)old && q <= (u32)end) {
                q = (u32)&p[(MenuNode *)q - old];
                p[i].f20 = q;
            }
        }
    }
    arg0->capacity = arg1;
    arg0->nodes = p;
    return 0;
    }
    return 6;
}
