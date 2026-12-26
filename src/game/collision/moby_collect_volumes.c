#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 shadow_volume_mobys_short[];
extern s32 D_221444;
__asm__(".extern D_221444, 16");
extern void shadow_shapes_build();

/* Writes the moby's shapes to dst (or the start of scratchpad) as 32-byte records, a sphere with
   a zero second vector or a capsule of two, and returns how many there are. */
s32 moby_collect_volumes(u8 *moby, u8 *dst) {
    u8 *out = (u8 *)0x70000000;
    u8 *src;
    s32 i;
    s32 *count = (s32 *)0x70002000;
    if (dst != 0) out = dst;
    if (moby == 0) goto fail;
    if (*(u8 **)(moby + 0x24) == 0) return 0;
    if ((*(u8 **)(moby + 0x24))[0xF] == 0) goto fail;
    shadow_volume_mobys_short[0] = (s32)moby;
    D_221444 = 1;
    shadow_volume_mobys_short[1] = 0x1000;
    shadow_shapes_build(count, 0x2000);
    if (*count == 0) {
fail:
        return 0;
    }
    src = (u8 *)0x70002030;
    i = 0;
    while (i < *count) {
        if (*(s16 *)src == 0) {
            vu0_q v = *(vu0_q *)(src + 0x10);
            *(vu0_q *)(out + 0x10) = 0;
            src += 0x20;
            *(vu0_q *)out = v;
            out += 0x20;
        } else if (*(s16 *)src == 1) {
            *(vu0_q *)out = *(vu0_q *)(src + 0x10);
            *(vu0_q *)(out + 0x10) = *(vu0_q *)(src + 0x20);
            src += 0x30;
            out += 0x20;
        }
        i++;
    }
    return *count;
}
