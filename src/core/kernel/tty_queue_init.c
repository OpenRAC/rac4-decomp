/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 size; s32 count; s32 *read_pointer; s32 *write_pointer; s32 pad[2]; } Obj;
extern Obj tty_input_queue;

/* Initializes the TTY receive ring with the given size, empty, with read and write pointers at
   the start of its data. */
Obj *tty_queue_init(s32 size) {
    tty_input_queue.size = size;
    tty_input_queue.count = 0;
    tty_input_queue.write_pointer = tty_input_queue.pad;
    tty_input_queue.read_pointer = tty_input_queue.pad;
    return &tty_input_queue;
}
