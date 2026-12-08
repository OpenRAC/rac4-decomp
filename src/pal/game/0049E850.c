/* cflags: -ffast-math */
#include "common.h"

typedef struct {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
    f32 f28;
    u8 pad2C[4];
} Type1;

typedef struct {
    Type1 e[10];
    u8 pad[0x20];
} Type2;

extern Type1 D_003071A8[];
extern Type2 D_003073A8[];

extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32 a);
extern s32 func_00506000(s32 handle, s32 enabled);
extern s32 func_005052D0(s32 handle, f32 a, f32 b);
extern s32 func_00506978(s32 handle, f32 a, f32 b);
extern f32 func_00475FF0(f32 value, f32 lower, f32 upper);
extern void func_0049B5E0(float *arg0, float *arg1, float *arg2, float *arg3, float *arg4);

/* Show or hide one HUD slot gauge (handles 0x120001 + player*64 + index*32) and lay out its pieces. */
void func_0049E850(s32 player, s32 index) {
    Type1 *e;
    Type1 *row;
    s32 saved;
    s32 id;
    s32 id2;
    f32 x, y, w, h;
    f32 sx, sy;
    f32 halfw, halfh;

    if (player == 4) {
        e = (Type1 *)((u32)index * sizeof(Type1) + (u32)D_003071A8);
    } else {
        row = D_003073A8[player].e;
        e = &row[index];
    }
    saved = func_00505B20();
    func_00505AD8(player);
    id = 0x120001 + player * 64 + index * 32;
    func_00506000(id + 1, 0.0f < e->f28);
    if (0.0f < e->f28) {
        sx = func_00475FF0(e->f28, 0.0f, 0.25f);
        sy = func_00475FF0(e->f28, 0.5f, 1.0f);
        func_0049B5E0((f32 *)e, &x, &y, &w, &h);
        h = (h + 0.014423077f) * sx;
        w = (w + 0.01171875f) * sy;
        h = h > 0.0480769239f ? h : 0.0480769239f;
        w = w > 0.0390625f ? w : 0.0390625f;
        halfh = h * 0.5f;
        halfw = w * 0.5f;
        if (h > 0.0480769239f) {
            func_00506000(id + 7, 1);
            func_00506000(id + 0x10, 1);
            func_005052D0(id + 7, x - halfw + 0.005859375f, y);
            func_00506978(id + 8, 0.005859375f, h - 0.0384615399f);
            func_005052D0(id + 0x10, x + halfw + 0.0029296875f, y);
            func_00506978(id + 0x11, 0.0078125f, h - 0.0384615399f);
        } else {
            func_00506000(id + 7, 0);
            func_00506000(id + 0x10, 0);
        }
        id2 = 0x120001 + player * 64 + index * 32;
        func_005052D0(id2 + 0x13, x + halfw, y - halfh);
        func_005052D0(id2 + 0xD, x + halfw, y + halfh);
        func_005052D0(id2 + 0xA, x - halfw, y - halfh);
        func_005052D0(id2 + 4, x - halfw, y + halfh);
        func_005052D0(id2 + 2, x, y);
        func_00506978(id2 + 2, w, h);
    }
    func_00505AD8(saved);
}
