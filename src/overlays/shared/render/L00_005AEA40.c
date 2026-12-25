/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    f32 scaleX;
    f32 scaleY;
    f32 centerX;
    f32 centerY;
    s32 mode;
    f32 zoom;
} ViewLayout;

typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
    u8 padB4[0x1A0 - 0xB4];
    vu0_q center;
    u8 pad1B0[0x210 - 0x1B0];
    f32 halfW;
    f32 halfH;
    f32 farW;
    f32 farH;
    u8 pad220[0x240 - 0x220];
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    u8 pad250[0x268 - 0x250];
    s32 mode;
} ViewSettings;

typedef struct {
    s32 w;
    s32 h;
    s32 cx;
    s32 cy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} ViewRect;

typedef struct {
    u8 pad[0x150];
    s16 width, height;
} Display;

extern Display display_settings;
extern ViewRect screen_info;
extern ViewSettings D_0023C640;
extern s32 current_view;
extern s32 D_0021EA98[2];
extern s32 D_0021EA94;
extern void *func_00448A20(s32);
extern void func_00447988(void);
extern void gs_add_scissor(s32, s32, s32, s32);
extern void func_00447BA8(void);
extern void func_004E2C88(s32);

/* Sets up the screen for a view layout: the viewport size and rectangle, the scissor, and the
   view's center, half sizes and zoom. */
void func_L00_005AEA40(s32 layout_index) {
    ViewLayout *layout = func_00448A20(layout_index);
    s16 screen_w, screen_h;
    f32 fw, fh;

    screen_info.w = (s32)((f32)display_settings.width * layout->scaleX);
    screen_info.h = (s32)((f32)display_settings.height * layout->scaleY);
    screen_w = display_settings.width;
    screen_h = display_settings.height;
    screen_info.cx = (s32)(screen_w * (layout->centerX + 0.5f));
    screen_info.cy = (s32)(screen_h * (layout->centerY + 0.5f));
    screen_info.x0 = (screen_info.cx + (0x800 - (screen_w >> 1)) - (screen_info.w >> 1)) * 16;
    screen_info.y0 = (screen_info.cy + (0x800 - (screen_h >> 1)) - (screen_info.h >> 1)) * 16;
    screen_info.x1 = screen_info.x0 + screen_info.w * 16;
    screen_info.y1 = screen_info.y0 + screen_info.h * 16;
    func_00447988();

    screen_w = display_settings.width;
    screen_h = display_settings.height;
    D_0023C640.left = (s32)(screen_w * layout->left);
    D_0023C640.right = (s32)(screen_w * layout->right) - 1;
    D_0023C640.top = (s32)(screen_h * layout->top);
    D_0023C640.bottom = (s32)(screen_h * layout->bottom) - 1;
    gs_add_scissor(D_0023C640.left, D_0023C640.right, D_0023C640.top, D_0023C640.bottom);

    D_0023C640.mode = layout->mode;
    D_0023C640.fB0 = D_0023C640.fB0 * layout->zoom;
    fw = display_settings.width;
    fh = display_settings.height;
    D_0023C640.halfW = fw * (layout->scaleX * 0.5f);
    D_0023C640.halfH = fh * (layout->scaleY * 0.5f);
    D_0023C640.farW = D_0023C640.halfW * 4.0f;
    D_0023C640.farH = D_0023C640.halfH * 4.0f;
    D_0023C640.center = vu0_set_xy(D_0023C640.center,
        vu0_join(vu0_pair_floats(fw * layout->centerX + 2048.0f, fh * layout->centerY + 2048.0f), vu0_pair_const_q(0, 0)));
    func_00447BA8();
    D_0021EA94 = D_0021EA98[current_view];
    func_004E2C88(0);
}
