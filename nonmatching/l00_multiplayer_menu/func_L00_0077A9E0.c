/* Not matching yet: BYTES 43/316 (tools/try_func.py func_L00_0077A9E0 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -fno-rerun-cse-after-loop -fno-cse-skip-blocks -fno-cse-follow-jumps */
typedef struct {
    u8 pad00[0x165C];
    f32 f165C;
    f32 f1660;
    f32 f1664;
    f32 f1668;
    f32 f166C;
    f32 f1670;
    f32 f1674;
    f32 f1678;
} Type1;

extern Type1 D_172160[];
extern f32 func_L00_0077A8C0(f32 value, f32 lower, f32 upper);
extern f32 func_L00_0077A950(s32 a, s32 b, f32 x, f32 y);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Scales the clamped difference by the edge falloffs of the menu profile and adds a low-end term. */
f32 func_L00_0077A9E0(s32 a, s32 b, f32 x, f32 y)
{
    s32 difference = a - b;
    f32 sign = 1.0f;
    f32 value;
    f32 scale;
    f32 bias;

    if (difference < 0) {
        sign = -1.0f;
    }
    value = func_L00_0077A950(a, b, x, y);
    scale = 1.0f;
    if (x < D_172160[0].f1664 + D_172160[0].f1660 && difference < 0) {
        scale = MAX((x - D_172160[0].f1660) / D_172160[0].f1664, 0.0f);
    } else if (D_172160[0].f166C - D_172160[0].f1668 < x && difference > 0) {
        scale = func_L00_0077A8C0((D_172160[0].f166C - x) / D_172160[0].f1668, D_172160[0].f1670, 1.0f);
    }
    bias = 0.0f;
    if (x < D_172160[0].f1674) {
        f32 amount = D_172160[0].f1678;
        bias += (D_172160[0].f1674 - x) / D_172160[0].f1674 * amount;
    }
    return value * scale * D_172160[0].f165C * sign + bias;
}
