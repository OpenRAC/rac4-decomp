/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"

typedef struct {
    f32 bounds[9];
    u8 f24;
    u8 pad25[3];
    f32 f28;
    u8 pad2C[4];
} Type1;

typedef struct {
    Type1 e[10];
    u8 pad[0x20];
} Type2;

extern Type1 D_3070A8[];
extern Type2 D_3072A8[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern s32 gui_element_set_visible(u32 handle, s32 enabled);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_size(u32 handle, f32 a, f32 b);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern void func_0049B5E0(float *arg0, float *arg1, float *arg2, float *arg3, float *arg4);

/* Show or hide one HUD slot gauge (handles 0x120001 + player*64 + index*32) and lay out its pieces. */
void func_0049DB18(s32 player, s32 index) {
    Type1 *e;
    Type1 *row;
    s32 saved;
    s32 id;
    s32 id2;
    f32 x, y, w, h;
    f32 sx, sy;
    f32 halfw, halfh;

    if (player == 4) {
        e = &D_3070A8[index];
    } else {
        row = D_3072A8[player].e;
        e = &row[index];
    }
    saved = gui_context_current();
    gui_context_select(player);
    id = 0x120001 + player * 64 + index * 32;
    gui_element_set_visible(id + 1, 0.0f < e->f28);
    if (0.0f < e->f28) {
        sx = math_unlerp_clamped(e->f28, 0.0f, 0.25f);
        sy = math_unlerp_clamped(e->f28, 0.5f, 1.0f);
        func_0049B5E0(e->bounds, &x, &y, &w, &h);
        h = (h + 0.014423077f) * sx;
        w = (w + 0.01171875f) * sy;
        h = h > 0.0480769239f ? h : 0.0480769239f;
        w = w > 0.0390625f ? w : 0.0390625f;
        halfh = h * 0.5f;
        halfw = w * 0.5f;
        if (h > 0.0480769239f) {
            gui_element_set_visible(id + 7, 1);
            gui_element_set_visible(id + 0x10, 1);
            gui_element_set_position(id + 7, x - halfw + 0.005859375f, y);
            gui_element_set_size(id + 8, 0.005859375f, h - 0.0384615399f);
            gui_element_set_position(id + 0x10, x + halfw + 0.0029296875f, y);
            gui_element_set_size(id + 0x11, 0.0078125f, h - 0.0384615399f);
        } else {
            gui_element_set_visible(id + 7, 0);
            gui_element_set_visible(id + 0x10, 0);
        }
        id2 = 0x120001 + player * 64 + index * 32;
        gui_element_set_position(id2 + 0x13, x + halfw, y - halfh);
        gui_element_set_position(id2 + 0xD, x + halfw, y + halfh);
        gui_element_set_position(id2 + 0xA, x - halfw, y - halfh);
        gui_element_set_position(id2 + 4, x - halfw, y + halfh);
        gui_element_set_position(id2 + 2, x, y);
        gui_element_set_size(id2 + 2, w, h);
    }
    gui_context_select(saved);
}
