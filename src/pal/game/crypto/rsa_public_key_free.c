/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "menu_record_memory.h"
#include "names/pal/game.h"

typedef struct {
    s32 f0, f4;
    void *f8;
} BufferRecord;

typedef struct RecordStorage {
    u32 length;
    void *buffer;
    u32 pad08;
    BufferRecord records[2];
} RecordStorage;

extern void bigint_free(BufferRecord *record);
extern void mem_set_checked(void *buffer, s32 fill, u32 length);

void rsa_public_key_free(RecordStorage *storage)
{
    bigint_free(&storage->records[0]);
    bigint_free(&storage->records[1]);
    if (storage->buffer != NULL) {
        mem_set_checked(storage->buffer, 0, storage->length);
        lib_free(storage->buffer);
    }
}
