#include "common.h"

typedef struct Obj {
    char pad0[0x20];
    u8 f20;
} Obj;

typedef struct PalObjectCallbackNode PalObjectCallbackNode;

extern s32 D_0021E9C8;
extern PalObjectCallbackNode *D_00222B9C;
extern s32 func_L01_00576998(void);
extern s32 func_L01_005768F8(void);
extern void func_00473A88(Obj *o, u8 state, s32 type);
extern void func_004493E8(PalObjectCallbackNode **a, void (*b)(void *), void *c);
extern void func_L01_003CF890(void *);

/* State step: in state 0 waits for func_L01_00576998 then moves to state 1; otherwise prunes the
   list and queues func_L01_003CF890 for this object. */
void func_L01_003CF800(Obj *o) {
    switch (o->f20) {
    case 0:
        if (D_0021E9C8 == 0) {
            if (func_L01_00576998()) {
                func_00473A88(o, 1, -1);
            }
            break;
        }
    case 1:
        func_L01_005768F8();
        func_004493E8(&D_00222B9C, func_L01_003CF890, o);
        break;
    }
}
