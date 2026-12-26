#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L00_00696108(void *a0, s32 a1, s32 a2, s32 a3);
extern s32 D_00223120;
extern char hero_trails[];

typedef struct {
    u128 a;
    u128 b;
} Entry;

typedef struct {
    Entry e[8];
    s32 head;
    s32 count;
} HeroTrail;

/* Appends the hero's two vectors at +0xA0 and +0xB0 to the 8-entry ring of the player given by
   +0x2F10, and counts up to 8 entries. */
void hero_trail_push(char *hero)
{
    HeroTrail *trail = (HeroTrail *)(*(s32 *)(hero + 0x2F10) * 0x110 + hero_trails);
    Entry *entries = trail->e;
    s32 slot;

    slot = func_L00_00696108(&D_00223120, trail->head + 1, 0, 7);
    trail->head = slot;
    entries[slot].a = *(u128 *)(hero + 0xA0);
    entries[trail->head].b = *(u128 *)(hero + 0xB0);
    if (trail->count < 8) {
        trail->count = trail->count + 1;
    }
}
