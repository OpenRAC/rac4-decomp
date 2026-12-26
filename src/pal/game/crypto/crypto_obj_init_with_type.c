/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"
#include "names/pal/game.h"

extern s32 alg_call_init_if_unset(PalRecordObject *, const MenuTransferDescriptor *, const void *);

s32 crypto_obj_init_with_type(PalRecordObject *object, MenuTransferInit initialize, const void *argument)
{
    const MenuTransferDescriptor *descriptor;
    s32 status = crypto_obj_validate_resident(object);

    if (status != 0) {
        return status;
    }
    if (!initialize(&descriptor)) {
        return 0x205;
    }
    return alg_call_init_if_unset(object, descriptor, argument);
}
