/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 alpha;
    u8 pad9[3];
    f32 size;
    vu0_q position;
} Glow;

typedef struct {
    u8 pad0[0x20];
    Glow *glow[4];
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Model;

typedef struct {
    vu0_q position;
    u8 pad10[0x14];
    Model *model;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u8 pad32[0x3E];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

extern u32 game_frame_count;
f32 D_002211E4 = 2.5f;
f32 D_002211E8 = 0.5f;
s32 D_002211EC = 1;
s32 D_002211F0 = 0x35;
extern s32 color_mix(s32, s32, f32);
extern Glow *func_L01_005C9898(vu0_q *, s32, u8, s32, s32, s32, s32, s32, f32);

static __inline__ void set_color(s32 *out, s32 color) {
    *out = color;
}

static __inline__ void set_place(vu0_q *out, vu0_q place) {
    *out = place;
}

/* Draws the four pulsing glow rings around an object: spawns the ones that are missing and updates the others. */
void func_L01_00427D20(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q position;
    s32 i;

    position = vu0_scale_xyz(moby->position, vu0_const_x(0x3A800000));
    if (moby->f31 != 0) {
        for (i = 0; i < 4; i++) {
            s32 t = 255 - ((game_frame_count + i * 20) & 0xFF);
            s32 color = color_mix(0x200AD7EC, 0x5AE9F8, fabs_asm(0.5f - (f32)t / 255.0f));
            s32 alpha = *(u8 *)&game_frame_count;
            f32 scale;
            Glow *glow;

            if (i & 2) {
                alpha = alpha * 2;
            }
            if (i & 1) {
                alpha = 255 - alpha;
            }
            scale = moby->scale / moby->model->scale;
            glow = vars->glow[i];
            if (glow != NULL) {
                set_place(&glow->position, position);
                set_color(&glow->color, color);
                glow->alpha = alpha;
                glow->size = (D_002211E4 + i * D_002211E8) * scale * 210000.0f;
            } else {
                vars->glow[i] = func_L01_005C9898(&position, color, alpha, D_002211F0, D_002211EC, -1, 0, 0,
                                                  (D_002211E4 + i * D_002211E8) * scale);
            }
        }
        moby->f30 = 0xFF;
    }
}
