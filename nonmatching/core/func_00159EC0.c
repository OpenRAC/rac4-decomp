/* Not matching yet: BYTES 15/184 (tools/try_func.py func_00159EC0 --diff). Not part of the build. */
extern int func_001269A0();
extern int func_00126A30();
extern s32 func_00126A90(void);
extern int func_00126BA0();
extern int func_00127AD0();
extern void func_001370F8();
extern void func_00159DE0(void);
extern s8 D_00159EA0[];
extern u8 D_20FF40[];
extern void *D_22597F;
extern s32 D_21DB00;
extern s32 D_21DB04;
extern s32 D_0021DF80;
extern s32 D_0021DF84;

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
    s32 fC;
    void *f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

/* Creates the semaphore and the worker thread, starts it, then hands the semaphore to func_001370F8. */
void func_00159EC0(void) {
    Type1 t;
    Type2 s;

    D_0021DF80 = func_00126A90();
    s.f4 = 1;
    s.f8 = 0;
    s.f14 = 0;
    D_21DB00 = func_00126BA0(&s);
    func_00126A30(func_00126A90(), 2);
    t.f4 = (void *)func_00159DE0;
    t.f8 = D_20FF40;
    t.fC = 0x2000;
    t.f10 = &D_22597F;
    t.f14 = 1;
    D_21DB04 = func_001269A0(&t);
    func_00127AD0(D_21DB04, D_21DB00);
    D_0021DF84 = D_21DB00;
    func_001370F8(D_00159EA0, D_0021DF84);
}
