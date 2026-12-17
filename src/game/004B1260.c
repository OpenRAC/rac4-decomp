/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 @divpad */
#include "common.h"

typedef struct {
    s32 id;
    u8 active;
    u8 pad[3];
    s32 score;
} Player;
typedef struct {
    s32 slot, base, bar, overlay, text;
} Widgets;
typedef struct {
    s32 pad, count, f8, fC, mode;
    u8 pad14[12];
    char texts[4][6];
} Board;
extern Board D_00309650[];
extern Widgets D_003D92D0[];
extern s32 D_00221728;
extern char D_0021F788[];
extern s32 func_00498DB0(s32);
extern u32 func_00498918(s32, s32);
extern s32 func_004A1A60(s32 *, s32);
/* EE ABI: base, target, mode in a0-a2 and interpolation values in f12-f13. */
extern void func_00497AE0(u32, u32, f32, f32, u32);
extern void func_005056C8(s32, u32, u32, u32, u32);
extern s32 func_00498DD8(void);
extern void func_00505328(s32, u32);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_005058E0(s32, f32, f32);
extern s32 func_00498D70(void);
extern s32 func_00498D80(void);

void func_004B1260(void) {
    s32 i;
    for (i = 0; i < D_00309650[0].count; i++) {
        Player *p = (Player *)func_00498DB0(i);
        u32 c1 = func_00498918(p->id, 1);
        u32 c0 = func_00498918(p->id, 0);
        s32 bar;
        f32 ratio;
        func_00498918(p->id, 2);
        func_00497AE0(
                func_004A1A60(&D_00221728, D_003D92D0[i].base),
                func_004A1A60(&D_00221728, D_003D92D0[i].overlay), 1.0f, 0.0f, 0);
        bar = func_004A1A60(&D_00221728, D_003D92D0[i].bar);
        func_005056C8(bar, c1, c1, c0, c0);
        if (func_00498DD8()) {
            ratio = (f32)p->score / (f32)func_00498DD8();
            func_00497AE0(
                func_004A1A60(&D_00221728, D_003D92D0[i].base),
                func_004A1A60(&D_00221728, D_003D92D0[i].bar), ratio, 0.0f, D_00309650[0].mode);
            func_00505328(func_004A1A60(&D_00221728, D_003D92D0[i].overlay), func_00498918(p->id, 2));
        } else {
            func_00497AE0(
                func_004A1A60(&D_00221728, D_003D92D0[i].base),
                func_004A1A60(&D_00221728, D_003D92D0[i].bar), 1.0f, 0.0f, 0);
        }
        func_0011D920(D_00309650[0].texts[i], D_0021F788, p->score);
        if (!D_00309650[0].mode) {
            if (p->score >= 1000) {
                if (p->active)
                    func_005058E0(func_004A1A60(&D_00221728, D_003D92D0[i].text), 0.85f, 0.85f);
                else
                    func_005058E0(func_004A1A60(&D_00221728, D_003D92D0[i].text), 0.75f, 0.75f);
            }
        } else if (p->active && func_00498D70() != func_00498D80()) {
            goto highlight;
        }
        func_00505328(func_004A1A60(&D_00221728, D_003D92D0[i].text), 0x80D0D0D0);
        continue;
highlight:
        func_00505328(func_004A1A60(&D_00221728, D_003D92D0[i].text), 0x8020F0F0);
    }
}
