/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Elem Elem;
typedef struct VTable VTable;

struct VTable {
    char pad[0x18];
    void (*func_18)(Elem *, s32);
    int pad1;
    s32 (*func_20)(Elem *);
    int pad3;
    s32 (*func_28)(Elem *);
};

struct Elem {
    char pad[0xB0];
    VTable *vt;
};

extern void *func_01EE98D8(void *arg0, s32 arg1);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019B460[];

void func_01EE74F0__pal(void *arg0)
{
    s32 i = 0;
    Elem *found = 0;
    s32 flag = 0;

    for (; i < 0x100; i++) {
        Elem *e;
        VTable *vt;

        if (func_01EE98D8(arg0, i) == 0) {
            break;
        }
        e = func_01EE98D8(arg0, i);
        vt = e->vt;
        if (vt->func_20(e) != 0) {
            flag = 1;
        } else {
            e = func_01EE98D8(arg0, i);
            vt = e->vt;
            if (vt->func_28(e) != 0 && found == 0) {
                found = func_01EE98D8(arg0, i);
            } else if (flag != 0) {
                e = func_01EE98D8(arg0, i);
                vt = e->vt;
                if (vt->func_20(e) != 0) {
                    func_01F0C090(D_0019B460, 0x488);
                }
            }
        }
    }

    if (found != 0 && flag == 0) {
        found->vt->func_18(found, 1);
    }
}
