/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { s32 f0; s32 f4; s32 *f8; s32 *fC; s32 pad[2]; } Obj;
extern Obj D_1A5B80;

/* Initializes the TTY receive ring with the given size, empty, with read and write pointers at
   the start of its data. */
Obj *tty_queue_init(s32 size) {
    D_1A5B80.f0 = size;
    D_1A5B80.f4 = 0;
    D_1A5B80.fC = D_1A5B80.pad;
    D_1A5B80.f8 = D_1A5B80.pad;
    return &D_1A5B80;
}
