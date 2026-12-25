/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct V_0049A7E8 {
    u8 pad0[0x18];
    f32 last_health_p1;
    f32 last_health_p2;
    s32 pause_timer[3];
    s32 health_pause_timer;
} V_0049A7E8;

typedef struct M_0049A7E8 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    V_0049A7E8 *vars;
} M_0049A7E8;

typedef struct G_0049A7E8 {
    u8 pad0[0x2E20];
    f32 unk2E20;
} G_0049A7E8;

M_0049A7E8 *announcer_moby = 0;
extern s32 game_state;
extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
extern G_0049A7E8 *func_006658C0(s32);
extern s32 func_L00_005A00F8(void);
extern s32 func_L00_005BC980(void *);
extern s32 func_L01_0049A8F0(M_0049A7E8 *);
extern void func_L01_0049A9C0(M_0049A7E8 *);

/* Updates the active announcer moby: runs its two pause timers, plays a comment when allowed and
   records both players' health. */
void func_L01_0049A7E8(M_0049A7E8 *moby) {
    V_0049A7E8 *vars;
    M_0049A7E8 *active;
    u8 t;

    vars = moby->vars;
    if (func_L01_0049A8F0(moby) != 0) {
        return;
    }
    active = announcer_moby;
    if (active != moby) {
        return;
    }
    if ((u32)(game_state - 1) < 2) {
        return;
    }
    if (func_L00_005A00F8() != 0) {
        return;
    }
    t = active->state;
    if (t == 1 && func_L00_005BC980(&vars->pause_timer) != 0) {
        func_L00_005BC980(&vars->health_pause_timer);
        if (D_0024AD20[0] != t && D_0024AD4C[0] <= 0) {
            if (vars->health_pause_timer <= 0) {
                func_L01_0049A9C0(active);
            }
        } else if (vars->health_pause_timer < 300) {
            vars->health_pause_timer = 300;
        }
    }
    vars->last_health_p1 = func_006658C0(0)->unk2E20;
    vars->last_health_p2 = func_006658C0(1)->unk2E20;
}
