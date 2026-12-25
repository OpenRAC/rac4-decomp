#include "pal/l41_tower_slots.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 D_0023F550[];
extern TowerSlots D_00354630;
extern s32 *hero_count_ptr;
extern s32 font_current;
extern s32 D_00222160;
extern s32 D_003DDA80[];
extern char (*D_L00_0021E070)[16];
extern char D_00220EA0[];
extern u8 D_00171DB8[];

extern void func_00454B68(s32);
extern const char *func_0045E850(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);
extern void func_00455288(f32, f32, f32, u64, const char *, s32, f32, s32, s32, u64, f32, f32);
extern void font_draw_scaled(u64, const char *, s32, f32, f32, f32);

/* Draw the active display slots below the current lines and restore the previous font. */
s32 func_00542488(void)
{
    char buf[0x200];
    s32 old;
    s32 y;
    s32 step;
    f32 scale;
    s32 n;
    s32 k;
    s32 i;
    s32 a;
    s32 b;
    const char *str;
    f32 fy;
    s32 len;

    if (D_0023F550[0] != 0) {
        return 0;
    }
    y = 0x186;
    scale = 1.0f;
    step = 0xF;
    switch (*hero_count_ptr) {
    case 1:
        y = 0x168;
        break;
    case 2:
        y = 0x9C;
        step = 0xC;
        scale = 0.95f;
        break;
    case 3:
    case 4:
        return 0;
    }
    old = font_current;
    if (*hero_count_ptr >= 2) {
        func_00454B68(0);
    }
    n = 2;
    if (*hero_count_ptr <= n) {
        n = 3;
    }
    k = D_00222160;
    if (k != 0) {
        y += k * step;
        n -= k;
        if (n < 0) {
            n = 0;
        }
    }
    for (i = 0; i < n; i++) {
        if (D_00354630.displaySlots[i].x10 > 0) {
            continue;
        }
        if (D_00354630.displaySlots[i].xC == 0) {
            continue;
        }
        b = D_00354630.displaySlots[i].x4;
        a = D_00354630.displaySlots[i].x0;
        if (b >= 0 && a >= 0) {
            str = func_0045E850(D_003DDA80[D_00354630.displaySlots[i].x8]);
            libc_sprintf(buf, D_00220EA0, D_L00_0021E070[a], str, D_L00_0021E070[b]);
            if (D_00171DB8[0xB3] != 0) {
                fy = (f32)y;
                len = libc_strlen(buf);
                func_00455288(13.0f, fy, scale * 0.75f, (s32)0x90FFFFFF, buf, len, scale, 0, 0, 0x80000000, 0.0f, 0.0f);
            } else {
                fy = (f32)y;
                len = libc_strlen(buf);
                font_draw_scaled((s32)0x90FFFFFF, buf, len, 13.0f, fy, scale);
            }
            y += step;
        }
    }
    func_00454B68(old);
    return 0;
}
