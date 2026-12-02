/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_01EA06A8(s32 *arg0);
extern s32 func_01EA4520(void);
extern s32 func_01EA4570(u32 index);
extern s32 func_01EA45A0(void *o);
extern s32 func_01EA4D10(void);
extern s32 func_01EAA610(void);
extern s32 D_00167F2C[];
extern u8 *D_00167F30[];
extern u8 *D_00167F38[];
extern s32 D_00167F40[];
extern s32 D_00167F58[];
extern s32 D_00167F70[];

/* Shuts the net layer down: runs the handle's methods, clears the four slots and the flags. */
s32 func_01EA4150(void) {
    s32 s2;
    s32 temp;
    s32 v;

    func_01EA4D10();
    if (D_00167F38[0] != NULL) {
        v = *(s32 *)(D_00167F38[0] + 0x138);
        if (v != 0) {
            ((void (*)(s32))(*(s32 *)(D_00167F38[0] + 0x1C)))(v);
        }
        ((s32 (*)(u8 *))(*(s32 *)(D_00167F38[0] + 0xA4)))(D_00167F38[0]);
        ((s32 (*)(void))(*(s32 *)(D_00167F38[0] + 0x58)))();
        ((void (*)(void))(*(s32 *)(D_00167F38[0] + 0x60)))();
        if (*(s32 *)(D_00167F38[0] + 0x130) != 0) {
            func_01EA06A8((s32 *)(D_00167F38[0] + 0x130));
        }
        ((void (*)(u8 *))(*(s32 *)(D_00167F38[0] + 0xF4)))(D_00167F38[0]);
    }
    s2 = 0;
    func_01EAA610();
    do {
        temp = func_01EA4570(s2++);
        if (temp != 0) {
            if ((D_00167F30[0] != NULL) && (((s32 (*)(s32))(*(s32 *)(D_00167F30[0] + 0x18)))(temp) != 0)) {
                ((s32 (*)(s32))(*(s32 *)(D_00167F30[0] + 0x8)))(temp);
            }
            func_01EA45A0((void *)temp);
        }
    } while (s2 < 4);
    func_01EA4520();
    if (D_00167F70[0] != 0) {
        ((s32 (*)(void))(*(s32 *)((u8 *)D_00167F40[0] + 0x70)))();
        D_00167F70[0] = 0;
    }
    if (D_00167F2C[0] != 0) {
        ((void (*)(void))(*(s32 *)((u8 *)D_00167F2C[0] + 0x10)))();
    }
    D_00167F58[0] = 0;
    return 0;
}
