/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    f32 position;
    f32 target;
    f32 speed;
    u8 pad10[8];
    s16 sound;
} Inner_400E20;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Inner_400E20 *pvars;
} Arg_400E20;

void proximity_link_start(void);
f32 proximity_link_target_level(Arg_400E20 *);
s32 func_005CF0E0(Arg_400E20 *, s32);
s32 func_005CF748(s32, s32, Arg_400E20 *);
void func_005CF2A0(s32);
void func_0053F5E0(f32 *, f32 *, f32, f32, f32, f32);
void weighted_platform_lower_l06(Arg_400E20 *, f32);
void proximity_link_queue_draw(Arg_400E20 *);
void func_0053C1C8(Arg_400E20 *, s32, s32);

/* Moves a value toward the target from `proximity_link_target_level` with acceleration, playing a looped
   sound while it differs, and changes state when it reaches the target. */
void weighted_platform_update(Arg_400E20 *moby) {
    Inner_400E20 *vars;
    if (moby->pvars == NULL) {
        return;
    }
    if (moby->state == 0) {
        proximity_link_start();
    }
    vars = moby->pvars;
    switch (moby->state) {
        case 1: {
            f32 f0 = proximity_link_target_level(moby);
            vars->target = f0;
            if (vars->position != f0) {
                if (vars->sound != -1 && func_005CF0E0(moby, vars->sound) == 0) {
                    vars->sound = -1;
                }
                if (vars->sound == -1) {
                    vars->sound = func_005CF748(0, 4, moby);
                }
            } else {
                if (vars->sound != -1) {
                    func_005CF2A0(vars->sound);
                    vars->sound = -1;
                }
            }
            func_0053F5E0(&vars->position, &vars->speed, vars->target, 0.01f, 0.01f, 0.05f);
            weighted_platform_lower_l06(moby, vars->position);
            proximity_link_queue_draw(moby);
            break;
        }
        case 2:
            func_0053F5E0(&vars->position, &vars->speed, vars->target, 0.01f, 0.01f, 0.05f);
            weighted_platform_lower_l06(moby, vars->position);
            proximity_link_queue_draw(moby);
            if (vars->position <= vars->target) {
                func_0053C1C8(moby, 3, -1);
            }
            break;
        case 3:
            proximity_link_queue_draw(moby);
            break;
        case 4:
            func_0053F5E0(&vars->position, &vars->speed, vars->target, 0.01f, 0.01f, 0.05f);
            weighted_platform_lower_l06(moby, vars->position);
            proximity_link_queue_draw(moby);
            if (vars->position >= vars->target) {
                func_0053C1C8(moby, 5, -1);
            }
            break;
        case 5:
            break;
    }
}
