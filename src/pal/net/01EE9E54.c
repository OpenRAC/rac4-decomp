/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Obj Obj;
struct Obj { void *vt; char _p4[0x1C]; s32 f20; char _p24[0x118]; char f13C[0x404]; char f540[0x816C]; char f86AC[0x410]; s32 f8ABC; };
extern char D_0016FD40[];
extern char D_0019B8F0[];
extern void func_01F0C090(char *, s32);
extern void func_01F070D0(Obj *);
extern void func_01EF221C(void *, s32);
extern void func_01EF0B14(void *, s32);
extern void func_01F07060(Obj *, s32);
extern void func_01EE9D70(Obj *);

// Destructor: restores the vtable, reports members still set, destroys the three sub-objects and the base, frees the object when bit 0 of flags is set.
void func_01EE9E54(Obj *o, s32 flags) {
    o->vt = D_0016FD40;
    if (o->f20 != 0) {
        func_01F0C090(D_0019B8F0, 0x58);
    }
    if (o->f8ABC != 0) {
        func_01F0C090(D_0019B8F0, 0x59);
    }
    func_01F070D0(o);
    func_01EF221C(o->f86AC, 2);
    func_01EF0B14(o->f540, 2);
    func_01EF221C(o->f13C, 2);
    func_01F07060(o, 0);
    if (flags & 1) {
        func_01EE9D70(o);
    }
}
