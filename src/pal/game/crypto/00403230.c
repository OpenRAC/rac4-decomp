/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/game.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern void func_00403308(void *, s32, u32);
extern void lib_free(void *);

void func_00403230__pal(PalMethodBuffer *object)
{
    if (object->release != NULL) {
        object->release(object->data);
    }
    func_00403308(object->data, 0, object->length);
    object->length = 0;
    lib_free(object->data);
}
