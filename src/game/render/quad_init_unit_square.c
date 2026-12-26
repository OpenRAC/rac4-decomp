#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q corners[4];
    u8 pad40[0x10];
    f32 uv[8];
    s64 f70;
    u8 pad78[8];
    s64 f80;
} UnitQuad;

/* Sets a record up as one square: its four corners, their texture coordinates and the texture settings. */
void quad_init_unit_square(UnitQuad *quad) {
    vu0_q low, high, left, right;

    low = vu0_pair_const_q(0, 0xBF800000);
    left = vu0_pair_const_q(0xBF800000, 0x3F800000);
    right = vu0_pair_const_q(0x3F800000, 0x3F800000);
    high = vu0_pair_const_q(0, 0x3F800000);
    quad->f70 = 0;
    quad->uv[0] = 0.0f;
    quad->uv[1] = 0.0f;
    quad->uv[2] = 1.0f;
    quad->uv[3] = 0.0f;
    quad->uv[4] = 0.0f;
    quad->uv[5] = 1.0f;
    quad->uv[6] = 1.0f;
    quad->f80 = 0x0000FF9000000260L;
    quad->uv[7] = 1.0f;
    quad->corners[0] = vu0_join(low, left);
    quad->corners[1] = vu0_join(low, right);
    quad->corners[2] = vu0_join(high, left);
    quad->corners[3] = vu0_join(high, right);
}
