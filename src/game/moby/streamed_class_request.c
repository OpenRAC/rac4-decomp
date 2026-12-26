#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* If arg0 differs from the cached value at `streamed_bank_state`+0x20, calls `streamed_texture_bank_load` and `moby_class_copy_settings` with the cached fields. */
extern u8 streamed_bank_state[];
extern void streamed_texture_bank_load(int arg0, int arg1);
extern void moby_class_copy_settings(int arg0, int arg1);

/* When `class_id` differs from the one held in the second streamed slot, loads it there and
   copies the settings of the slot's source class into the loaded one. */
void streamed_class_request(int class_id) {
    u8 *state;

    state = streamed_bank_state;
    if (class_id != *(int *)(state + 0x20)) {
        streamed_texture_bank_load(class_id, 1);
        moby_class_copy_settings(*(int *)(state + 0x24), *(int *)(state + 0x2C));
    }
}
