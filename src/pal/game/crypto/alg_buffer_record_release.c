/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/game.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern void mem_set_checked(void *, s32, u32);
extern void lib_free(void *);

void alg_buffer_record_release(PalMethodBuffer *object)
{
    if (object->release != NULL) {
        object->release(object->data);
    }
    mem_set_checked(object->data, 0, object->length);
    object->length = 0;
    lib_free(object->data);
}
