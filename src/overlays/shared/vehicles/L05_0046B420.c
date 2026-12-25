#include "common.h"
#include "names/resident_data.h"

extern s32 current_level;
extern u8 D_002218A8[];
extern u8 D_002218B8[];
extern s32 D_002218C8[];
extern s32 D_002218D8[];
extern void func_L05_00600EF0(void *arg0, s32 arg1);

typedef struct { s16 f0[5]; } Type1;
typedef struct __attribute__((packed)) { u8 f0[12]; } Type2;
typedef struct __attribute__((packed)) { u8 f0[4]; } Type3;

// Picks one table by the cycle index and passes a copy of it to func_L05_00600EF0.
void func_L05_0046B420(void) {
    s32 idx;
    union Type4 {
        Type2 f0;
        Type1 f0_10;
        Type3 f0_4;
    } b;

    idx = (current_level - 1) % 20 + 1;
    switch (idx) {
    case 5:
        b.f0 = *(Type2 *)D_002218A8;
        func_L05_00600EF0(&b.f0, 6);
        break;
    case 7:
        b.f0_10 = *(Type1 *)D_002218B8;
        func_L05_00600EF0(&b.f0_10, 5);
        break;
    case 11:
        b.f0_10 = *(Type1 *)D_002218C8;
        func_L05_00600EF0(&b.f0_10, 5);
        break;
    case 14:
        b.f0_4 = *(Type3 *)D_002218D8;
        func_L05_00600EF0(&b.f0_4, 2);
        break;
    }
}
