/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/L00_005C2988.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

void func_L00_005C1700(void *a0, void *a1);
extern u8 D_004C58D0[];
extern void func_L00_005C1700(void *, void *);
extern void func_0011AFC8(void *, s32, s32);

/* PAL: from rac3-decomp's func_L39_005958A0 */
void func_L00_005C17B0(s32 a0, s32 a1, s32 a2) {
    s32 off;
    off = a2;
    func_0011AFC8(D_004C58D0, a1, a2);
    D_004C58D0[off] = 0;
    func_L00_005C1700(D_004C58D0, a0);
}
