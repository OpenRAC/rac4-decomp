/* PAL SCES_532.85 near miss.
 * SIZE 164/176. Dead-code elimination removes a byte load and the saved register that carries its base.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_003BC870 nonmatching/pal/l41_battledome_tower/func_L41_003BC870.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 count;
    u8 pad9[3];
    f32 range;
    u8 pad10[0x10];
    struct {
        u8 pad[8];
        f32 quarter;
        s32 clear;
    } at20;
} Created870;

typedef struct {
    u8 pad0[0x30];
    Created870 *slots[8];
    u8 tag53;
} State870;

extern void *func_L01_005CE9C0(void *, s32, s32, s32);

/* Fills an empty effect slot, or copies a vector into an existing one and bumps its count. */
void func_L41_003BC870(void *obj, void *src, s32 index)
{
    State870 *state = *(State870 **)((u8 *)obj + 0xAC);
    Created870 **slot = &state->slots[index];
    Created870 *cur = *slot;

    if (cur == NULL) {
        Created870 *created = func_L01_005CE9C0(src, 0, 1, 0);
        struct { u8 pad[8]; f32 quarter; s32 clear; } *inner;

        *slot = created;
        if (created != NULL) {
            inner = &created->at20;
            inner->clear = 0;
            inner->quarter = 0.25f;
            (*slot)->range = 60000.0f;
            (*slot)->color = state->tag53 ? 0x40808080 : 0x40808080;
        }
    } else {
        *(u128 *)((u8 *)cur + 0x10) = *(u128 *)src;
        cur = *slot;
        cur->count = (u8)(cur->count + 4);
    }
}
