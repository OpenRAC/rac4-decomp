/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    u8 *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q mtx[3];
};

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern f32 lerp_float(f32, f32, f32);
extern void surface_mark_draw_billboard(Moby *, vu0_q *, f32, s32, f32);

/* Draws two billboards at heights along the moby's third axis, each with the weight its lane has now. */
void surface_mark_draw_billboards(Moby *moby) {
    f32 *lane;
    s32 i;
    vu0_q v;

    if (multiplayer_match_mode == 0 && coop_campaign_active == 1)
        return;
    lane = (f32 *)(moby->vars + 0x50);
    for (i = 0; i < 2; i++) {
        f32 weight;
        s32 count;
        f32 most;

        v = vu0_join(vu0_pair_const(0, 0), vu0_z_and_zero(lane[0] * lane[-4]));
        v = vu0_turn(v, moby->mtx);
        v = vu0_add_xyz(v, moby->pos);
        weight = lerp_float(1.0f, 0.5f, *lane);
        most = 96.0f;
        if (*lane < 0.1f)
            count = (s32)(*lane * most * 10.0f);
        else
            count = (s32)((1.0f - *lane) * most);
        surface_mark_draw_billboard(moby, &v, weight, count, 0.015f);
        lane++;
    }
}
