#include "ee_color.h"
typedef struct {
    u8 pad[0x14];
    f32 x, y, w, h;
    u8 visible, p25[11];
    s32 row_count;
    u8 p34[16], has_image, p45[7];
    s32 flag;
    void *handle;
    u8 p54[0x1ac];
} UiList;
extern UiList D_00307354[];
extern u8 D_001CDB18[];
extern s32 func_00506000(s32, s32);
extern s32 func_005063C0(s32, u32);
extern void *func_00499CA0(void *, s32);
extern void func_00499CE0(void *);
extern s32 func_00506590(s32, s32);
extern s32 func_00506120(s32, void *);
extern u32 func_00499650(s32, s32);
extern s32 func_00506978(s32, f32, f32);
extern s32 func_005052D0(s32, f32, f32);

/* Lays out all GUI elements of a list: header (an image or a colored bar), rows, footer and
   corners. */
void func_004A0928(s32 context) {
    UiList *list = &D_00307354[context];
    f32 h, total, y;
    s32 row;
    func_00506000(context * 64 + 20 * 65536 + 2, list->visible);
    if (list->has_image) {
        h = list->w * 0.48582998f;
        func_005063C0(context * 64 + 20 * 65536 + 4, (ee_rgb(128, 128, 128) | ee_alpha(128)));
        if (!list->handle) {
            list->handle = func_00499CA0(D_001CDB18, -1);
            func_00506590(context * 64 + 20 * 65536 + 4, 1);
            func_00506120(context * 64 + 20 * 65536 + 4, list->handle);
        }
    } else {
        h = 0.024038462f;
        if (list->handle) {
            func_00499CE0(list->handle);
            list->handle = NULL;
            func_00506590(context * 64 + 20 * 65536 + 4, 0);
        }
        func_005063C0(context * 64 + 20 * 65536 + 4, func_00499650(1, 0));
    }
    func_00506978(context * 64 + 20 * 65536 + 4, list->w, h);
    total = list->h * list->row_count;
    total += (list->row_count + 1) * 0.0072115385f;
    total += h + 0.024038462f;
    y = list->y - total * 0.5f;
    y += h * 0.5f;
    func_005052D0(context * 64 + 20 * 65536 + 4, list->x, y);
    func_005063C0(context * 64 + 20 * 65536 + 4,
                  list->has_image ? (ee_rgb(128, 128, 128) | ee_alpha(128)) : func_00499650(1, 0));
    y += h * 0.5f;
    if (list->flag && list->has_image) {
        func_00506000(context * 64 + 20 * 65536 + 12, 1);
        func_005052D0(context * 64 + 20 * 65536 + 12, list->x, y + -0.03f);
    } else {
        func_00506000(context * 64 + 20 * 65536 + 12, 0);
    }
    y += 0.0072115385f;
    y += list->h * 0.5f;
    for (row = 0; row < list->row_count; row++) {
        func_005052D0(context * 64 + 20 * 65536 + 14 + row * 2, list->x, y);
        func_00506978(context * 64 + 20 * 65536 + 14 + row * 2, list->h * 20.800001f, list->h * 20.800001f);
        func_005052D0(context * 64 + 20 * 65536 + 13 + row * 2, list->x, y);
        func_00506978(context * 64 + 20 * 65536 + 13 + row * 2, list->w, list->h);
        y += list->h + 0.0072115385f;
    }
    y -= list->h * 0.5f;
    func_005052D0(context * 64 + 20 * 65536 + 5, list->x, y + 0.012019231f);
    func_00506978(context * 64 + 20 * 65536 + 5, list->w, 0.024038462f);
    func_005052D0(context * 64 + 20 * 65536 + 8, list->x - list->w * 0.5f, list->y - total * 0.5f);
    func_005052D0(context * 64 + 20 * 65536 + 9, list->x + list->w * 0.5f, list->y - total * 0.5f);
    func_005052D0(context * 64 + 20 * 65536 + 10, list->x - list->w * 0.5f, list->y + total * 0.5f);
    func_005052D0(context * 64 + 20 * 65536 + 11, list->x + list->w * 0.5f, list->y + total * 0.5f);
}
