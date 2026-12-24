/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 width;
    s32 height;
    u8 pad08[0x18];
    f32 perX;
    f32 perY;
    u8 pad28[8];
    vu0_q half;
    vu0_q per;
} Screen;

extern Screen D_001D3F40;

/* Works out the screen's half size and the size of one pixel. */
void func_00447988(void) {
    f32 width = (f32)D_001D3F40.width;
    f32 height = (f32)D_001D3F40.height;
    f32 perX = 1.0f / width;
    f32 perY = 1.0f / height;
    vu0_q zero = vu0_pair_const_q(0, 0);

    D_001D3F40.perX = perX;
    D_001D3F40.perY = perY;
    D_001D3F40.per = vu0_join(vu0_quad_floats(perX, perY), zero);
    D_001D3F40.half = vu0_join(vu0_quad_floats(width * 0.5f, height * 0.5f), zero);
}
