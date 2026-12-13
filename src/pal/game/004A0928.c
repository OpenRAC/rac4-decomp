#include "ee_color.h"
typedef struct {
    u8 pad[0x14];
    f32 x, y, w, h;
    u8 visible, p25[11];
    s32 count;
    u8 p34[16], active, p45[7];
    s32 flag;
    void *handle;
    u8 p54[0x1ac];
} Panel;
extern Panel D_00307354[];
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

void func_004A0928(s32 n) {
    Panel *p = &D_00307354[n];
    f32 h, total, y;
    s32 i;
    func_00506000(n * 64 + 20 * 65536 + 2, p->visible);
    if (p->active) {
        h = p->w * 0.48582998f;
        func_005063C0(n * 64 + 20 * 65536 + 4, (ee_rgb(128, 128, 128) | ee_alpha(128)));
        if (!p->handle) {
            p->handle = func_00499CA0(D_001CDB18, -1);
            func_00506590(n * 64 + 20 * 65536 + 4, 1);
            func_00506120(n * 64 + 20 * 65536 + 4, p->handle);
        }
    } else {
        h = 0.024038462f;
        if (p->handle) {
            func_00499CE0(p->handle);
            p->handle = NULL;
            func_00506590(n * 64 + 20 * 65536 + 4, 0);
        }
        func_005063C0(n * 64 + 20 * 65536 + 4, func_00499650(1, 0));
    }
    func_00506978(n * 64 + 20 * 65536 + 4, p->w, h);
    total = p->h * p->count;
    total += (p->count + 1) * 0.0072115385f;
    total += h + 0.024038462f;
    y = p->y - total * 0.5f;
    y += h * 0.5f;
    func_005052D0(n * 64 + 20 * 65536 + 4, p->x, y);
    func_005063C0(n * 64 + 20 * 65536 + 4,
                  p->active ? (ee_rgb(128, 128, 128) | ee_alpha(128)) : func_00499650(1, 0));
    y += h * 0.5f;
    if (p->flag && p->active) {
        func_00506000(n * 64 + 20 * 65536 + 12, 1);
        func_005052D0(n * 64 + 20 * 65536 + 12, p->x, y + -0.03f);
    } else {
        func_00506000(n * 64 + 20 * 65536 + 12, 0);
    }
    y += 0.0072115385f;
    y += p->h * 0.5f;
    for (i = 0; i < p->count; i++) {
        func_005052D0(n * 64 + 20 * 65536 + 14 + i * 2, p->x, y);
        func_00506978(n * 64 + 20 * 65536 + 14 + i * 2, p->h * 20.800001f, p->h * 20.800001f);
        func_005052D0(n * 64 + 20 * 65536 + 13 + i * 2, p->x, y);
        func_00506978(n * 64 + 20 * 65536 + 13 + i * 2, p->w, p->h);
        y += p->h + 0.0072115385f;
    }
    y -= p->h * 0.5f;
    func_005052D0(n * 64 + 20 * 65536 + 5, p->x, y + 0.012019231f);
    func_00506978(n * 64 + 20 * 65536 + 5, p->w, 0.024038462f);
    func_005052D0(n * 64 + 20 * 65536 + 8, p->x - p->w * 0.5f, p->y - total * 0.5f);
    func_005052D0(n * 64 + 20 * 65536 + 9, p->x + p->w * 0.5f, p->y - total * 0.5f);
    func_005052D0(n * 64 + 20 * 65536 + 10, p->x - p->w * 0.5f, p->y + total * 0.5f);
    func_005052D0(n * 64 + 20 * 65536 + 11, p->x + p->w * 0.5f, p->y + total * 0.5f);
}
