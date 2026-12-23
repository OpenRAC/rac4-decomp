/* Not matching yet: BYTES 34/796 (15 words differ) (tools/try_func.py func_L00_00595F48 --diff). Not part of the build. */
/* cflags: @divpad */
extern s32 D_0021DD9C;
extern void (*D_002221E8[])(void);
extern void (*D_002221F8[])(void);
extern s32 D_0022249C;
extern s32 D_00222E30[];
extern s32 D_00222E40[];
extern s32 D_00222E50[];
extern s32 D_00222E90[];
extern s32 D_00222E60[];
extern s32 D_00222E70[];
extern s32 D_00222E80[];
extern s32 D_00222DD8;
extern s32 D_00222DDC;
extern s32 D_00222DE8;
extern s32 D_00222E10;
extern s32 D_00222E04;
extern s32 D_00222E08;
extern s32 D_00222E0C;
extern s32 D_00171D38[];
extern f32 D_002222CC;
extern f32 D_00222090[];
extern void func_L00_006A9A78(void);
extern void func_L00_005AEA40(s32);
extern void func_L00_005AECE8(s32);
extern void func_004E7830(s32);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern s32 D_0022218C;
extern void func_004494E8(s32, s32);

/* Draws one split-screen view: sets the player up, copies its frame registers in and out around the draw, and times it. */
void func_L00_00595F48(s32 a, s32 b, s32 c, s32 d)
{
    f32 t;
    s32 i;
    s32 j;

    D_0021DD9C = a;
    func_L00_006A9A78();
    if (D_002221E8[a] != 0) {
        D_002221E8[a]();
    }
    func_L00_005AEA40(b);
    if (c == 0) {
        D_0022249C = 1;
    }
    i = D_0021DD9C;
    D_00222DD8 = D_00222E30[i];
    D_00222DDC = D_00222E40[i];
    D_00222DE8 = D_00222E50[i];
    D_00222E10 = D_00222E90[i];
    D_00222E04 = D_00222E60[i];
    D_00222E08 = D_00222E70[i];
    D_00222E0C = D_00222E80[i];
    t = (f32)*(volatile u32 *)0x10000800 / (D_00171D38[0] != 0 ? 11520.0f : 9600.0f);
    func_L00_005AECE8(a);
    D_00222090[a] = D_002222CC - t;
    j = D_0021DD9C;
    D_00222E60[j] = D_00222E04;
    D_00222E70[j] = D_00222E08;
    D_00222E80[j] = D_00222E0C;
    if (j != 0) {
        D_00222DD8 = D_00222E30[0];
        D_00222DDC = D_00222E40[0];
        D_00222DE8 = D_00222E50[0];
        D_00222E10 = D_00222E90[0];
        D_00222E04 = D_00222E60[0];
        D_00222E08 = D_00222E70[0];
        D_00222E0C = D_00222E80[0];
    }
    if (d == 0) {
        if (D_0022218C == 0) {
            func_004494E8(10, 0);
        }
        func_004E7830(1);
        func_004E7708();
        func_004E7688();
    }
    if (D_002221F8[a] != 0) {
        D_002221F8[a]();
    }
}
