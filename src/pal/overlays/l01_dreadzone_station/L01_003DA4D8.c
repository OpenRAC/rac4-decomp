/* cflags: -G16 */
#include "vu0.h"
#include "pal/station_effect_timers.h"
#include "names/pal/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad00[0x4C];
    s32 (*getIndex)(Player *);
} Methods;

struct Player {
    u8 pad00[0x14];
    Methods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x266D - 0xB0];
    u8 local;
};

typedef struct {
    u8 pad00[0x80];
    s32 timer;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Object;

extern s32 game_frame_count;
extern void func_L01_003DA7B8(vu0_q, f32);
extern void func_L01_003DA928(vu0_q, f32);
extern void func_L01_003DAA80(vu0_q, f32);

/* Emit a burst every ten frames. The sign of the countdown selects the effect. */
void func_L01_003DA4D8(Object *obj, Player *player)
{
    Vars *vars = obj->vars;
    s32 index = -1;
    s32 negative;
    s32 i;

    if (player->local)
        index = player->methods->getIndex(player);
    if (index != -1) {
        if (D_00222B60[index] > 0.0f) {
            D_00222B60[index] -= 0.05f;
            if (D_00222B60[index] < 0.0f)
                D_00222B60[index] = 0.0f;
        }
    }

    negative = 0;
    if (vars->timer) {
        if (vars->timer < 0) {
            negative = 1;
            vars->timer = -vars->timer;
        }
        if (game_frame_count % 10 == 0) {
            if (negative) {
                for (i = 99; i >= 0; i--)
                    func_L01_003DA7B8(player->position, 1.0f);
            } else {
                for (i = 99; i >= 0; i--)
                    func_L01_003DA928(player->position, 1.0f);
            }
        }
        for (i = 0; i < ((75 - vars->timer) / 6) * 0.5f; i++)
            func_L01_003DAA80(player->position, 1.0f - ((50.0f - vars->timer) / 50.0f) * 0.75f);

        if (vars->timer == 0 && index != -1 && !negative)
            D_00222B60[index] = 0.6f;
        if (negative && vars->timer == 46 && index != -1)
            D_00222B60[index] = 0.6f;
        if (negative)
            vars->timer = -vars->timer;
    }
}
