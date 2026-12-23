/* Not matching yet: BYTES 12/408 (tools/try_func.py func_004F60B8 --diff). Not part of the build. */
extern void func_00448C68(s32 mode);
extern void func_00448D98(void);
extern void func_0044ABC0(s32 x, s32 y, s32 width, s32 extent, s32 alpha, s32 rgb);
extern void func_00454350(s32 font);
extern s32 func_00454780(const u8 *text, s32 length, f32 scale);
extern void func_00454A70(f32, f32, f32, f32, s32, const void *, s32, s32, s32, u64, f32, f32);
extern void func_004E7990(s32 command, u64 value, s32 unused);
extern void func_004F3898(void);

extern s32 D_0021DEC4;
extern s32 D_1D3F44[];
typedef struct {
    u8 pad0[0x74];
    s32 f74;
} Timer;
typedef struct {
    u8 pad0[0x10];
    u8 text[0x41];
    u8 f51;
} Notice;
extern Timer D_237000[];
extern Notice D_3289E8[];

// Draws the timed notice panel and its text once its timer passes 30 frames.
void func_004F60B8(void) {
    s32 font;
    f32 scale;
    const u8 *text;
    s32 width;
    s32 y;
    s32 ty;
    s32 fade;
    s32 alpha;
    s32 color;

    func_004F3898();
    if (D_3289E8->f51 == 0 || D_237000->f74 < 0x1F) {
        return;
    }
    font = D_0021DEC4;
    scale = 1.2f;
    func_00454350(0);
    text = D_3289E8->text;
    width = func_00454780(text, -1, scale);
    y = D_1D3F44[0];
    func_00448C68(1);
    fade = (D_237000->f74 - 0x1E) * 2;
    if (fade > 0xA0) {
        fade = 0xA0;
    }
    ty = y - 0x5A;
    color = (fade << 24) | 0xC37A33;
    alpha = fade < 0x41 ? fade : 0x40;
    func_004E7990(0x42, 0x8000000044ULL, 0);
    func_004E7990(0x47, 0x33001, 0);
    func_0044ABC0(y - 0x5C, y - 0x45, 0x56, width + 0x5E, alpha, 0);
    func_00454A70(90.0f, ty, scale, scale, color, text, -1, 0, 0, 0x80000000ULL, 0.0f, 0.0f);
    func_00454350(font);
    func_00448D98();
}
