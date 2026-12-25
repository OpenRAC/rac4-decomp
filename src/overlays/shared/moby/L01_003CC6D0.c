/* cflags: -G8 */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int vu0_q __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 zone;
    u8 id;
    u8 pad9[0x4E - 9];
    u8 inside;
} Ctx;

typedef struct {
    u8 pad0[0x20];
    u8 mode;
    u8 pad21[0xAC - 0x21];
    Ctx *ctx;
} Moby;

s32 D_00220B78 = 0;
extern s32 D_00220B74;
extern s32 D_00269940[];
extern s32 game_frame_count;
extern s32 D_0022045C;
typedef struct {
    vu0_q pos;
    u8 pad10[0x390 - 0x10];
    u8 path[1];
} Track;

extern Track cameras;
extern s32 func_L01_003CC830(Moby *, Ctx *);
extern void moby_set_state(void *, s32, s32);
extern void screen_layers_drift_update(vu0_q, void *);
extern void screen_layers_wander_update(void);
extern void func_L00_0068D478(void);

/* Update of a zone moby: sets it up on first run, then switches between two states as the
   current zone matches its own, keeps D_0022045C and D_00220B74 up to date and, while inside,
   calls three routines with the camera position. */
void func_L01_003CC6D0(Moby *moby)
{
    Ctx *vars = moby->ctx;

    if (moby->mode == 0 && func_L01_003CC830(moby, vars) == 0) {
        return;
    }
    switch (moby->mode) {
    case 1:
        if (D_00269940[0] != vars->zone) {
            moby_set_state(moby, 2, -1);
            return;
        }
        D_00220B74 = game_frame_count;
        if (D_0022045C >= 0) {
            D_0022045C = vars->id;
        }
        if (vars->inside == 0 && D_00220B78 == 0) {
            return;
        }
        screen_layers_drift_update(cameras.pos, cameras.path);
        screen_layers_wander_update();
        func_L00_0068D478();
        return;
    case 2:
        if (D_00269940[0] == vars->zone) {
            func_L01_003CC830(moby, vars);
            moby_set_state(moby, 1, -1);
            if (D_0022045C >= 0) {
                D_0022045C = vars->id;
            }
            D_00220B74 = game_frame_count;
        } else if (D_00220B74 != game_frame_count && D_0022045C >= 0) {
            D_0022045C = 0;
        }
        return;
    }
}
