/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x24];
    void (*f24)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};
extern s32 func_01EEE13C(void);
extern Obj *func_01EE9D40(s32, s32);
extern void func_01EE9D90(Obj *, s32, s32);
extern Obj *func_01EE506C(s32, s32);
extern void func_01EE5104(Obj *, s32, s32);
extern Obj *D_0016E4B8;
extern Obj *D_0016E4BC;

/* Creates the two singleton objects on first use and calls the virtual at 0x24 of each. */
void func_01EEF8F4__pal(void) {
    s32 heap;
    Obj *o;

    heap = func_01EEE13C();
    if (D_0016E4B8 == 0) {
        o = func_01EE9D40(0x8AC4, heap);
        func_01EE9D90(o, heap, 1);
        D_0016E4B8 = o;
        o->vt->f24(o);
    }
    if (D_0016E4BC == 0) {
        o = func_01EE506C(0x9B00, heap);
        func_01EE5104(o, heap, 1);
        D_0016E4BC = o;
        o->vt->f24(o);
    }
}
