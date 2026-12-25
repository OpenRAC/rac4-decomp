/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 start;
    u8 pad8[0xC];
    s32 lineY;
    u8 pad18[8];
    s32 widths[11];
} Entry;

typedef struct {
    u8 pad0[0x22];
    s16 current;
    u8 pad24[0x384 - 0x24];
    f32 duration;
    s32 copies;
    f32 spacing;
} Header;

extern Header D_0023A740;
extern Entry D_0023AAD8[];
s32 D_0021E3D0 = 0x70FFFFFF;
f32 D_0021E3D4 = 255.0f;

extern s32 func_004469E8(s32, s32 *, s32 *);
extern char *func_L00_005AB248(s32);
extern s32 func_L00_005A8E28(s32 *, s32);
extern void func_L00_005AAA88(char *, f32, s32, s32, s32, s32, s32, s32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static __inline__ s32 shade(s32 r, s32 g, s32 b) {
    return 0x80000000 | (b << 16) | (g << 8) | r;
}

/* Draws one line of the current page at a point in its life: it slides in with fading trail copies, stays with a dark
 * outline, then slides out the same way. */
void func_L00_005AA528(s32 line, f32 progress) {
    s32 index;
    s32 offset;
    char *string;
    s32 y;
    s32 i;
    f32 alpha;
    f32 trail;
    f32 fade;

    if (!func_004469E8(line, &index, &offset)) {
        return;
    }
    string = func_L00_005AB248(D_0023AAD8[index].start + offset);
    if (string == 0) {
        return;
    }
    if (line == 0) {
        y = D_0023AAD8[D_0023A740.current].lineY;
    } else {
        y = D_0023AAD8[D_0023A740.current].lineY + func_L00_005A8E28(D_0023AAD8[D_0023A740.current].widths, line);
    }
    if (progress > 1.0f - D_0023A740.duration) {
        alpha = (progress - 1.0f + D_0023A740.duration) / D_0023A740.duration;
        alpha = MIN(alpha, 1.0f);
        alpha = MAX(alpha, 0.0f);
        func_L00_005AAA88(string, alpha, 3, D_0021E3D0, y, 1, line % 2, line);
        for (i = D_0023A740.copies; i >= 0; i--) {
            s32 grey;

            fade = (f32)(D_0023A740.copies - i) / (f32)D_0023A740.copies;
            trail = (progress - 1.0f + D_0023A740.duration) / D_0023A740.duration + (f32)i * D_0023A740.spacing;
            trail = MIN(trail, 1.0f);
            trail = MAX(trail, 0.0f);
            fade *= sqrt_asm(sqrt_asm(1.0f - progress));
            grey = (s32)(D_0021E3D4 * fade);
            func_L00_005AAA88(string, trail, 3, shade(grey, grey, grey), y, 0, line % 2, line);
        }
    } else if (progress < D_0023A740.duration) {
        alpha = progress / D_0023A740.duration;
        alpha = MIN(alpha, 1.0f);
        alpha = MAX(alpha, 0.0f);
        func_L00_005AAA88(string, alpha, 2, D_0021E3D0, y, 1, line % 2, line);
        for (i = D_0023A740.copies; i >= 0; i--) {
            s32 grey;

            fade = (f32)(D_0023A740.copies - i) / (f32)D_0023A740.copies;
            trail = progress / D_0023A740.duration - (f32)i * D_0023A740.spacing;
            trail = MIN(trail, 1.0f);
            trail = MAX(trail, 0.0f);
            fade *= sqrt_asm(sqrt_asm(progress));
            grey = (s32)(D_0021E3D4 * fade);
            func_L00_005AAA88(string, trail, 2, shade(grey, grey, grey), y, 0, line % 2, line);
        }
    } else {
        func_L00_005AAA88(string, 1.0f, 0, D_0021E3D0, y, 1, line % 2, line);
        func_L00_005AAA88(string, -2.2f, 1, 0x80000000, y - 2, 0, line % 2, line);
        func_L00_005AAA88(string, 0.0f, 1, 0x80000000, y - 2, 0, line % 2, line);
        func_L00_005AAA88(string, 2.2f, 1, 0x80000000, y - 2, 0, line % 2, line);
        func_L00_005AAA88(string, -2.2f, 1, 0x80000000, y + 2, 0, line % 2, line);
        func_L00_005AAA88(string, 0.0f, 1, 0x80000000, y + 2, 0, line % 2, line);
        func_L00_005AAA88(string, 2.2f, 1, 0x80000000, y + 2, 0, line % 2, line);
        func_L00_005AAA88(string, 1.0f, 0, D_0021E3D0, y, 0, line % 2, line);
    }
}
