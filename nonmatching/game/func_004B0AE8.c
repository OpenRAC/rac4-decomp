/* Not matching yet: BYTES 36/560 (tools/try_func.py func_004B0AE8 --diff). Not part of the build. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type1;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
} Type2;

extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00504840(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 func_00505118(u32 id, s32 a, s32 b, s32 c, s32 d);
extern Type1 D_003D1B00[];
extern s32 D_221718;
extern Type2 D_3095B0[];

static inline s32 handleOf(s32 element)
{
    return func_004A1A60(&D_221718, element);
}

/* Lay out the gauge segments, a highlight and an inner bar per segment. */
void func_004B0AE8(void)
{
    f32 x, unused, right, y, height;
    f32 width, x1, x2;
    s32 i;

    func_00505118(func_004A1A60(&D_221718, 3), (s32)&x, (s32)&unused, (s32)&right, (s32)&unused);
    width = ((right - x) - (f32)(D_3095B0[0].fC - 1) * 0.0078125f) / (f32)D_3095B0[0].fC;
    i = 0;
    if (i < D_3095B0[0].fC) {
        Type1 *table = D_003D1B00;
        s32 *bar = &table->f8;
        s32 *body = &table->f4;

        do {
            f32 gap = 0.0078125f;

            func_00505118(handleOf(*body), (s32)&unused, (s32)&y, (s32)&unused, (s32)&height);
            x1 = x + width * (f32)i + (f32)i * gap + -0.001f;
            x2 = x1 + width + -0.001f;
            func_00504840(handleOf(*body), x1, y, x2, height);
            func_00505118(handleOf(*bar), (s32)&unused, (s32)&y, (s32)&unused, (s32)&height);
            x1 += 0.0029062498f;
            x2 -= 0.00490625f;
            func_00504840(handleOf(*bar), x1, y, x2, height);
            i++;
            body += 3;
            bar += 3;
        } while (i < D_3095B0[0].fC);
    }
}
