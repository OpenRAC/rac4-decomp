/* PAL SCES_532.85 near miss.
 * SIZE 384/420. The frame lacks three saved registers, and the effect update schedules differently.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0040F6E8 nonmatching/pal/l41_battledome_tower/func_L41_0040F6E8.c --diff
 */
s32 D_00221360 = 0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 at10;
    u8 flag;
    u8 pad15[3];
} Row6E8;

extern Row6E8 D_00375B50[][4];
extern f32 D_00381568[];
extern s32 D_00381550[];
extern s32 func_L00_006215A0(s32);
extern void func_00506B70(s32);
extern s32 func_00506BB8(void);
extern s32 func_L41_0040F008(s32, s32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L00_006A0070(s32, f32, f32);

/* Advances four slot rows, clearing any that reach 2 and pushing the tint. */
void func_L41_0040F6E8(s32 arg0) {
    s32 saved;
    s32 which;
    s32 i;
    f32 cur;
    f32 shaped;
    s32 *step;
    Row6E8 *row;

    saved = func_00506BB8();
    func_00506B70(arg0);
    which = func_L00_006215A0(arg0);
    step = &D_00221360;
    i = 0;
    do {
        row = &D_00375B50[arg0][i];
        if (func_L41_0040F008(arg0, i) == 0 && row->flag != 0) {
            cur = row->at10 + 0.18f;
            row->at10 = cur;
            if (cur >= 2.0f) {
                row->at10 = 0.0f;
                row->flag = 0;
            }
            cur = row->at10;
            if (cur < 1.0f) {
                cur = 2.0f - cur;
            }
            shaped = func_00475FB0(D_00381568[which], 0.15f, cur);
            func_L00_006A0070(D_00381550[which] + *step, shaped, shaped * 1.33333f);
        }
        step += 1;
        i += 1;
    } while (i < 4);
    func_00506B70(saved);
}
