#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void streamed_texture_bank_load(int arg0, int arg1);
extern void moby_class_copy_settings(int arg0, int arg1);
extern char streamed_bank_state[];

/* Conditionally calls `streamed_texture_bank_load` and `moby_class_copy_settings` if arg0 differs from a cached value. */
void streamed_texture_bank_switch(int arg0) {
    if (arg0 != *(int *)streamed_bank_state) {
        streamed_texture_bank_load(arg0, 0);
        moby_class_copy_settings(*(int *)(streamed_bank_state + 4), *(int *)(streamed_bank_state + 12));
    }
}
