/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x10];
    s32 f10;
    s32 f14;
} Unk172160;

typedef struct {
    char _p0[0x104];
    u8 f104[10];
} Unk21DFE8;

extern Unk172160 online_session_state;
extern Unk21DFE8 *match_setup;
typedef struct {
    s32 r0[4];
    s32 r1[4];
    s32 r2[4];
    s32 r3[4];
    s32 r4[4];
    s32 r5[4];
    s32 r6[4];
    s32 r7[4];
    s32 r8[4];
    s32 f90[3];
    u8 f9C[8];
} Saved;

typedef struct {
    s32 r0[8];
    s32 r1[8];
    s32 r2[8];
    s32 r3[8];
    s32 r4[8];
    s32 r5[8];
    s32 r6[8];
    s32 r7[8];
    s32 r8[8];
    u8 f120[8];
    u8 f128[8];
    s32 f130[4];
} Slots;

extern Saved D_00171D50;
extern Slots D_001DFAB0;
extern u8 control_layout[][4];

/* Copies each local player's saved settings into the slot of its controller, with the byte that belongs to the player's place in the game. */
void func_0045CC28(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 slot;
    s32 k;
    s32 count = online_session_state.f14;

    for (i = 0; i < count; i++) {
        n = -1;
        for (j = 0; j < 10; j++) {
            if (match_setup->f104[j] == online_session_state.f10) {
                n++;
                if (n == i) {
                    slot = j;
                    break;
                }
            }
        }
        k = D_001DFAB0.f130[i];
        if (k != -1) {
            D_001DFAB0.r0[k] = D_00171D50.r0[i];
            D_001DFAB0.r1[k] = D_00171D50.r1[i];
            D_001DFAB0.r2[k] = D_00171D50.r2[i];
            D_001DFAB0.r3[k] = D_00171D50.r3[i];
            D_001DFAB0.r4[k] = D_00171D50.r4[i];
            D_001DFAB0.r5[k] = D_00171D50.r5[i];
            D_001DFAB0.r6[k] = D_00171D50.r6[i];
            D_001DFAB0.r7[k] = D_00171D50.r7[i];
            D_001DFAB0.r8[k] = D_00171D50.r8[i];
            D_001DFAB0.f120[k] = control_layout[slot][0];
            D_001DFAB0.f128[k] = D_00171D50.f9C[k];
        }
    }
}
