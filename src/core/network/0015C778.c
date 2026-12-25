#include "common.h"
#include "names/core.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void *libc_memset(void *, s32, s32);

typedef struct {
    s32 w[5];
    u8 *f14;
    s32 f18;
} S3;

typedef struct {
    s32 f0;
    S3 h;
    u8 buf[0x400];
} S2;

extern void func_0015C828(S2 *);

/* Copies a request record and up to 0x400 bytes of its payload into a local buffer and submits
   it through func_0015C828. */
void func_0015C778(S3 *record) {
    S2 message;
    u32 length;

    libc_memset(&message, 0, 0x420);
    length = 0x400;
    if (*(u16 *)((u8 *)record + 0x12) < 0x401) {
        length = *(u16 *)((u8 *)record + 0x12);
    }
    libc_memcpy(message.buf, record->f14, length);
    message.h = *record;
    message.h.f14 = message.buf;
    func_0015C828(&message);
}
