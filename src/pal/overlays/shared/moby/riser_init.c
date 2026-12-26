#include "moby_lifecycle.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern u8 *moby_spawn_pal(s32 classId, s32 privateSize);

extern void func_L01_00493B48(void *object, s32 mode);
extern void moby_get_bangle_mask(u8 *object, s32 *out, s32 *out2);
extern void moby_update_bounds(u8 *spawn);

/* Spawn class 0x24AE and configure it with its parent. */
void riser_init(u8 *object)
{
    u8 *state = *(u8 **)(object + 0xAC);
    union {
        u16 half[2];
        s32 word;
    } bits;
    s32 unused;
    u8 *spawn;
    u8 **slot = (u8 **)(state + 0x60);
    u16 flags;

    *slot = moby_spawn_pal(0x24AE, 0x80);
    if (*slot == NULL) {
        moby_delete((struct MobyRetireView *)object);
        return;
    }
    *(s32 *)(state + 0x64) = 0;
    func_L01_00493B48(object, 1);
    flags = *(u16 *)(object + 0x34);
    *(s32 *)(object + 0x98) = 0;
    object[0x31] = 1;
    *(u16 *)(object + 0x34) = flags & 0xFFFE;
    moby_get_bangle_mask(object, &bits.word, &unused);
    *(u16 *)(object + 0x74) = bits.half[0];
    *(u16 *)(*slot + 0x74) = bits.half[0];
    moby_change_class((struct Type0 *)*slot, 0x24AE);
    moby_update_bounds(*slot);
    *(u16 *)(*slot + 0x34) |= 1;
    (*slot)[0x31] = 0;
    spawn = *slot;
    *(s32 *)(spawn + 0x98) = *(s32 *)(*(u8 **)(spawn + 0x24) + 0x10);
    (*slot)[0x20] = 5;
    (*slot)[0x30] = 0x40;
    *(u16 *)(*slot + 0x32) = 0x40;
    *(vu0_q *)(*slot + 0xF0) = *(vu0_q *)(object + 0xF0);
    *(f32 *)(state + 0x54) = 4.0f;
    *(s32 *)(state + 0x58) = 1;
    *(u16 *)(object + 0x36) |= 0x10;
}
