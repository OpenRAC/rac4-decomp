/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
/* NTSC-U counterpart of src/pal/overlays/shared/network/remote_hero_reset_motion.c. */
#include "vu0.h"
#include "names/levels.h"

extern void hero_reset_motion_vectors(u8 *);

/* Clear the common object state and the additional fields. */
void remote_hero_reset_motion(u8 *object)
{
    hero_reset_motion_vectors(object);
    qzero(object + 0x3A40);
    object[0x3A13] = 0;
    object[0x3A11] = 0;
}
