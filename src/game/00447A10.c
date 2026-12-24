/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x150];
    s16 width;
    s16 height;
} Display;

typedef struct {
    s32 width;
    s32 height;
    s32 halfWidth;
    s32 halfHeight;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
} Screen;

typedef struct {
    u8 pad0[0xA0];
    f32 fA0;
    f32 fA4;
    u8 padA8[8];
    f32 fB0;
    u8 padB4[0xEC];
    vu0_q f1A0;
    u8 pad1B0[0x60];
    f32 f210;
    f32 f214;
    f32 f218;
    f32 f21C;
    u8 pad220[8];
    f32 f228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    s32 f240;
    s32 f244;
    s32 f248;
    s32 f24C;
    u8 pad250[0x18];
    s32 f268;
} View;

extern Display D_00206A40;
extern Screen D_001D3F40;
extern View D_00237240;
extern void func_00447988(void);

/* Joins the halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Sets the screen's size and edges and the view's limits from the display's size. */
void func_00447A10(void) {
    s16 width = D_00206A40.width;
    s16 height = D_00206A40.height;
    s32 halfWidth = width >> 1;
    s32 halfHeight = height >> 1;

    D_001D3F40.width = width;
    D_001D3F40.height = height;
    D_001D3F40.halfWidth = halfWidth;
    D_001D3F40.halfHeight = halfHeight;
    D_001D3F40.left = (2048 - halfWidth) << 4;
    D_001D3F40.top = (2048 - halfHeight) << 4;
    D_001D3F40.right = (halfWidth + 2048) << 4;
    D_001D3F40.bottom = (halfHeight + 2048) << 4;
    func_00447988();
    D_00237240.fA0 = 32.0f;
    D_00237240.fA4 = 1048576.0f;
    D_00237240.fB0 = 0.62f;
    D_00237240.f1A0 = vu0_set_xy(D_00237240.f1A0, join(vu0_pair_const_q(0x45000000, 0x45000000), vu0_pair_const_q(0, 0)));
    D_00237240.f210 = (f32)D_00206A40.width * 0.5f;
    D_00237240.f214 = (f32)D_00206A40.height * 0.5f;
    D_00237240.f218 = D_00237240.f210 * 4.0f;
    D_00237240.f21C = D_00237240.f214 * 4.0f;
    D_00237240.f228 = 0.0f;
    D_00237240.f22C = 524288.0f;
    D_00237240.f238 = 255.0f;
    D_00237240.f23C = 0.0f;
    D_00237240.f240 = 0;
    D_00237240.f244 = D_001D3F40.width - 1;
    D_00237240.f248 = 0;
    D_00237240.f24C = D_001D3F40.height - 1;
    D_00237240.f268 = 0;
}
