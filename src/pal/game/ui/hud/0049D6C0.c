#include "common.h"
#include "names/pal/game.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 pad24[4];
    f32 f28;
    u8 pad2C[4];
    f32 f30;
    u8 f34;
    u8 pad35[3];
    f32 f38;
} UiWindow;

typedef struct {
    UiWindow e[8];
    u8 pad[0x20];
} Type2;

extern UiWindow D_003070FC[];
extern Type2 D_003072A8__pal[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern s32 func_00506000(s32 handle, s32 enabled);
extern s32 func_005052D0(s32 handle, f32 a, f32 b);
extern s32 func_00506978(s32 handle, f32 a, f32 b);
extern s32 func_00504840(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 func_00506760(u32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Handle of the first element of a slot. */
static inline s32 slot_handle(s32 slot)
{
    return slot * 256 + 0x110001;
}

/* Handle of element part of slot in group index. */
static inline s32 element_handle(s32 index, s32 slot, s32 part)
{
    return index * 4096 + slot_handle(slot) + part;
}

/* Shows and lays out the GUI elements of a window while its fade is positive: background, border
   lines, and the optional top-left and bottom-right corner decorations. */
void func_0049D6C0(s32 context, s32 window_index)
{
    UiWindow *window;
    s32 saved;
    s32 alpha;
    f32 t;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 top;
    f32 left;
    f32 right;
    f32 bottom;

    if (context == 4) {
        window = &D_003070FC[window_index];
    } else {
        Type2 *row = &D_003072A8__pal[context];

        window = &row->e[window_index];
    }
    saved = gui_context_current();
    gui_context_select(context);
    func_00506000(element_handle(context, window_index, 1), window->f38 > 0.0f);
    if (window->f38 > 0.0f) {
        t = window->f0;
        x = window->f14 + window->f4 * t;
        y = window->f18 + window->f8 * t;
        w = window->f1C + window->fC * t + 0.015f;
        h = window->f20 + window->f10 * t + 0.015f * 1.33333f;
        alpha = (s32)(window->f38 * 112.0f) << 24;
        left = x - w * 0.5f;
        top = y - h * 0.5f;
        right = x + w * 0.5f;
        bottom = y + h * 0.5f;
        func_00506760(element_handle(context, window_index, 8), alpha | 0x606060, alpha | 0x505050, alpha | 0x404040,
                      alpha | 0x303030);
        func_005052D0(element_handle(context, window_index, 2), x, y);
        func_00506978(element_handle(context, window_index, 2), w, h);
        func_00504840(element_handle(context, window_index, 8), 0.0f, 0.0f, w, h);
        func_00506978(element_handle(context, window_index, 11), 0.005f, h - 0.03f * 1.33333f);
        func_005052D0(element_handle(context, window_index, 11), left, y + (1.0f - window->f38));
        func_00506978(element_handle(context, window_index, 12), 0.005f, h - 0.03f * 1.33333f);
        func_005052D0(element_handle(context, window_index, 12), right, y - (1.0f - window->f38));
        func_00506978(element_handle(context, window_index, 9), w - 0.03f, 0.005f * 1.33333f);
        func_005052D0(element_handle(context, window_index, 9), x + (1.0f - window->f38), top);
        func_00506978(element_handle(context, window_index, 10), w - 0.03f, 0.005f * 1.33333f);
        func_005052D0(element_handle(context, window_index, 10), x - (1.0f - window->f38), bottom);
        func_005052D0(element_handle(context, window_index, 4), 0.0f, 0.0f);
        func_005052D0(element_handle(context, window_index, 5), w, 0.0f);
        func_005052D0(element_handle(context, window_index, 6), 0.0f, h);
        func_005052D0(element_handle(context, window_index, 7), w, h);
        if (window->f28 != 0.0f) {
            f32 ax;
            f32 ay;
            f32 d;

            d = (1.0f - window->f38 * window->f28) * 0.5f;
            ax = left - d;
            ay = top - d * 1.33333f;
            func_00506000(element_handle(context, window_index, 17), 1);
            func_005052D0(element_handle(context, window_index, 17), ax, ay);
            func_00506000(element_handle(context, window_index, 13), 1);
            func_00504840(element_handle(context, window_index, 13), ax + 0.16f, ay - 0.015f, (ax + w) - 0.075f,
                          (ay - 0.015f) + 0.002f * 1.33333f);
            func_00506000(element_handle(context, window_index, 15), 1);
            func_00504840(element_handle(context, window_index, 15), ax - 0.012f, ay + 0.195f, (ax - 0.012f) + 0.002f, (ay + h) - 0.075f);
        } else {
            func_00506000(element_handle(context, window_index, 17), 0);
            func_00506000(element_handle(context, window_index, 13), 0);
            func_00506000(element_handle(context, window_index, 15), 0);
        }
        if (window->f30 != 0.0f) {
            f32 ax;
            f32 ay;
            f32 d;

            d = (1.0f - window->f38 * window->f30) * 0.5f;
            ax = right + d;
            ay = bottom + d * 1.33333f;
            func_00506000(element_handle(context, window_index, 50), 1);
            func_005052D0(element_handle(context, window_index, 50), ax, ay);
            func_00506000(element_handle(context, window_index, 14), 1);
            func_00504840(element_handle(context, window_index, 14), (ax - w) + 0.075f, (ay + 0.015f) - 0.002f * 1.33333f,
                          ax - 0.16f, ay + 0.015f);
            func_00506000(element_handle(context, window_index, 16), 1);
            func_00504840(element_handle(context, window_index, 16), (ax + 0.012f) - 0.002f, (ay - h) + 0.075f, ax + 0.012f, ay - 0.195f);
        } else {
            func_00506000(element_handle(context, window_index, 50), 0);
            func_00506000(element_handle(context, window_index, 14), 0);
            func_00506000(element_handle(context, window_index, 16), 0);
        }
    }
    gui_context_select(saved);
}
