#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

/* Fills a damage record with a push vector, source, flags and damage, and marks it active. */
void damage_record_init(void *record, s32 source, s32 flags, u128 push, f32 damage) {
    *(u128 *)((u8 *)record + 0x0) = push;
    *(s32 *)((u8 *)record + 0x10) = source;
    *(s32 *)((u8 *)record + 0x14) = flags;
    *(f32 *)((u8 *)record + 0x1C) = damage;
    *(s32 *)((u8 *)record + 0x20) = 1;
    *(u8 *)((u8 *)record + 0x19) = 0;
}
