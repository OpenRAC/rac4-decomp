#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1B0];
    s32 f1B0;
    u8 pad1[0x10];
    s32 f1C4;
    u8 pad2[4];
    s32 f1CC;
    s32 f1D0;
    u8 pad3[8];
    u8 *f1DC;
    u8 pad4[4];
    s32 f1E4;
} S;
extern S memcard_state;
extern s32 D_0021DA40;
extern u8 D_001FB530[];
extern u8 D_003D80C0[];
extern s32 func_00138290(void *);
extern void func_00155A98(void *);
extern s32 save_section_pack(void *, s32, void *);

/* With a card selected and a save requested, packs the common save sections and queues memory
   card operation 0x22 if none is pending; returns whether operation 0x22 is queued. */
s32 func_00469118(void)
{
    func_00138290(&D_0021DA40);
    func_00155A98(&D_0021DA40);
    if (memcard_state.f1B0 == -1) {
        return 0;
    }
    if (memcard_state.f1E4 != 0 && memcard_state.f1C4 < 3 && memcard_state.f1CC < 0) {
        memcard_state.f1DC = D_001FB530;
        save_section_pack(D_001FB530, 0, D_003D80C0);
        if (memcard_state.f1CC < 0) {
            memcard_state.f1CC = 0x22;
            memcard_state.f1D0 = memcard_state.f1B0;
        }
    }
    return memcard_state.f1CC == 0x22;
}
