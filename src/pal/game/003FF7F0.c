/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"

extern s32 func_00408458(PalRecordObject *, const MenuTransferDescriptor *, const void *);

s32 func_003FF7F0__pal(PalRecordObject *object, MenuTransferInit initialize, const void *argument)
{
    const MenuTransferDescriptor *descriptor;
    s32 status = func_003FF868__pal(object);

    if (status != 0) {
        return status;
    }
    if (!initialize(&descriptor)) {
        return 0x205;
    }
    return func_00408458(object, descriptor, argument);
}
