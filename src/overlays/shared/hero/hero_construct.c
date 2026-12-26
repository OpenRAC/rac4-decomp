#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void fill_words(void *, s32, s32);
extern void *hero_construct_base(u8 *p);
extern u8 hero_vtable[];

/* Clears a hero's 0x31F0 bytes, sets its table of methods and two initial bytes. */
void hero_construct(u8 *hero) {
    fill_words(hero, 0, 0x31f0);
    hero_construct_base(hero);
    *(u8 **)(hero + 0x14) = hero_vtable;
    *(u8 *)(hero + 0x266d) = 1;
    *(u8 *)(hero + 0x31cf) = 5;
}
