/* Not matched: PAL SCES_532.85.
 * BYTES 6/732 (2 words differ).
 * At 0x2A0 the two argument moves before the 0x44 method call (daddu a0,s0 / daddu a3,v0) come out in the
 * opposite order; every other instruction matches.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0073A5E0 nonmatching/pal/l00_multiplayer_menu/func_L00_0073A5E0.c --diff
 */
#include "common.h"

extern void func_L00_0070CD80(s32 arg0, s32 arg1);
extern void func_L00_00710A60(void *, s32, s32, s32);
extern s16 func_L00_00764420(int arg0);

#define OBJ_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
#define CALL_M(o, m) ((*(s32 (**)(void *))((u8 *)OBJ_PTR(o, 0x58) + (m)))(o))

void func_L00_0073A5E0(void *arg0) {
    u8 *p;
    s32 v;

    if (CALL_M(OBJ_PTR(arg0, 0xC0), 0xA8) == 0) {
        func_L00_0070CD80((s32)((u8 *)arg0 + 0x260), 5);
    } else if (CALL_M(OBJ_PTR(arg0, 0xC0), 0xA8) == 1) {
        func_L00_00710A60((u8 *)arg0 + 0x260, 5, 2, 0);
    } else if (CALL_M(OBJ_PTR(arg0, 0xC0), 0xA8) == 2) {
        func_L00_00710A60((u8 *)arg0 + 0x260, 5, 2, 3);
    } else if (CALL_M(OBJ_PTR(arg0, 0xC0), 0xA8) == 3) {
        func_L00_00710A60((u8 *)arg0 + 0x260, 5, 2, 4);
    } else if (CALL_M(OBJ_PTR(arg0, 0xC0), 0xA8) == 4) {
        func_L00_00710A60((u8 *)arg0 + 0x260, 5, 2, 1);
    } else if (CALL_M(OBJ_PTR(arg0, 0xC0), 0xA8) == 5) {
        func_L00_00710A60((u8 *)arg0 + 0x260, 5, 2, 2);
    }
    p = (u8 *)arg0 + 0x260;

    v = CALL_M(OBJ_PTR(arg0, 0xC4), 0xA8);
    if (v == 0) {
        func_L00_0070CD80((s32)p, 3);
    } else {
        func_L00_00710A60(p, 3, 2, func_L00_00764420(v - 1));
    }

    if (CALL_M(OBJ_PTR(arg0, 0xC8), 0xA8) == 0) {
        func_L00_0070CD80((s32)p, 0x2A);
    } else if (CALL_M(OBJ_PTR(arg0, 0xC8), 0xA8) == 1) {
        func_L00_00710A60(p, 0x2A, 2, 0);
    } else if (CALL_M(OBJ_PTR(arg0, 0xC8), 0xA8) == 2) {
        func_L00_00710A60(p, 0x2A, 2, 1);
    }

    v = CALL_M(OBJ_PTR(arg0, 0xCC), 0xD8);
    if (v == 0) {
        func_L00_0070CD80((s32)p, 4);
    } else {
        func_L00_00710A60(p, 4, 1, v);
    }
    func_L00_00710A60(p, 0x3A, 2, 0);
    v = CALL_M(OBJ_PTR(arg0, 0xD0), 0xA8);
    func_L00_00710A60(p, 0x44, 2, v);
    func_L00_00710A60(p, 0, 4, 0);
}
