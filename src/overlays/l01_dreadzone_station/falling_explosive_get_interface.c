/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 falling_explosive_message_interface;
extern u8 falling_explosive_interface[];
s32 D_00221F98;

/* Returns the selected table and writes its size. */
void *falling_explosive_get_interface(void *obj, s32 id, s32 *size)
{
    switch (id) {
    case 13:
        *size = 4;
        return &falling_explosive_message_interface;
    case 14:
        *size = 28;
        return falling_explosive_interface;
    case 15:
        *size = 16;
        return &D_00221F98;
    default:
        return 0;
    }
}
