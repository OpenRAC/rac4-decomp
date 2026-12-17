/* cflags: */
/* Same code as func_L00_00766DD0 (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
    s32 fC;
} Type1;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
} Type2;

typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} Type3;

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern s32 func_0015B558(void);
extern Type2 *D_002233A4;
extern Type3 D_172160[];

/* Pumps a pending request until it clears or times out and reports success. */
s32 func_L00_00771888(Type1 *arg0)
{
    s32 result = 1;
    Type2 *state = D_002233A4;

    if (arg0->f8 != 0) {
        Type3 *status = D_172160;

        do {
            if (func_0015B558() != 0 || status->f2C4 != 0) {
                state->f10 = 1;
                if (state->f14 == 0) {
                    state->f14 = 1;
                }
                result = 0;
            }
            state->f1C = 1;
            func_0015A050();
            state->f1C = 0;
            if ((s32)func_0012FEB0(func_0012E370(), 0x24000) - arg0->fC >= 0x3A99) {
                result = 0;
                break;
            }
        } while (arg0->f8 != 0);
    }
    arg0->f8 = 0;
    return result;
}
