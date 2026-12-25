/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void func_00403308(void *, s32, s32);
extern void lib_free(void *);
s32 alg_call_init_if_unset(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);
typedef struct { void *buf; s32 size; void (*callback)(void *); } S;

/* Releases the buffer of a record (pointer, size, optional callback): runs the callback on the
 * buffer if there is one, wipes the buffer, sets the size to 0 and frees it. Parameter p is the
 * record. */
void func_00403230(S *rec) {
    if (rec->callback != 0) {
        rec->callback(rec->buf);
    }
    func_00403308(rec->buf, 0, rec->size);
    rec->size = 0;
    lib_free(rec->buf);
}
