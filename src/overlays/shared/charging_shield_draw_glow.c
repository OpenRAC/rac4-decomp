#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct { u8 pad0[0xC0]; u128 fC0; } Type1;

extern void charging_shield_draw_fan(void *arg0, s32 arg1, f32 arg2, f32 arg3);

// Copy four quadwords and pass the stack block and sprite fields to `charging_shield_draw_fan`.
void charging_shield_draw_glow(Type1 *record) {
    u128 buf[4];
    u8 *obj = (u8 *)record;
    u32 p = (u32)obj + 0xC0;
    u8 *metadata;

    buf[0] = record->fC0;
    buf[1] = *(u128 *)(p + 0x10);
    buf[2] = *(u128 *)(p + 0x20);
    buf[3] = *(u128 *)(obj + 0x10);
    metadata = *(u8 **)(obj + 0xAC);
    charging_shield_draw_fan(buf, *(s16 *)(metadata + 0xC), *(f32 *)(metadata + 4), *(f32 *)(obj + 0xF8));
}
