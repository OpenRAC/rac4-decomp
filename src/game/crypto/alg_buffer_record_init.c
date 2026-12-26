/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "menu_record_memory.h"
#include "names/game.h"
extern void mem_set_checked(void *, s32, s32);
typedef struct { u8 data[0x8]; s32 release_callback; } AlgBufferRecord;

/* Clears the trailing word and the first 12 bytes. */
void alg_buffer_record_init(AlgBufferRecord *p) {
    p->release_callback = 0;
    mem_set_checked(p, 0, 0xC);
}
