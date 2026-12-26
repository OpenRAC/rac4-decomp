/* cflags: -mvu0-use-vf0-vf3 -fno-schedule-insns */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern void beam_init(void *, void *, void *);
static u32 D_0021E488[2] = {0x80805040, 0x40007eff};
static u32 mine_launcher_beam_trail_colors[2] = {0x40803020, 0x20000080};
static u32 mine_launcher_outer_beam_colors[2] = {0x80007eff, 0x40805040};
static u32 mine_launcher_outer_beam_trail_colors[2] = {0x40000080, 0x20803020};

/* Sets up the seven beam records in the moby's private data and sets the w of the two vectors at
   0x80 and 0xA0. */
void mine_launcher_beams_init(u8 *moby)
{
    u8 *vars = *(u8 **)(moby+0xac);
    vu0_q v1, v2, w;
    beam_init(vars+0x110, D_0021E488, mine_launcher_beam_trail_colors);
    beam_init(vars+0x190, D_0021E488, mine_launcher_beam_trail_colors);
    beam_init(vars+0x210, D_0021E488, mine_launcher_beam_trail_colors);
    beam_init(vars+0x290, mine_launcher_outer_beam_colors, mine_launcher_outer_beam_trail_colors);
    beam_init(vars+0x310, mine_launcher_outer_beam_colors, mine_launcher_outer_beam_trail_colors);
    beam_init(vars+0x390, mine_launcher_outer_beam_colors, mine_launcher_outer_beam_trail_colors);
    beam_init(vars+0x410, mine_launcher_outer_beam_colors, mine_launcher_outer_beam_trail_colors);
    w = vu0_w_const(0x3f80);
    v1 = *(vu0_q *)(vars+0x80);
    v2 = *(vu0_q *)(vars+0xa0);
    v2 = vu0_set_w(v2, w);
    v1 = vu0_set_w(v1, w);
    *(vu0_q *)(vars+0xa0) = v2;
    *(vu0_q *)(vars+0x80) = v1;
}
