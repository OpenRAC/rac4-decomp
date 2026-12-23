/* Not matching yet: BYTES 31/724 (tools/try_func.py func_L00_00720F08 --diff). Not part of the build. */
typedef struct { char *f0; s32 f4; } Pair;

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_005C9F50(s32 arg0);
extern void *func_L00_0070A0C8(void *arg0);
extern void *func_L00_0070A138(void *arg0);
extern void func_L00_0071B3C8(void *menu);
extern s32 func_L00_0071B8E8(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_0071BE28(u8 *arg0, s32 arg1, u32 arg2);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern u8 D_00171D38[];
extern s8 D_00220A20;
extern s8 D_00220A21;
extern char D_00220E40[];
extern char D_00220E48[];
extern u8 *D_002233A4;

#define VM(o, off) (*(void **)((u8 *)*(void **)((u8 *)(o) + 0x58) + (off)))
#define OBJ(off) (*(void **)(arg0 + (off)))

static inline void call80(void *o, s32 n, Pair *src) {
    Pair p = *src;
    ((void (*)(void *, s32, Pair *))VM(o, 0x80))(o, n, &p);
}

/* Sets up the menu screen: fills its widgets, texts and state. */
void func_L00_00720F08(u8 *arg0) {
    Pair a;
    s32 i;

    func_L00_0071BE28(arg0, 0x2D, 0xFFFFFFFF);
    { void *obj = OBJ(0xC0);
    ((void (*)(void *, s32))VM(obj, 0xE8))(obj, *(s32 *)(D_002233A4 + 0x3C) + 4); }
    a.f0 = D_00220E40;
    a.f4 = func_L00_005C9F50(0x1A5A);
    call80(OBJ(0xBC), 2, &a);
    { void *obj = OBJ(0xBC);
    ((void (*)(void *, s32, s32))VM(obj, 0x20))(obj, 3, 0); }
    { void *obj = OBJ(0xBC);
    ((void (*)(void *, s32))VM(obj, 0xA0))(obj, 1); }
    { void *obj = OBJ(0xBC);
    ((void (*)(void *, s32))VM(obj, 0x54))(obj, 0); }
    { void *obj = OBJ(0xD8);
    ((void (*)(void *, s32, s32))VM(obj, 0x20))(obj, 4, 0); }
    { void *obj = OBJ(0xDC);
    ((void (*)(void *, s32, s32))VM(obj, 0x20))(obj, 4, 0); }
    { void *obj = OBJ(0xE0);
    ((void (*)(void *, s32, s32))VM(obj, 0x20))(obj, 4, 0); }
    if (D_00171D38[0xBD] == 5) {
        { void *obj = OBJ(0xF4);
        ((void (*)(void *, f32, f32))VM(obj, 0x48))(obj, 0.8f, 0.8f); }
    }
    {
    s8 buf[0x50];
    s8 *str = buf;
    {
        void **p = (void **)(arg0 + 0xC8);
        for (i = 0; i < 4; i++, p++) {
            { void *obj = *p;
            ((void (*)(void *, s32, s32))VM(obj, 0x20))(obj, 2, 0); }
            { void *obj = *p;
            ((void (*)(void *, s32))VM(obj, 0x54))(obj, 0); }
        }
    }
    func_0011D920(str, (s8 *)D_00220E48, func_L00_005C9F50(0x1334), func_L00_005C9F50(0x1335));
    { void *obj = OBJ(0xCC);
    ((void (*)(void *, s8 *))VM(obj, 0x28))(obj, str); }
    func_0011D920(str, (s8 *)D_00220E48, func_L00_005C9F50(0x1336), func_L00_005C9F50(0x1337));
    { void *obj = OBJ(0xD0);
    ((void (*)(void *, s8 *))VM(obj, 0x28))(obj, str); }
    }
    func_L00_0071BEB8(arg0, 4, 1, 0x28, 0x2A);
    func_L00_0071BEB8(arg0, 5, 2, 3, 0xFFFFFFFF);
    func_L00_0071B3C8(arg0);
    func_L00_0071B8E8(arg0, 0xA, 0);
    arg0[0x264] = 1;
    arg0[0x274] = 1;
    *(s32 *)(arg0 + 0x388) = -1;
    *(s32 *)(arg0 + 0x38C) = -1;
    *(s32 *)(arg0 + 0x380) = 0xA;
    *(s32 *)(arg0 + 0x268) = 0;
    *(s32 *)(arg0 + 0x260) = 0;
    *(s32 *)(arg0 + 0x384) = 0;
    {
        s32 on = 1;
        D_00220A21 = on;
        D_00220A20 = on;
    }
    func_L00_0070A138(*(void **)(arg0 + 0xB4));
    func_L00_0070A0C8(*(void **)(arg0 + 0xB0));
    arg0[0x390] = 0;
}
