/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { void *vt; } Obj;
extern void func_01EE9D90();
typedef s32 (*Allocate)(u32);
typedef s32 (*Release)(s32);
typedef u32 (*NextWord)(void);
typedef s32 (*RegisterCallbacks)(Allocate, Release, NextWord, s32, s32);

extern s32 func_01EE5000(s32);
extern s32 func_01EE503C(s32);
extern s32 func_01EDF470(Allocate, Release, NextWord, s32, s32);
extern void func_01EDF4E8();
extern void func_01EDF5B8();
extern void func_01EDF5C0();
extern void func_01EDF6C0();
extern void func_01EDF750();
extern void func_01EDFAE8();
extern u32 func_01EA9BC8__pal(void);
extern u8 D_0016FCC8[];
extern s32 D_0016E3F0;
extern void (*D_0016E400[])();

/* Constructor: base constructor, sets the vtable, and on first use fills the callback table and calls its first entry. */
void func_01EE5104__pal(Obj *o) {
    func_01EE9D90(o);
    o->vt = D_0016FCC8;
    if (D_0016E3F0 == 0) {
        void (**t)() = &D_0016E400[2];
        RegisterCallbacks first = func_01EDF470;
        t[-2] = (void (*)())first;
        t[-1] = func_01EDF4E8;
        t[3] = func_01EDF750;
        t[4] = func_01EDFAE8;
        t[1] = func_01EDF5C0;
        t[2] = func_01EDF6C0;
        t[0] = func_01EDF5B8;
        first((Allocate)func_01EE5000, func_01EE503C, func_01EA9BC8__pal, 0x4000, 0x4000);
        D_0016E3F0 = 1;
    }
}
