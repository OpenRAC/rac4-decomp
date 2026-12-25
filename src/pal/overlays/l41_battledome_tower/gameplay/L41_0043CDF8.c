/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[4];
    u32 colour;
    u8 opacity;
    u8 pad9[3];
    f32 size;
    vu0_q position;
} Sprite;
typedef struct { s32 f0; u8 *glow; u8 pad8[0x28]; Sprite *sprites[4]; } Vars;
typedef struct { s32 f0; s32 f4; s32 f8; } Colours;

extern u32 game_frame_count;
f32 D_0022198C[1] = {1.25f};
f32 D_00221990[1] = {0.5f};
s32 D_00221994 = 1;
s32 D_00221998 = 0x35;
extern s32 func_L41_0043B318(u8 *);
extern s32 func_L41_0043B598(s32);
extern Colours *func_L41_0043CD90(s32);
extern s32 func_00454480(s32, s32, f32);
extern Sprite *func_L01_005CE1B8(const vu0_q *, u32, u8, s32, s32, s32, s32, s32, f32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Draws the four pulsing glow sprites of a pickup, either at its attached object or above it. */
void func_L41_0043CDF8(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    Colours *colours;
    vu0_q saved[2];
    vu0_q centre;
    s32 key;
    s32 i;
    s32 t;
    s32 color;
    s32 alpha;
    f32 scale;

    if (!func_L41_0043B318(moby)) {
        return;
    }
    if (vars->glow && !vars->glow[0x31]) {
        return;
    }
    key = func_L41_0043B598(vars->f0);
    if (!key) {
        return;
    }
    colours = func_L41_0043CD90(key);
    if (vars->glow) {
        centre = vu0_scale_xyz(*(vu0_q *)vars->glow, vu0_const_x(0x3A800000));
    } else {
        vu0_q up = vu0_resize_in(*(vu0_q *)(moby + 0xE0), 0.75f, saved);
        centre = vu0_add_xyz(*(vu0_q *)(moby + 0x10), up);
    }
    for (i = 0; i < 4; i++) {
        t = 212 - frames_50((game_frame_count + i * 20) & 0xFF);
        color = func_00454480(colours->f0, colours->f4, fabs_asm(0.5f - (f32)t / 212.0f));
        alpha = *(u8 *)&game_frame_count;
        if (i & 2) {
            alpha = alpha * 2;
        }
        if (i & 1) {
            alpha = 255 - alpha;
        }
        scale = 2.0f;
        if (vars->glow) {
            scale = *(f32 *)(vars->glow + 0x70) / ((f32 *)*(u8 **)(vars->glow + 0x24))[9];
        }
        if (vars->sprites[i]) {
            Sprite *sprite = vars->sprites[i];
            sprite->colour = color;
            sprite->position = centre;
            sprite->opacity = alpha;
            sprite->size = (D_0022198C[0] + (f32)i * D_00221990[0]) * scale * 210000.0f;
        } else {
            vars->sprites[i] = func_L01_005CE1B8(&centre, color, alpha, D_00221998, D_00221994, -1, 0, 0,
                                                 (D_0022198C[0] + (f32)i * D_00221990[0]) * scale);
        }
    }
    moby[0x30] = 0xFF;
}
