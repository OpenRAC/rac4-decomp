/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 texture; u8 pad1; u8 flags; u8 type; u8 pad4[4]; f32 angle; u32 color; vu0_q pos; } Star;
typedef struct { u8 pad0[8]; s16 count; u8 padA[0x1C - 0xA]; Star *stars; } Sky;
extern struct { Sky *p; } sprite_state;
extern s32 rand_below(s32);
extern s32 random_next_int(void);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);

/* Puts the alpha byte on a colour. */
static __inline__ s32 add_alpha(s32 alpha, s32 color) { return alpha + color; }

/* Creates the given number of sky stars with random position on the dome, size, tint and alpha;
   a nonzero second argument mirrors them to one side. */
void sky_generate_stars(s32 count, s32 moving) {
    s32 i;

    sprite_state.p->count = count;
    for (i = 0; i < sprite_state.p->count; i++) {
        Star *star = &sprite_state.p->stars[i];
        f32 size, yaw, pitch;
        f32 a[2];
        s32 tint, alpha, vf15;

        *(u16 *)&star->color = rand_below(0x100);
        star->texture = rand_below(2);
        star->flags = (random_next_int() >> 16) & 1;
        star->type = 0x48;
        star->angle = rand_angle();
        size = (rand_below(0x58) + 0x38) * 0.00390625f;
        if (0.4f < size) {
            star->flags = 1;
        }
        star->pos = vu0_set_w(star->pos, vu0_w_float(size));
        yaw = rand_angle();
        pitch = rand_range_signed(-1.0f, 1.0f);
        pitch *= -fabs_asm(pitch);
        pitch *= 3.1415927f;
        vu0_sin_cos(yaw, a, vf15);
        {
            f32 x0 = a[0], y0 = a[1], x1, y1;

            vu0_sin_cos(pitch, a, vf15);
            x1 = a[0];
            y1 = a[1];
            if (moving) {
                x1 = fabs_asm(x1);
            }
            star->pos = vu0_set_xyz(star->pos, vu0_join(vu0_quad_floats(y0 * y1 * 50.0f, x0 * y1 * 50.0f), vu0_z_and_zero(x1 * 50.0f)));
        }
        tint = rand_below(0x20);
        alpha = rand_below(0x38) << 24;
        if ((random_next_int() >> 16) & 1) {
            star->color = add_alpha(alpha, (tint << 16) + 0x38505050);
        } else {
            star->color = add_alpha(alpha, (tint << 8) + 0x38505050) | tint;
        }
    }
}
