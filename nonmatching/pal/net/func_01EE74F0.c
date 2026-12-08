/* cflags: @ee296 -O2 -G8 -fno-gcse -mno-split-addresses -falign-loops=1 -falign-jumps=1 */
/*
 * PAL near match. Stock verdict: BYTES 2/304 (2 words differ).
 * Stock positional PAL relocation audit: 7/7 references agree in both carriers.
 * The final virtual dispatch uses a different load temporary at +0x100 and +0x108.
 * The context and each nonzero slot need valid objects. The final callback result is ignored
 * on the known 01EE7098 path. Reconcile the private virtual-method declarations before an
 * exact landing.
 * The canonical diagnostic data identity D_0019B460 is mapped to 0x0019B4E0 in the current PAL
 * table. The mapped sibling 01EE7A2C corroborates that address.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EE74F0__pal nonmatching/pal/net/func_01EE74F0.c --diff
 */
#include "network_diagnostic.h"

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
extern char D_0019B460[];

void func_01EE74F0__pal(void *arg0)
{
    s32 i = 0;
    Elem *found = 0;
    s32 flag = 0;

    for (; i < 0x100; i++) {
        Elem *e;

        if (func_01EE98D8(arg0, i) == 0) {
            break;
        }
        e = func_01EE98D8(arg0, i);
        if (e->vt->func_20(e) != 0) {
            flag = 1;
        } else {
            e = func_01EE98D8(arg0, i);
            if (e->vt->func_28(e) != 0 && found == 0) {
                found = func_01EE98D8(arg0, i);
            } else if (flag != 0) {
                e = func_01EE98D8(arg0, i);
                if (e->vt->func_20(e) != 0) {
                    func_01F0C090(D_0019B460, 0x488);
                }
            }
        }
    }

    if (found != 0 && flag == 0) {
        found->vt->func_18(found, 1);
    }
}
