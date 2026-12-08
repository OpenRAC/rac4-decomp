#include "common.h"

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[8];
    s16 f80;
} Type1;

extern u8 D_00221F48[2];
extern Type1 D_00237000[];
extern void func_004F3538(void);
extern s32 func_004F5000(void);
extern void func_004F5350(void);
extern void func_004F5028(s32, s32, s32, s32);

/* Refresh the enabled display path and apply the current dimensions. */
void func_004F63A8(void)
{
    if (D_00221F48[0]) {
        s32 enabled = 1;

        func_004F3538();
        if (func_004F5000() == enabled)
            func_004F5350();
        if (!D_00221F48[1])
            D_00221F48[1] = enabled;
    }

    func_004F5028(D_00237000->f74, D_00237000->f80, 15, 15);
}
