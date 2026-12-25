/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "vu0.h"

extern void func_L00_006BB4A8(u8 *);

/* Clear the common object state and the additional fields. */
void func_L00_006F2300(u8 *object)
{
    func_L00_006BB4A8(object);
    qzero(object + 0x3A40);
    object[0x3A13] = 0;
    object[0x3A11] = 0;
}
