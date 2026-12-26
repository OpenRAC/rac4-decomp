/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 D_00222270[];

typedef struct {
    u8 pad0[0xF4];
    f32 pitch;
} ObjA;

typedef struct {
    u8 pad0[0x1C4];
    f32 pitch_speed;
} ObjB;

extern s32 hoverbike_get_ground_pitch(ObjA *, ObjB *, f32 *);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);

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
        vars->pitch_speed = MAX(-1.0053097f, MIN(1.0053097f, vars->pitch_speed * 0.821106195f + MAX(-0.125663713f, MIN(0.125663713f, error * 0.0347927622f))));
    } else {
        speed = vars->pitch_speed;
        if (error * speed < D_00222270[0]) {
            if (speed < 0.0f) {
                vars->pitch_speed = MIN(0.0f, speed + 0.00349065871f);
            } else {
                vars->pitch_speed = MAX(0.0f, speed - 0.00349065871f);
            }
        } else if (0.0f < moby->pitch) {
            math_approach_accel(&moby->pitch, &vars->pitch_speed, slope[0], 0.000558505359f, 0.000279252679f, 0.0104719764f);
        } else {
            math_approach_accel(&moby->pitch, &vars->pitch_speed, slope[0], 0.000558505359f, 0.000279252679f, 0.00523598818f);
        }
    }
    moby->pitch = MAX(-0.785398185f, MIN(0.785398185f, moby->pitch + vars->pitch_speed));
}
