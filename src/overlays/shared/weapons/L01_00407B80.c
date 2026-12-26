#include "common.h"

typedef struct ShockCannonMoby ShockCannonMoby;
struct ShockCannonMoby {
    char _p0[0x74];
    u16 f74;
};
/* Update the observed field through the documented pointer offsets. */

void func_L01_00407B80(ShockCannonMoby *moby) {
    moby->f74 = (u16) (moby->f74 | 3);
}
