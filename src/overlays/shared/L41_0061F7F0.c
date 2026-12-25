#include "common.h"
#include "names/resident_data.h"

extern u8 D_0038D760[];
extern u8 D_1F1408[];
extern s32 current_level;
typedef struct { u32 f0[16]; } Type1;

// Copies the 64-byte table at D_0038D760 to the stack, then for each of its 16 words clears bit (`current_level` - 1) % 20 in the 12-byte record at D_1F1408 + word * 12.
void func_L41_0061F7F0(void) {
    Type1 blk;
    s32 i;

    blk = *(Type1 *)D_0038D760;
    for (i = 0; i < 16; i++) {
        s32 rem = (current_level - 1) % 20;
        *(u32 *)(D_1F1408 + blk.f0[i] * 12) &= ~(1 << rem);
    }
}
