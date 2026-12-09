/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_L02_0047EB30(s32, s32, f32, f32);
extern s32 D_222590[];
extern s32 D_22259C[];
extern s32 D_223730[];
extern s32 D_223734;

/* Publish D_222590 in D_223730 and D_22259C in D_223734, then run the shared
   routine twice for this object (type 8 with 2.5/0.0, then type 6 with
   1.2/0.5235988). */
void func_L02_0047EAB8(s32 object) {
    D_223730[0] = D_222590[0];
    D_223734 = D_22259C[0];
    func_L02_0047EB30(object, 8, 2.5f, 0.0f);
    func_L02_0047EB30(object, 6, 1.2f, 0.52359879f);
}
