/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"

void crypto_handle_release_sub(void *);
s32 pool_destroy(u8 *);
extern s32 lib_free(void *);
/* Destroys and frees *object_ptr if it is a valid key object, then sets *object_ptr to null. */
void crypto_obj_free(PalRecordObject **object_ptr) {
    PalRecordObject *object = *object_ptr;
    if (object == 0) {
        return;
    }
    if (crypto_obj_validate_resident(object) != 0) {
        *object_ptr = 0;
        return;
    }
    object->f2C = 0;
    crypto_handle_release_sub(object->f14);
    pool_destroy((u8 *)object);
    lib_free(object);
    *object_ptr = 0;
}
