#include "common.h"

typedef struct { s32 f0; void (*f4)(void *); u8 pad[0x88]; } E90;
typedef struct { u8 pad[0x2B0]; s32 cnt; E90 *tbl; } Tab;
typedef struct { u8 pad[0x40]; u8 f40; u8 pad2[0xF]; } E50;

extern void func_L00_0066DA58(void *);
extern Tab D_1D2200[];
extern E50 D_0032AD20[];
s32 D_0021F5B4 = 0;

/* When D_0021F5B4 is set, runs the callback of every record in the table at D_001D2200 and
   updates each active one of the 12 records at D_0032AD20 with func_L00_0066DA58. */
void func_L00_0066D760(void) {
    s32 i;
    E50 *slot;
    E90 *record;

    if (D_0021F5B4 != 0) {
        for (i = 0; i < D_1D2200[0].cnt; i++) {
            record = (E90 *)(i * 0x90 + (s32)D_1D2200[0].tbl);
            if (record->f4 != 0) {
                record->f4(record);
            }
        }
        slot = D_0032AD20;
        do {
            if (slot->f40 != 0) {
                func_L00_0066DA58(slot);
            }
            slot++;
        } while ((s32)slot < (s32)&D_0032AD20[12]);
    }
}
