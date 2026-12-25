#include "common.h"
#include "names/resident_data.h"

/* If arg0 differs from the cached value at `streamed_bank_state`+0x20, calls func_00461990 and func_00461CD8 with the cached fields. */
extern u8 streamed_bank_state[];
extern void func_00461990(int arg0, int arg1);
extern void func_00461CD8(int arg0, int arg1);

/* When `class_id` differs from the one held in the second streamed slot, loads it there and
   copies the settings of the slot's source class into the loaded one. */
void func_00461E48(int class_id) {
    u8 *state;

    state = streamed_bank_state;
    if (class_id != *(int *)(state + 0x20)) {
        func_00461990(class_id, 1);
        func_00461CD8(*(int *)(state + 0x24), *(int *)(state + 0x2C));
    }
}
