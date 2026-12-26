#include "common.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    u8 vec[0x60];
    f32 f70;
} S_4DC928;
s32 spinning_projectile_glow_texture = 0;
s32 spinning_projectile_core_texture = 0;
s32 spinning_projectile_glow_color = 0;
s32 spinning_projectile_core_color = 0;
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void turret_shot_draw(u8 *, int, f32, int, int, f32, f32, int, S_4DC928 *);

/* from rac2-decomp's func_L16_003E70E0 */
void projectile_draw_glow_l05(S_4DC928 *a0) {
    turret_shot_draw(a0->vec, spinning_projectile_glow_color, a0->f70,
                      rand_int(0x5F, 0x6F), spinning_projectile_glow_texture, rand_angle(),
                      1.0f, 2, a0);
    {
        f32 half = a0->f70 * 0.5f;
        turret_shot_draw(a0->vec, spinning_projectile_core_color, half,
                          rand_int(0x6F, 0x7F), spinning_projectile_core_texture,
                          rand_angle(), 1.0f, 2, a0);
    }
}
