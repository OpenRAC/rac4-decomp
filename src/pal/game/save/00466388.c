#include "common.h"
#include "names/pal/resident_data.h"

extern u8 D_001719C8[];
extern s32 D_0021DAC0;
extern s32 current_level;
s32 D_0021F1EC = 0;
extern s32 func_00138290__pal(void *);
extern void func_00155A98(void *);
extern void func_00469308(s32);

static inline u8 *card(void) {
    return D_001719C8;
}

/* Stamps the time, packs the save data into `buffer`, records the level for the chosen slot (the
   current one when `level` is -1) and queues the card job that writes it. */
void func_00466388(s32 buffer, s32 level) {
    u8 *job;

    func_00138290__pal(&D_0021DAC0);
    func_00155A98(&D_0021DAC0);
    job = card();
    func_00469308(buffer);
    *(s32 *)(job + 0x1DC) = buffer;
    *(u16 *)(job + 0x18) = D_0021F1EC;
    *(s32 *)(job + 0x1B0) = 0;
    if (level == -1) {
        *(s32 *)(D_001719C8 + 0x34 + D_0021F1EC * 32) = current_level;
    } else {
        *(s32 *)(D_001719C8 + 0x34 + D_0021F1EC * 32) = level;
    }
    if (*(s32 *)(card() + 0x1CC) < 0) {
        *(s32 *)(card() + 0x1D0) = 0;
        *(s32 *)(card() + 0x1CC) = 0x13;
    }
}
