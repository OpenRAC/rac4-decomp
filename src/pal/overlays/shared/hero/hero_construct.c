#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void fill_words(void *, s32, s32);
extern void *hero_construct_base(u8 *p);
extern u8 hero_vtable[];

/* PAL: from rac3-decomp's func_L39_0065F468, constants adapted */
void hero_construct(u8 *hero) {
    fill_words(hero, 0, 0x31f0);
    hero_construct_base(hero);
    *(u8 **)(hero + 0x14) = hero_vtable;
    *(u8 *)(hero + 0x266d) = 1;
    *(u8 *)(hero + 0x31cf) = 5;
}
