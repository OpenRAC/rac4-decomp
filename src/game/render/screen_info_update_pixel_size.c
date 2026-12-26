/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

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

extern Screen screen_info;

/* Works out the screen's half size and the size of one pixel. */
void screen_info_update_pixel_size(void) {
    f32 width = (f32)screen_info.width;
    f32 height = (f32)screen_info.height;
    f32 perX = 1.0f / width;
    f32 perY = 1.0f / height;
    vu0_q zero = vu0_pair_const_q(0, 0);

    screen_info.perX = perX;
    screen_info.perY = perY;
    screen_info.per = vu0_join(vu0_quad_floats(perX, perY), zero);
    screen_info.half = vu0_join(vu0_quad_floats(width * 0.5f, height * 0.5f), zero);
}
