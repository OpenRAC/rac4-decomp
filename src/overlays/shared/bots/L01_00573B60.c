#include "common.h"

typedef int u128 __attribute__((mode(TI)));

/* Fills a tactical brush: its 16-byte vector, kind, falloff flag, mark radius and amount.
   Returns 1. */
s32 func_L01_00573B60(void *brush, void *vector, s32 kind, s32 falloff, f32 mark_radius, f32 amount) {
    *(u128 *)brush = *(u128 *)vector;
    *(u8 *)((u8 *)brush + 0x10) = falloff;
    *(f32 *)((u8 *)brush + 0x18) = amount;
    *(f32 *)((u8 *)brush + 0x14) = mark_radius;
    *(u8 *)((u8 *)brush + 0x11) = kind;
    return 1;
}
