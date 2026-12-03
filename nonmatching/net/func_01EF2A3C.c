/* Not matching yet: BYTES 53/228 (tools/try_func.py func_01EF2A3C --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
extern u8 D_0019C670[];
extern s32 func_0011AB04(char *);
extern s32 func_01EEC4E8(void *, char *, s32, f32);
extern void func_01F0C090(char *arg0, s32 arg1);

typedef struct Obj Obj;
typedef struct ObjVt {
    char _p0[0x10];
    void (*f10)(Obj *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef struct Self {
    s32 f0;
    s32 f4;
    char _p8[0x10];
    f32 f18;
    f32 f1C;
    char _p20[0x60];
    Obj **f80;
    char _p84[0x1C];
    s32 fA0;
    char _pA4[0x10];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    f32 fC0;
} Self;

void func_01EF2A3C(Self *arg0) {
    Obj *obj;
    s32 len;
    s32 a;
    char *s;
    f32 f;

    obj = *arg0->f80;
    s = (char *)arg0 + 0xC4;
    if (obj == 0) {
        func_01F0C090((char *)D_0019C670, 0x99);
    }
    if (arg0->f0 == 0 || (s32)arg0 == -0xC4) {
        func_01F0C090((char *)D_0019C670, 0x9A);
    }
    a = arg0->fBC;
    len = func_0011AB04(s);
    f = arg0->fC0;
    if (f > 0.0f) {
        len = func_01EEC4E8(obj, s, arg0->fB4, f);
    }
    obj->vt->f10(obj, arg0->f4, a, (s32)s, len,
                 arg0->fB4, arg0->fB8, arg0->fA0, arg0->f18, arg0->f1C);
}
