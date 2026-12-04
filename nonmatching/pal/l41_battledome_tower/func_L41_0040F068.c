/* cflags: -G16 */
/* PAL SCES_532.85 near miss.
 * BYTES 174/308. The candidate saves one additional register and schedules the reset loop and following calls differently.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0040F068 nonmatching/pal/l41_battledome_tower/func_L41_0040F068.c --diff
 */
typedef struct {
    u8 flag;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad15[3];
} Slot18;

extern Slot18 D_00375B50[][4];
extern s32 D_00381550[];
extern f32 D_00381568[];
extern s32 func_L00_006215A0(s32);
extern void func_00506B70(s32);
extern s32 func_00506BB8(void);
extern void func_L00_006A0BE8(s32, s32);
extern s32 func_L00_006A0070(s32, f32, f32);
extern void func_L41_0040EC70(s32);

s32 D_00221360[4] = {0, 0, 0, 0};
s32 D_00221388[4] = {0, 0, 0, 0};

/* Clears four stride-0x18 rows and retunes the slot from the lit table. */
void func_L41_0040F068(s32 index) {
    Slot18 *row = &D_00375B50[index][0];
    s32 *addp = D_00221360;
    s32 saved;
    s32 which;
    s32 i;
    f32 scale;
    s32 base;

    saved = func_00506BB8();
    func_00506B70(index);
    which = func_L00_006215A0(index);
    scale = 1.33333f;
    i = 3;
    do {
        base = D_00381550[which];
        row->flag = 0;
        row->f4 = 0;
        row->f8 = 0;
        row->fC = 0;
        row->f10 = 0;
        row->f14 = 0;
        func_L00_006A0BE8(base + *addp, 0x80D0D0D0);
        func_L00_006A0070(base + *addp, D_00381568[which], D_00381568[which] * scale);
        row += 1;
        addp += 1;
        i -= 1;
    } while (i >= 0);
    D_00221388[index] = 0;
    func_L41_0040EC70(index);
    func_00506B70(saved);
}
