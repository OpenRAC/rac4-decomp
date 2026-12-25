#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Ctx {
    u8 _p0[0x5C];
    u8 x5C;
    u8 x5D;
} Ctx;

typedef struct VTable {
    u8 _p0[0xE8];
    void (*show)(void *, s32);
} VTable;

typedef struct Obj {
    u8 _p0[0x58];
    VTable *vt;
} Obj;

typedef struct Self {
    u8 _p0[0xD0];
    Obj *xD0;
} Self;

extern Ctx *mp_menu_manager;
extern u8 D_00171DB8[];

extern void func_0015A058(void);
extern void func_0015A080(void);
extern s32 timer_get_ticks(void);
extern long func_0012FEB0(s32, long);
extern void func_L00_0071DE78(Ctx *, s32);
extern void mp_web_manager_update(Ctx *);
extern s32 func_0045E850(s32);
extern s32 func_L00_0071D890(Ctx *a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

/* Starts an online request with the given string and waits for it, up to 300000 ms per attempt,
   offering a retry dialog after a failure or timeout. Returns 1 when the menu's success flag was
   set. */
s32 func_L00_0075AAC8(Self *self, s32 arg)
{
    s32 done;
    s32 result;
    s32 start;
    s32 diff;
    VTable *vt;
    Ctx *c;
    Ctx *c2;
    u8 *g;

    done = 0;
    result = 0;
    func_0015A058();
    g = D_00171DB8;
    do {
        start = func_0012FEB0(timer_get_ticks(), 0x24000);
        func_L00_0071DE78(mp_menu_manager, arg);
        if (g[0xBD] != 2) {
            vt = self->xD0->vt;
            vt->show(self->xD0, func_0045E850(0x3772));
        }
        while (done == 0) {
            func_0015A080();
            mp_web_manager_update(mp_menu_manager);
            diff = func_0012FEB0(timer_get_ticks(), 0x24000) - start;
            c = mp_menu_manager;
            if (c->x5C != 0) {
                done = 1;
                result = 1;
            } else if (c->x5D != 0) {
                done = 1;
            }
            if (diff > 300000) {
                done = 1;
            }
        }
        if (result == 0) {
            c2 = mp_menu_manager;
            if (func_L00_0071D890(c2, func_0045E850(0x2ED6), func_0045E850(0x3773), 0x18, 0.6f, 0, 0, 0) == 8) {
                done = 0;
            }
        }
    } while (done == 0);
    return result;
}
