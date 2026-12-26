/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    void *buf;
    s32 size;
    void (*callback)(void *);
} Buffer;
typedef struct {
    u8 pad0[0x20];
    Buffer buffer;
} Record;
extern void alg_buffer_record_release(Buffer *);

/* Wipe and free the buffer of record. */
void rsa_object_release_buffer(Record *record) {
    alg_buffer_record_release(&record->buffer);
}
