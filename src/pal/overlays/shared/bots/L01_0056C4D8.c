/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x[8];
    f32 y[8];
    u8 pad40[0x91 - 0x40];
    u8 count;
} Sparks;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Player;

typedef struct {
    u8 pad000[0x168];
    u8 *sprites;
} TextureTable;

extern TextureTable D_00298A58;
extern s32 D_L00_00222390[2];
extern Player *func_00511CC0(s32);
extern vu0_q func_004784B8(f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern u8 *func_00494418(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* The address of coordinate i of one axis: 0 for x, 1 for y. */
static __inline__ const f32 *coordinate(const Sparks *self, s32 axis, s32 i) {
    const f32 *list = axis ? self->y : self->x;
    return &list[i];
}

/* Spawns one or two fading sparks at each of the object's points, 1.5 above the first player's height.
   position is read before it is set, as on the disc: only its w is left. */
void func_L01_0056C4D8(Sparks *self) {
    s32 i;
    f32 chance;

    if (self != NULL) {
        for (i = 0; i < self->count; i++) {
            for (chance = 1.1f; func_00472EB8(0.0f, 1.0f) < chance; chance -= 1.0f) {
                vu0_q position;
                const f32 *x;
                const f32 *y;
                Player *player;
                vu0_q offset;
                u8 *particle;
                s32 life;
                s32 color;
                s32 spin = func_00472E70(0, 2) - 1;
                f32 size = func_00472EB8(0.25f, 1.25f) * 210000.0f;

                x = coordinate(self, 0, i);
                y = coordinate(self, 1, i);
                player = func_00511CC0(0);
                position = vu0_set_xyz(position, vu0_join(vu0_load_pair(*x, *y), vu0_pair_mixed(vu0_lane_z(player->position) + 1.5f, 0)));
                offset = func_004784B8(0.5f);
                position = vu0_add_xyz(position, offset);
                life = func_00472E70(37, 56);
                color = func_00454480(0x80000080, 0x80800060, func_00472EB8(0.0f, 1.0f));
                particle = func_00494418(&position, D_L00_00222390, life, color, spin, 0x75, 0, size, size * 0.1f, -0.0027200002f, 0);
                if (func_00472EB8(0.0f, 1.0f) < 0.5f) {
                    particle[3] = 0x44;
                    particle[2] = D_00298A58.sprites[func_00472E40(2)];
                }
            }
        }
    }
}
