/* cflags: -O2 -G8 -fno-schedule-insns */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    u8 pad[0xAD0 - 0x10];
} S1;

extern void func_0015EF88(void *arg0);
extern S1 D_01F31380[];
s32 D_0021DFEC = 0;

/* Releases every one of the ten player records that is marked in use and lowers the in-use count
   for each. */
void func_0015F298(void) {
    S1 *record;
    S1 *end;

    record = D_01F31380;
    end = record + 10;
    do {
        if (record->fC != 0) {
            D_0021DFEC = D_0021DFEC - 1;
            func_0015EF88(record);
            record->fC = 0;
        }
        record++;
    } while ((s32)record < (s32)end);
}
