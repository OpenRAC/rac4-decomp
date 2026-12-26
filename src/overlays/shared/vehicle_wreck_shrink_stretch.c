/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x4C]; f32 f4C; u8 pad50[8]; f32 stretch; } VehicleWreckVars;
typedef struct { u8 pad0[0x70]; f32 scale; u8 pad74[0x38]; VehicleWreckVars *vars; u8 padB0[0x10]; vu0_q fC0; vu0_q fD0; vu0_q up_direction; } Moby;

extern void vehicle_wreck_move_parts(Moby *);

/* Lets a stretched moby shrink back a little each tick and scales its axes and radius to match. */
void vehicle_wreck_shrink_stretch(Moby *moby) {
    VehicleWreckVars *vars = moby->vars;
    f32 other;

    if (vars->stretch > 1.0f) {
        vars->stretch -= 0.00005f;
        vars->stretch = vars->stretch < 1.0f ? 1.0f : vars->stretch;
        other = vars->f4C;
        if (vars->stretch != 1.0f) {
            vu0_q scale;
            register vu0_q first __asm__("vf2"); /* FAKEMATCH: a pin; local-alloc serves the scale first and gives it $vf2, the disc has it behind both axes. */
            register vu0_q second __asm__("vf1"); /* FAKEMATCH: a pin, as for first. */

            scale = vu0_float_x(vars->stretch * 1.0007f);
            first = moby->fC0;
            second = moby->fD0;
            first = vu0_scale_xyz(first, scale);
            second = vu0_scale_xyz(second, scale);
            moby->fC0 = first;
            moby->fD0 = second;
        }
        if (other != 1.0f) {
            moby->up_direction = vu0_scale_xyz(moby->up_direction, vu0_float_x(other));
        }
        moby->scale *= vars->stretch;
    }
    vehicle_wreck_move_parts(moby);
}
