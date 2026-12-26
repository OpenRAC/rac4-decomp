/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *light_volumes;

void moby_find_light_volume(void *moby);
s32 moby_volume_light_blend(void *moby, void *volume);
void moby_pack_render_fields(void *moby, u32 color, u64 first, u64 second, u64 third);

static __inline__ vu0_q turn(vu0_q v, const vu0_q *m) {
    vu0_q r = m[0]; vu0_q z = m[2]; vu0_q y = m[1];
    __asm__("vmulax.xyzw ACC, %0, %1x" : "+j"(r) : "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %1y\n\tlqc2 %0, %4\n\tvmaddaz.xyzw ACC, %3, %1z\n\tvmaddw.xyzw %0, %0, %1w" : "+&j"(r) : "j"(v), "j"(y), "j"(z), "m"(m[3]));
    return r;
}

static __inline__ vu0_q clip_cube(vu0_q v) {
    __asm__ __volatile__("vclipw.xyz %0, $vf0w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop" : : "j"(v));
    return v;
}

static __inline__ s32 clip_flags(void) {
    s32 flags;
    __asm__ __volatile__ ("cfc2.ni %0, $vi18" : "=r"(flags));
    return flags;
}

/* Lights the moby from its volume, or with the default lighting outside it. */
void moby_update_volume_light(u8 *moby) {
    u8 *volumes = light_volumes;

    if (volumes != 0) {
        s32 index = moby[0x3B];

        if (index == 0) {
            moby_find_light_volume(moby);
        } else {
            u8 *volume = volumes + *(u16 *)(volumes + index * 2);

            if (moby_volume_light_blend(moby, volume) == 0) {
                vu0_q point[1];

                point[0] = clip_cube(turn(vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_w_const(0x3F80)), (vu0_q *)volume));
                if ((clip_flags() & 0x3F) == 0) {
                    moby_pack_render_fields(moby, *(u32 *)(volume + 0x40), volume[0x4A], volume[0x4A], 0);
                    moby[0x3B] = index;
                } else {
                    moby_find_light_volume(moby);
                }
            }
        }
    }
}
