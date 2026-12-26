#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    u128 position;
} Moby;

typedef struct {
    u8 pad000[0x50];
    u128 f50;
    s32 target;
    u8 pad064[0x74 - 0x64];
    s32 target_index;
    u8 pad078[0xA0 - 0x78];
    Moby *target_list[1];
    u8 pad0A4[0x348 - 0xA4];
    f32 health;
    u8 pad34C[0x38F - 0x34C];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x4B0 - 0x48B];
    s32 f4B0;
    u8 pad4B4[9];
    u8 has_aim_position;
    u8 pad4BE[0x4E0 - 0x4BE];
    u128 aim_position;
} ExploderVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    ExploderVars *vars;
} ExploderMoby;

extern int moby_handle_hit(void *);
extern s32 sound_play_moby(int, int, void *);
extern int enemy_blow_up_into_pieces(void *);
extern int moby_set_far_drawing(void *, f32, f32, f32);
extern void frame_queue_push_ntsc(void *);
extern int target_list_update(void *);
extern int timer_tick_pal(s32 *);

/* Per-frame update outside states 8, 9 and 11: plays hit sounds, blows up when health is 0
   (returns 1), and stores the target's position at pvar 0x4E0. */
int exploder_update_damage(ExploderMoby *moby)
{
    ExploderVars *pvars = moby->vars;
    Moby *target;

    int hit_status;
    pvars->f48A = 0;
    if (moby->state == 11 || moby->state == 9 || moby->state == 8)
        return 0;
    pvars->has_aim_position = 0;
    hit_status = moby_handle_hit(moby);
    if (hit_status == 2)
        sound_play_moby(5, 0, moby);
    else if (hit_status >= 2)
        sound_play_moby(0, 0, moby);
    if (pvars->health <= 0.0f) {
        enemy_blow_up_into_pieces(moby);
        return 1;
    }
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
    frame_queue_push_ntsc(moby);
    target_list_update(moby);
    if (pvars->target != 0) {
        pvars->aim_position = pvars->f50;
        pvars->has_aim_position = 1;
    } else if (pvars->target_index >= 0 && (target = pvars->target_list[pvars->target_index]) != NULL) {
        pvars->aim_position = target->position;
        pvars->has_aim_position = 1;
    }
    if (pvars->f4B0 >= 0) {
        if (timer_tick_pal(&pvars->f4B0) != 0) {
            pvars->f38F = 0;
            pvars->f4B0 = -1;
        }
    }
    return 0;
}
