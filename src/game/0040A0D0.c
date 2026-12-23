/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *buf;
    s32 size;
    void (*callback)(void *);
} Buffer;
typedef struct {
    u8 pad0[0x20];
    Buffer buffer;
} Record;
extern void func_00403230(Buffer *);

/* Wipe and free the buffer of record. */
void func_0040A0D0(Record *record) {
    func_00403230(&record->buffer);
}
