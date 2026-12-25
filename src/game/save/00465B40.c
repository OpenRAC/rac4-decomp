/* cflags: */
/* C from the PAL source src/pal/game/save/00466388.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/resident_data.h"

extern u8 memcard_state[];
extern s32 D_0021DA40;
extern s32 current_level;
s32 D_0021F16C = 0;
extern s32 func_00138290(void *);
extern void func_00155A98(void *);
extern void func_00468A78(s32);

static inline u8 *card(void) {
    return memcard_state;
}

/* Stamps the time, packs the save data into `buffer`, records the level for the chosen slot (the
   current one when `level` is -1) and queues the card job that writes it. */
void func_00465B40(s32 buffer, s32 level) {
    u8 *job;

    func_00138290(&D_0021DA40);
    func_00155A98(&D_0021DA40);
    job = card();
    func_00468A78(buffer);
    *(s32 *)(job + 0x1DC) = buffer;
    *(u16 *)(job + 0x18) = D_0021F16C;
    *(s32 *)(job + 0x1B0) = 0;
    if (level == -1) {
        *(s32 *)(memcard_state + 0x34 + D_0021F16C * 32) = current_level;
    } else {
        *(s32 *)(memcard_state + 0x34 + D_0021F16C * 32) = level;
    }
    if (*(s32 *)(card() + 0x1CC) < 0) {
        *(s32 *)(card() + 0x1D0) = 0;
        *(s32 *)(card() + 0x1CC) = 0x13;
    }
}
