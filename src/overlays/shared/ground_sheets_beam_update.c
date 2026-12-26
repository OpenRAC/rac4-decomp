/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q place;
    u8 pad10[0x20];
    u8 linked;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern vu0_q ground_sheet_lift_axis[];
/* The up direction. */
vu0_q *ground_sheet_lift_axis_ptr = ground_sheet_lift_axis;
extern void ground_sheets_draw_fading(Moby *);
extern void shot_glow_draw(Moby *);
extern void ground_sheets_draw_colored(Moby *);
extern void func_L01_0047CD20(Moby *);
extern void growing_sheets_draw(Moby *, vu0_q);

/* Updates the object and its beam, which starts a little above it and may end a little below another place. */
void ground_sheets_beam_update(Moby *moby) {
    vu0_q lift = vu0_const_x(0x3E4CCCCD);
    Vars *vars = moby->vars;

    ground_sheets_draw_fading(moby);
    shot_glow_draw(moby);
    ground_sheets_draw_colored(moby);
    growing_sheets_draw(moby, vu0_add_xyz(moby->position, vu0_scale_xyz(*ground_sheet_lift_axis_ptr, lift)));
    func_L01_0047CD20(moby);
    if (vars->linked != 0) {
        growing_sheets_draw(moby, vu0_sub_xyz(vars->place, vu0_scale_xyz(*ground_sheet_lift_axis_ptr, lift)));
    }
}
