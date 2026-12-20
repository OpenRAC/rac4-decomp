#include "common.h"

typedef s32 (*DialogPredicate)(void);

extern s32 func_L00_00719A28(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern const char *func_L00_005C9F50(s32);
extern void func_L00_0070BBE0(s32, s32, s32, s32);
extern char D_003F3E78[];

void *D_00220D14 = 0;
s32 D_00220A44 = -1;
s32 D_00220A48 = -1;
s32 D_00220A54 = -1;
s32 D_00220A58 = -1;
u8 D_00220A5D = 0;
u8 D_00220A5E = 0;
u8 D_00220A5F = 0;

/* Displays the pending peer notification and clears its state. */
void func_L00_0070AED0(void)
{
    void *context = D_00220D14;
    const char *text;

    if (D_00220A5D != 0) {
        D_00220A5D = 0;
        text = func_L00_005C9F50(0x33E9);
        func_L00_00719A28(context, (s32)text, (s32)D_003F3E78, 4, 0, 0, 0.6f, 0);
        func_L00_0070BBE0(D_00220A58, D_00220A54, 0, 0);
        return;
    }
    if (D_00220A5E != 0) {
        D_00220A5E = 0;
        D_00220A44 = -1;
        D_00220A48 = -1;
        text = func_L00_005C9F50(0x33ED);
        func_L00_00719A28(context, (s32)text, (s32)D_003F3E78, 4, 0, 0, 0.6f, 0);
    } else {
        D_00220A5F = 0;
        D_00220A44 = -1;
        D_00220A48 = -1;
        text = func_L00_005C9F50(0x33EE);
        func_L00_00719A28(context, (s32)text, (s32)D_003F3E78, 4, 0, 0, 0.6f, 0);
    }
}
