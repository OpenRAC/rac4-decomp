/* Not matching yet: BYTES 12/308 (tools/try_func.py func_L00_0072EC88 --diff). Not part of the build. */
typedef struct VTable {
    u8 pad0[0x20];
    void (*fn20)(void *, s32, s32);
    u8 pad1[0x80];
    void (*fnA4)(void *, s32);
    s32 (*fnA8)(void *);
} VTable;

typedef struct GameObj {
    u8 pad0[0x58];
    VTable *vtbl;
} GameObj;

typedef struct MenuState {
    u8 pad0[0x58];
    VTable *vtbl;
    u8 pad1[0xC0 - 0x5C];
    GameObj *unkC0;
    u8 pad2[0xD0 - 0xC4];
    GameObj *unkD0;
    u8 pad3[0x140 - 0xD4];
    GameObj *unk140;
    u8 pad4[0x74C - 0x144];
    u8 unk74C;
} MenuState;

extern void func_L00_0072EDC0(void *, s32);
extern s16 func_L00_00764420(int arg0);
extern s32 func_L00_007644A8(s32 arg0);

void func_L00_0072EC88(MenuState *arg0) {
    GameObj *obj;
    GameObj *d;

    obj = arg0->unkC0;
    func_L00_0072EDC0(arg0, func_L00_00764420(obj->vtbl->fnA8(obj)));

    obj = arg0->unkC0;
    if (obj->vtbl->fnA8(obj) == func_L00_007644A8(0x29) ||
        ((obj = arg0->unkC0), obj->vtbl->fnA8(obj) == func_L00_007644A8(0x30))) {
        d = arg0->unkD0;
        d->vtbl->fnA4(d, 0);
        d = arg0->unkD0;
        d->vtbl->fn20(d, 3, 0);
        d = arg0->unk140;
        d->vtbl->fn20(d, 3, 0);
        return;
    }
    d = arg0->unkD0;
    d->vtbl->fn20(d, 0, 0);
    d = arg0->unkD0;
    d->vtbl->fnA4(d, arg0->unk74C != 0);
    d = arg0->unk140;
    {
        s32 sel;
        sel = 3;
        if (arg0->unk74C != 0) {
            sel = 0;
        }
        d->vtbl->fn20(d, sel, 0);
    }
}
