/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x8];
    void (*f8)(Obj *, s32);
} ObjVt;
struct Obj {
    ObjVt *vt;
};
extern void *func_01F07100(void);
extern void func_01F074FC(void *);
extern s32 func_01EEE13C(void);
extern Obj *D_0016E438;
extern Obj *D_0016E43C;

/* Destroys the two singleton objects through their deleting virtual at 0x8 and clears them. */
void func_01EEF9B4(void) {
    func_01F074FC(func_01F07100());
    if (D_0016E438 != 0) {
        func_01EEE13C();
        if (D_0016E438 != 0) {
            D_0016E438->vt->f8(D_0016E438, 3);
        }
        D_0016E438 = 0;
    }
    if (D_0016E43C != 0) {
        func_01EEE13C();
        if (D_0016E43C != 0) {
            D_0016E43C->vt->f8(D_0016E43C, 3);
        }
        D_0016E43C = 0;
    }
}
