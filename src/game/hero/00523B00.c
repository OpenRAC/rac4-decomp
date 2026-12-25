#include "common.h"

typedef struct Hero {
    u8 prefix[0x1F80];
    f32 amount;
    f32 duration;
    s32 value;
    u16 kind;
    u16 flags;
} Hero;

/* Stores a value, kind, amount and duration in the hero's fields at 0x1F80, and updates the
   flags there by clearing then setting the given bits. */
void func_00523B00(Hero *hero, s16 value, u8 kind, u8 set_mask, u8 clear_mask, f32 amount, f32 duration)
{
    u16 flags = (hero->flags & ~clear_mask) | set_mask;
    hero->value = value;
    hero->kind = kind;
    hero->flags = flags;
    hero->amount = amount;
    hero->duration = duration;
}
