/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x76];
    u32 *data;
} ObjectData;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0];
    vu0_q direction;
} Object;

extern void *moby_get_damage_vars(ObjectData *);

/* Return the position offset along the object's direction when data is present. */
vu0_q beam_weapon_get_aim_point(Object *object)
{
    vu0_q result;

    if (object != NULL) {
        u8 *data = moby_get_damage_vars((ObjectData *)object);
        if (data != NULL) {
            vu0_q position;

            __asm__(
                "lqc2 $vf1, %1\n\t"
                "qmtc2 %3, %0\n\t"
                "vmulx.xyz $vf1, $vf1, %0x\n\t"
                "lqc2 %0, %2\n\t"
                "vadd.xyz %0, %0, $vf1"
                : "=&j"(position)
                : "m"(object->direction), "m"(object->position), "r"(*(u32 *)(data + 0x14))
                : "vf1");
            return position;
        } else {
            result = object->position;
        }
    } else {
        result = 0;
    }
    return result;
}
