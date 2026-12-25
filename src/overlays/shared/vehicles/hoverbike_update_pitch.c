/* cflags: -ffast-math */
#include "common.h"
#include "names/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 D_002221C0[];

typedef struct {
    u8 pad0[0xF4];
    f32 pitch;
} ObjA;

typedef struct {
    u8 pad0[0x1C4];
    f32 pitch_speed;
} ObjB;

extern s32 hoverbike_get_ground_pitch(ObjA *, ObjB *, f32 *);
extern void func_L02_00547468(f32 *, f32 *, f32, f32, f32, f32);

/* Eases the hoverbike's pitch towards the slope of the ground under it; with no ground contact
   the pitch speed dies down or the pitch returns to the last slope. */
void hoverbike_update_pitch(ObjA *moby, ObjB *vars)
{
    f32 slope[4];
    f32 error;
    f32 speed;
    s32 grounded;

    grounded = hoverbike_get_ground_pitch(moby, vars, slope);
    error = slope[0] - moby->pitch;
    if (grounded) {
        vars->pitch_speed = MAX(-0.837758124f, MIN(0.837758124f, vars->pitch_speed * 0.85f + MAX(-0.104719765f, MIN(0.104719765f, error * 0.05f))));
    } else {
        speed = vars->pitch_speed;
        if (error * speed < D_002221C0[0]) {
            if (speed < 0.0f) {
                vars->pitch_speed = MIN(0.0f, speed + 0.00242406852f);
            } else {
                vars->pitch_speed = MAX(0.0f, speed - 0.00242406852f);
            }
        } else if (0.0f < moby->pitch) {
            func_L02_00547468(&moby->pitch, &vars->pitch_speed, slope[0], 0.000387850945f, 0.000193925473f, 0.00872664712f);
        } else {
            func_L02_00547468(&moby->pitch, &vars->pitch_speed, slope[0], 0.000387850945f, 0.000193925473f, 0.00436332356f);
        }
    }
    moby->pitch = MAX(-0.785398185f, MIN(0.785398185f, moby->pitch + vars->pitch_speed));
}
