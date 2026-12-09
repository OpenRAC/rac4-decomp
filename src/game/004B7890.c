#include "common.h"

typedef struct {
    u8 pad[0x2F10];
    s32 f2F10;
} Type1;

typedef struct {
    u8 pad[0x78];
    s32 f78[16][4];
} Type2;

extern void func_00497980(s32 arg0);
extern void func_004B5BE0(s32 context);
extern s32 func_00505B20(void);
extern Type1 *func_00510BE8(s32 arg0);

extern s32 D_001711D0[];
extern Type2 D_00171D38;
extern s32 D_00171EF0[][10];

/* Increments the selected option value by 8 up to 64 (wrapping to 0), copies it to the context table, and refreshes UI. */
void func_004B7890(void) {
    s32 context = func_00505B20();
    s32 category = func_00510BE8(context)->f2F10;
    s32 option = D_001711D0[category];

    if (D_00171EF0[option][category] == 0x40) {
        D_00171EF0[option][category] = 0;
    } else {
        D_00171EF0[option][category] += 8;
        if (D_00171EF0[option][category] > 0x40) {
            D_00171EF0[option][category] = 0x40;
        }
    }
    D_00171D38.f78[option][context] = D_00171EF0[option][category];
    func_00497980(0x10);
    func_004B5BE0(context);
}
