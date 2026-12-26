/* cflags: -G0 -mno-split-addresses @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x48];
    f32 scale;
    s16 angle;
    u8 pad4E[0x7];
    u8 frame;
} Moby;

typedef struct {
    u8 pad0[0x640];
    f32 scale;
    s32 angle;
    s32 frame;
    u8 pad64C[0xC];
    f32 progress;
    f32 delta;
    u8 pad660[0x11E8];
    s32 locked;
    u8 pad184C[0xD78];
    f32 rate;
    u8 pad25C8[0xA5];
    u8 busy;
    u8 pad266E[0x882];
    Moby *moby;
    u8 pad2EF4[0x68];
    s32 target;
} Player;

extern u8 D_0022057A;
extern void gui_moby_animate_and_draw(void *);
extern f32 moby_compute_anim_time(void *);
extern void moby_update_pose(void *);
extern void func_L00_006CBE80(u8 *player);

// Copies frame, scale * rate and angle into the player's moby, runs `gui_moby_animate_and_draw` on it and reads them
// back, stores the new progress from `moby_compute_anim_time` and its increase (or half the scale), then calls
// `moby_update_pose` on the moby unless busy and locked are 0, D_0022057A is set and target is negative.
void hero_update_animation(Player *player) {
    Moby *moby = player->moby;
    f32 prev;
    f32 cur;

    moby->frame = player->frame;
    moby->scale = player->scale * player->rate;
    moby->angle = player->angle;
    gui_moby_animate_and_draw(moby);
    player->frame = moby->frame;
    player->scale = moby->scale / player->rate;
    player->angle = moby->angle;
    func_L00_006CBE80((u8 *)player);
    prev = player->progress;
    cur = moby_compute_anim_time(moby);
    player->progress = cur;
    if (prev <= cur) {
        player->delta = cur - prev;
    } else {
        player->delta = player->scale * 0.5f;
    }
    if (player->busy != 0 || D_0022057A == 0 || player->target >= 0 || player->locked != 0) {
        moby_update_pose(moby);
    }
}
