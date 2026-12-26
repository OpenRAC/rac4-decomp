#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    char pad0[0x14];
    u16 f14;
    u16 f16;
    char pad18[7];
    u8 f1F;
} ViewInstanceEntry;

typedef struct {
    ViewInstanceEntry *start;
    ViewInstanceEntry *end;
} ViewInstanceList;

extern s32 D_0023AB14[];
extern s32 D_00324880[];
extern s32 D_00221D58;
extern s32 *D_00221D80;
extern s32 D_00221D74;
extern s32 D_00221D78;
extern s32 D_00221D7C;
extern ViewInstanceList D_00221D48;
extern s32 *hero_count_ptr;
extern ViewInstanceEntry *D_00221DA0[];
extern ViewInstanceEntry *D_00221DB0[];
extern s32 D_00221DC0[];
extern s32 D_00221DD0[];
extern s32 D_00221DE0[];

/* Resets the entry lists: clears the counters, then marks every 0x20-byte entry of the main list and, with two
   or more players, of each per-player list as free (f14 = 0xFFFF, f16 = 0, f1F = 0xFF). */
void view_instance_lists_reset(void) {
    ViewInstanceEntry *q;
    ViewInstanceEntry *p;
    s32 i;

    D_00221D58 = D_0023AB14[0];
    D_00221D80 = D_00324880;
    D_00221D74 = 0;
    D_00221D78 = 0;
    D_00221D7C = 0;
    for (q = D_00221D48.start; q != D_00221D48.end; q++) {
        q->f16 = 0;
        q->f14 = 0xFFFF;
        q->f1F = 0xFF;
    }
    if (*hero_count_ptr >= 2) {
        for (i = 0; i < *hero_count_ptr; i++) {
            D_00221DC0[i] = 0;
            D_00221DD0[i] = 0;
            D_00221DE0[i] = 0;
            for (p = D_00221DA0[i]; p != D_00221DB0[i]; p++) {
                p->f16 = 0;
                p->f14 = 0xFFFF;
                p->f1F = 0xFF;
            }
        }
    }
}
