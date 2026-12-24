/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 a; s32 b; } Pair;

typedef struct Obj {
    char _p0[0x45C];
    s32 f45C;
    char _p460[0x8];
    s32 f468;
    char _p46C[0x8];
    void *f474;
} Obj;

typedef struct Source {
    char _p0[0x18];
    Pair f18;
    s32 f20;
} Source;

typedef struct Filter Filter;
struct Filter {
    char _p0[0x8];
    s32 (*f8)(void *, s32, s32 *, Filter *);
    s32 (*fC)(void *, s32, s32, Pair *, s32 *);
};

typedef struct {
    char _p0[0x14];
    void (*f14)(Obj *, s32);
    s32 (*f18)(Obj *);
    void (*f1C)(Obj *, s32, s32);
} Handler;

extern s32 func_01EA0828(void *arg0, s32 arg1, Pair arg2, s32 arg3);
extern s32 func_01EA13B8(void *arg0, u32 arg1);
extern Filter *D_00167FBC;
extern s32 *D_00167EFC;
extern Handler *D_00167FB0;

/* Mode 0: in state 2, runs the two filter callbacks and on success counts the event and calls func_01EA0828, then offers the code to the handler table; modes 1-2: in state 2, offers it to the handler table and calls func_01EA13B8. */
void func_01EA5370__pal(u16 code, u32 mode, Obj *o)
{
    s32 value;

    if (o == 0) {
        return;
    }
    switch (mode) {
    case 0:
        if (o->f468 == 2) {
            value = -1;
            if (D_00167FBC->f8(o->f474, code, &value, D_00167FBC) != 0) {
                return;
            }
            if (D_00167FBC->fC(o->f474, code, value, &((Source *)D_00167EFC)->f18, &((Source *)D_00167EFC)->f20) != 0) {
                return;
            }
            o->f45C++;
            func_01EA0828(o, code, ((Source *)D_00167EFC)->f18, ((Source *)D_00167EFC)->f20);
        }
        if (D_00167FB0 != 0 && D_00167FB0->f18(o)) {
            D_00167FB0->f1C(o, code, 0);
        }
        break;
    case 1:
    case 2:
        if (o->f468 == 2) {
            if (D_00167FB0 != 0 && D_00167FB0->f18(o)) {
                D_00167FB0->f14(o, code);
            }
            func_01EA13B8(o, code);
        }
        break;
    }
}
