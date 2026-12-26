/* cflags: -G16 */
#include "vu0.h"
#include "pal/station_effect_timers.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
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
extern void spark_spawn_falling(vu0_q, f32);
extern void spark_spawn_rising(vu0_q, f32);
extern void speck_spawn_orbiting(vu0_q, f32);

/* Emit a burst every ten frames. The sign of the countdown selects the effect. */
void hero_teleport_effect_update(Object *obj, Player *player)
{
    Vars *vars = obj->vars;
    s32 index = -1;
    s32 negative;
    s32 i;

    if (player->local)
        index = player->methods->getIndex(player);
    if (index != -1) {
        if (view_flash_intensity[index] > 0.0f) {
            view_flash_intensity[index] -= 0.05f;
            if (view_flash_intensity[index] < 0.0f)
                view_flash_intensity[index] = 0.0f;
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
                    spark_spawn_falling(player->position, 1.0f);
            } else {
                for (i = 99; i >= 0; i--)
                    spark_spawn_rising(player->position, 1.0f);
            }
        }
        for (i = 0; i < ((75 - vars->timer) / 6) * 0.5f; i++)
            speck_spawn_orbiting(player->position, 1.0f - ((50.0f - vars->timer) / 50.0f) * 0.75f);

        if (vars->timer == 0 && index != -1 && !negative)
            view_flash_intensity[index] = 0.6f;
        if (negative && vars->timer == 46 && index != -1)
            view_flash_intensity[index] = 0.6f;
        if (negative)
            vars->timer = -vars->timer;
    }
}
