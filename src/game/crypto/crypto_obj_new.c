/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *lib_malloc(u32 size);
extern s32 entry_list_init(u8 *object);
extern void crypto_handle_reset_sub(void *record);
extern const char crypto_obj_signature[];

/* Allocates a key object, initializes its list and sub-object, stores a marker and a pointer to
   itself. Returns 0, or 0x206 when out of memory. */
s32 crypto_obj_new(PalRecordObject **object_out)
{
    PalRecordObject *new_object = (PalRecordObject *)lib_malloc(sizeof(PalRecordObject));
    *object_out = new_object;
    if (new_object == NULL) {
        return 0x206;
    }
    entry_list_init((u8 *)new_object);
    crypto_handle_reset_sub(new_object->f14);
    new_object->f28 = crypto_obj_signature;
    new_object->f2C = new_object;
    return 0;
}
