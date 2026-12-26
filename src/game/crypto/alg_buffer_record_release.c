/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
s32 alg_call_init_if_unset(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);
typedef struct { void *buf; s32 size; void (*callback)(void *); } AlgBufferRecord;

/* Releases the buffer of a record (pointer, size, optional callback): runs the callback on the
 * buffer if there is one, wipes the buffer, sets the size to 0 and frees it. Parameter p is the
 * record. */
void alg_buffer_record_release(AlgBufferRecord *rec) {
    if (rec->callback != 0) {
        rec->callback(rec->buf);
    }
    mem_set_checked(rec->buf, 0, rec->size);
    rec->size = 0;
    lib_free(rec->buf);
}
