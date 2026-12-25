/* cflags: -Wuninitialized -Wa,-G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
typedef int solver_s128 __attribute__((mode(TI)));
typedef unsigned int solver_u128 __attribute__((mode(TI)));
typedef solver_s128 s128; typedef solver_u128 u128;
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))
#define M2C_R5900_PAND(a,b) __builtin_pand((u128)(a),(u128)(b))
#define M2C_R5900_POR(a,b) __builtin_por((u128)(a),(u128)(b))
#define M2C_R5900_PCPYLD(a,b) __builtin_pcpyld((u128)(a),(u128)(b))
#define M2C_R5900_PEXTLW(a,b) __builtin_pextlw((u128)(a),(u128)(b))
#define M2C_R5900_PEXTUW(a,b) __builtin_pextuw((u128)(a),(u128)(b))
#define M2C_R5900_PROT3W(a) __builtin_prot3w((u128)(a))

s32 color_from_floats(void *, f32, f32, f32, f32);      /* extern */
M2C_UNK particle_free(void *);                      /* extern */

/* Keeps a glow on its moby: swings the alpha between 0 and 0.6, decays the three color channels,
   turns the sprite and sizes it from the moby. Frees itself when the moby is gone or the alpha
   drops below 0. */
void particle_update_moby_glow(void *particle) {
    f32 reversed_step;
    f32 red;
    f32 green;
    f32 blue;
    f32 turn;
    f32 alpha;
    f32 alpha_step;
    void *vars;
    void *moby;

    if (particle != NULL) {
        moby = M2C_FIELD(particle, void **, 0x20);
        vars = particle + 0x20;
        if ((moby == NULL) || ((M2C_FIELD(moby, u8 *, 0x20) & 0xF0) == 0xF0) || (M2C_FIELD(particle, s128 *, 0x10) = (s128) M2C_FIELD(moby, s128 *, 0x10), alpha_step = M2C_FIELD(vars, f32 *, 8), alpha = M2C_FIELD(vars, f32 *, 4) + alpha_step, M2C_FIELD(vars, f32 *, 4) = alpha, (alpha < 0.0f))) {
            particle_free(particle);
            return;
        }
        if (alpha > 0.6f) {
            reversed_step = -alpha_step;
            M2C_FIELD(vars, f32 *, 8) = reversed_step;
            M2C_FIELD(vars, f32 *, 4) = (f32) (alpha + reversed_step);
        }
        red = M2C_FIELD(vars, f32 *, 0x10) + -0.02088f;
        M2C_FIELD(vars, f32 *, 0x10) = red;
        if (red < 0.0f) {
            M2C_FIELD(vars, f32 *, 0x10) = 0.0f;
        }
        green = M2C_FIELD(vars, f32 *, 0x14) + -0.017352002f;
        M2C_FIELD(vars, f32 *, 0x14) = green;
        if (green < 0.0f) {
            M2C_FIELD(vars, f32 *, 0x14) = 0.0f;
        }
        blue = M2C_FIELD(vars, f32 *, 0x18) + -0.0018000001f;
        M2C_FIELD(vars, f32 *, 0x18) = blue;
        if (blue < 0.0f) {
            M2C_FIELD(vars, f32 *, 0x18) = 0.0f;
        }
        M2C_FIELD(particle, s32 *, 4) = color_from_floats(moby, M2C_FIELD(vars, f32 *, 0x10), M2C_FIELD(vars, f32 *, 0x14), M2C_FIELD(vars, f32 *, 0x18), M2C_FIELD(vars, f32 *, 4));
        turn = M2C_FIELD(vars, f32 *, 0xC) + 0.00132f;
        M2C_FIELD(vars, f32 *, 0xC) = turn;
        if (turn > 1.0f) {
            M2C_FIELD(vars, f32 *, 0xC) = (f32) (turn - 1.0f);
        }
        M2C_FIELD(particle, s8 *, 8) = (s8) (s32) (M2C_FIELD(vars, f32 *, 0xC) * 255.0f);
        M2C_FIELD(particle, f32 *, 0xC) = (f32) ((M2C_FIELD(M2C_FIELD(particle, void **, 0x20), f32 *, 0x70) * 100000.0f * 30.0f) + 50000.0f);
    }
}
