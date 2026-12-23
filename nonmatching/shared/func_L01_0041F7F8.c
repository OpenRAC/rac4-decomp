/* Not matching yet: BYTES 48/336 (tools/try_func.py func_L01_0041F7F8 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 f00;
    u128 f10;
    s32 f20;
    s32 f24;
    f32 f28;
    s32 f2C;
    s32 f30;
    f32 f34;
    s32 f38;
    s32 f3C;
} Data;

typedef struct {
    u8 pad00[0x10];
    u128 f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x78];
    Data *fAC;
} Obj;

extern u8 *func_L00_005DD000(s32, s32);
extern f32 func_L00_005E61D0(void);
extern s32 D_00223B4C;
extern f32 D_00223B50;
extern f32 D_00223B54;
extern f32 D_00223B58;
extern f32 D_00223B5C;
extern f32 D_00223B60;
extern f32 D_00223B64;
extern f32 D_00223B68;
extern f32 D_00223B6C;
extern f32 D_00223B70;
extern f32 D_00223B74;
extern f32 D_00223B78;
extern f32 D_00223B7C;
f32 D_002210E0 = 0;
s32 D_002210E4 = 0;
s32 D_002210E8 = 0;
f32 D_002210F4 = 0;
f32 D_002210F8 = 0;
s32 D_002210FC = 0;

/* Spawn the 0x1888 effect object, fill its parameters and twelve random values. */
Obj *func_L01_0041F7F8(u128 *a, u128 *b, u128 *c) {
    Obj *obj = (Obj *)func_L00_005DD000(0x1888, 0x80);

    if (obj != 0) {
        Data *d;

        obj->f10 = *a;
        obj->f30 = 0xFF;
        obj->f32 = 0xFF;
        obj->f20 = 0;
        d = obj->fAC;
        d->f28 = 2.0f;
        d->f24 = 0x69;
        d->f2C = 0x1E;
        d->f20 = 0;
        D_002210E4 = 0;
        D_002210E8 = 0;
        d->f30 = 0x50;
        d->f34 = 1.0f;
        D_002210E0 = 1.0f;
        d->f3C = 0x14;
        d->f10 = *b;
        D_002210F8 = 1.0f;
        D_002210F4 = 1.0f;
        d->f00 = *c;
        D_00223B4C = D_002210FC;
        d->f38 = -1;
        D_00223B50 = func_L00_005E61D0();
        D_00223B54 = func_L00_005E61D0();
        D_00223B58 = func_L00_005E61D0();
        D_00223B5C = func_L00_005E61D0();
        D_00223B60 = func_L00_005E61D0();
        D_00223B64 = func_L00_005E61D0();
        D_00223B68 = func_L00_005E61D0();
        D_00223B6C = func_L00_005E61D0();
        D_00223B70 = func_L00_005E61D0();
        D_00223B74 = func_L00_005E61D0();
        D_00223B78 = func_L00_005E61D0();
        D_00223B7C = func_L00_005E61D0();
    }
    return obj;
}
