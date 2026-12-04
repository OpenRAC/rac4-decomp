/* PAL SCES_532.85 near miss.
 * SIZE 440/460. Two saved registers are exchanged and the constant 4.0 is loaded after the small-data address.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0040FA78 nonmatching/pal/l41_battledome_tower/func_L41_0040FA78.c --diff
 */
f32 D_00221388 = 0.0f;
f32 D_00220494 = 0.0f;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 flag;
    u8 pad15[3];
} RowA78;

extern RowA78 D_00375B50[][4];
extern f32 D_002204B4;
extern f32 D_003815B0[];
extern f32 D_00381598[];
extern s32 func_L00_006215A0(s32);
extern void func_00506B70(s32);
extern s32 func_00506BB8(void);
extern void func_00506000(s32, s32);
extern void func_L00_006A0AF8(s32, s32);
extern s32 func_L00_005C1FD8(f32, s32);
extern void func_L00_0069F6B8(s32, f32, f32);
extern void func_L00_006A0BE8(s32, s32);
extern void func_L00_0069FF88(s32, s32);

/* Arms one row and mixes its sample into the shared tint. */
void func_L41_0040FA78(s32 arg0, s32 arg1) {
    s32 saved;
    s32 which;
    s32 sample;
    f32 scale;
    f32 ratio;
    f32 mix;
    RowA78 *row;

    saved = func_00506BB8();
    func_00506B70(arg0);
    which = func_L00_006215A0(arg0);
    scale = 0.15f;
    (&D_00221388)[arg0] = 4.0f;
    row = &D_00375B50[arg0][arg1];
    row->flag = 1;
    func_00506000(0xA0001, 1);
    sample = row->f8;
    func_L00_006A0AF8(0xA0001, sample);
    if (sample != 0) {
        mix = D_003815B0[which];
        if (mix != 0.0f) {
            ratio = (f32)func_L00_005C1FD8(mix * D_00220494, -1) / D_002204B4;
        } else {
            ratio = 0.0f;
        }
        mix = ratio * 0.5f + 0.03f;
        if (scale < mix) {
            scale = mix;
        }
    }
    func_L00_0069F6B8(0xA0001, scale, D_00381598[which] + 0.055f);
    func_L00_006A0BE8(0xA0001, 0x80D0D0D0);
    func_L00_0069FF88(0xA0001, 0x40000000);
    func_00506B70(saved);
}
