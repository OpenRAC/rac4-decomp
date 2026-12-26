#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
extern u8 game_settings[];

extern void net_run_wait_begin_callback(void);
extern void net_run_wait_update_callback_pal(void);
extern s32 timer_get_ticks(void);
extern long func_0012FEB0(s32, long);
extern void mp_menu_web_result_reset(Ctx *, s32);
extern void mp_web_manager_update(Ctx *);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box_pal(Ctx *a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

/* Starts an online request with the given string and waits for it, up to 300000 ms per attempt,
   offering a retry dialog after a failure or timeout. Returns 1 when the menu's success flag was
   set. */
s32 mp_profile_menu_wait_for_login(Self *self, s32 arg)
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
    net_run_wait_begin_callback();
    g = game_settings;
    do {
        start = func_0012FEB0(timer_get_ticks(), 0x24000);
        mp_menu_web_result_reset(mp_menu_manager, arg);
        if (g[0xBD] != 2) {
            vt = self->xD0->vt;
            vt->show(self->xD0, text_get(0x3772));
        }
        while (done == 0) {
            net_run_wait_update_callback_pal();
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
            if (mp_menu_show_message_box_pal(c2, text_get(0x2ED6), text_get(0x3773), 0x18, 0.6f, 0, 0, 0) == 8) {
                done = 0;
            }
        }
    } while (done == 0);
    return result;
}
