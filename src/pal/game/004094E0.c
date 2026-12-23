/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "menu_record_memory.h"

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

extern void func_00410478(BufferRecord *record);
extern void func_00403308(void *buffer, s32 fill, u32 length);

void func_004094E0__pal(RecordStorage *storage)
{
    func_00410478(&storage->records[0]);
    func_00410478(&storage->records[1]);
    if (storage->buffer != NULL) {
        func_00403308(storage->buffer, 0, storage->length);
        func_00403440(storage->buffer);
    }
}
