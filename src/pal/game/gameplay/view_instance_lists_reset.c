#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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

extern s32 D_0023AC14[];
extern s32 D_00324880[];
extern s32 D_00221E58;
extern s32 *D_00221E80;
extern s32 D_00221E74;
extern s32 D_00221E78;
extern s32 D_00221E7C;
extern ViewInstanceList D_00221E48__pal;
extern s32 *hero_count_ptr;
extern ViewInstanceEntry *D_00221EA0[];
extern ViewInstanceEntry *D_00221EB0__pal[];
extern s32 D_00221EC0__pal[];
extern s32 D_00221ED0__pal[];
extern s32 D_00221EE0__pal[];

/* Resets the entry lists: clears the counters, then marks every 0x20-byte entry of the main list and, with two
   or more players, of each per-player list as free (f14 = 0xFFFF, f16 = 0, f1F = 0xFF). */
void view_instance_lists_reset(void) {
    ViewInstanceEntry *q;
    ViewInstanceEntry *p;
    s32 i;

    D_00221E58 = D_0023AC14[0];
    D_00221E80 = D_00324880;
    D_00221E74 = 0;
    D_00221E78 = 0;
    D_00221E7C = 0;
    for (q = D_00221E48__pal.start; q != D_00221E48__pal.end; q++) {
        q->f16 = 0;
        q->f14 = 0xFFFF;
        q->f1F = 0xFF;
    }
    if (*hero_count_ptr >= 2) {
        for (i = 0; i < *hero_count_ptr; i++) {
            D_00221EC0__pal[i] = 0;
            D_00221ED0__pal[i] = 0;
            D_00221EE0__pal[i] = 0;
            for (p = D_00221EA0[i]; p != D_00221EB0__pal[i]; p++) {
                p->f16 = 0;
                p->f14 = 0xFFFF;
                p->f1F = 0xFF;
            }
        }
    }
}
