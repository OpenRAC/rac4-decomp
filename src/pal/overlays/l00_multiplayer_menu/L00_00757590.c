/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/menu_handoff.h"

s32 D_00221478 = 0;
s32 D_0022147C = 0;

void func_L00_00757590(s32 arg0, s32 arg1) {
    func_L00_007568E8();
    D_00221478 = arg0;
    D_0022147C = arg1;
}

extern s32 D_001719C8[];
s32 D_L00_00221494 = 0;

s32 func_L00_0069DCD8(s32);

/* When card word +8 is 2, open menu page 7 and invoke the object callback; always publish mode 2. */
void func_L00_00757640(PalMenuHandoffChild *obj) {
    s32 mode;
    s32 page;
    s32 *slot;

    mode = 2;
    if (D_001719C8[2] == mode) {
        func_L00_0069DCD8(0xA);
        func_0047FEB0(0x10, 1, 3, 0, 0);
        page = 7;
        slot = &D_L00_0021DF08;
        *slot = page;
        obj->methods->refresh(obj);
    }
    D_L00_00221494 = mode;
}

extern u8 D_0021F50C;

void func_L00_007568B8(void);
s32 func_L00_007697C0(s32);

/* Mark the selected 0x1E0 record, open menu page 6, play 0x72 and clear the posted mode. */
void func_L00_00757A90(PalMenuHandoffChild *obj) {
    PalMenuHandoffRecord *rec;
    s32 index;
    PalMenuHandoffMethods *methods;
    s32 *slot;

    index = D_00221478;
    rec = &D_003DB030[index];
    rec->fDC = 1;
    if ((rec->f40 & 1) == 0) {
        rec->f2D = 0;
    }
    func_L00_007568B8();
    D_0021F50C = 0;
    func_0047FEB0(0x10, 1, 1, 0, 0);
    slot = &D_L00_0021DF08;
    *slot = 6;
    methods = obj->methods;
    methods->refresh(obj);
    func_L00_007697C0(0x72);
    D_L00_00221494 = 0;
}

extern void func_L00_007575D0(void *);
extern void func_L00_007576B8(void *);
extern s32 func_L00_00757748(void *, s32 *);
extern s32 func_L00_00757B30(void *);
extern void func_L00_0071F8B0(void *, u32);

/* Dispatch the current menu page and update the selected slot. */
s32 func_L00_00757460(u8 *obj, s32 arg1) {
    s32 result;
    s32 slot;
    u8 *entry;
    u8 *inner;

    result = 0;
    switch (D_L00_00221494) {
    case 0:
        func_L00_007575D0(obj);
        break;
    case 1:
        func_L00_00757640((PalMenuHandoffChild *)obj);
        break;
    case 2:
        func_L00_007576B8(obj);
        break;
    case 3:
        result = func_L00_00757748(obj, &arg1);
        break;
    case 6:
        func_L00_00757A90((PalMenuHandoffChild *)obj);
        break;
    case 7:
        result = func_L00_00757B30(obj);
        break;
    }
    slot = *(s32 *)(obj + 0x230);
    if (slot != -1) {
        entry = *(u8 **)(((u32)slot << 2) + obj + 0xB0);
        inner = *(u8 **)(entry + 0x58);
        func_L00_0071F8B0(obj, (*(s32 (**)(u8 *))(inner + 0x44))(entry));
    } else {
        func_L00_0071F8B0(obj, 0xFFFFFFFF);
    }
    return result;
}
