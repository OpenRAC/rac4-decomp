/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 bio_write(s32, char *, s32);

typedef struct {
    s32 f0;
    char *data;
} BufMem;

typedef struct {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[4];
    s32 rwstate;
    u8 pad1C[0x20];
    BufMem *init_buf;
    s32 init_num;
    s32 init_off;
} SslConnection;

/* Processes data and retains the remaining range if progress stops. */
s32 ssl23_write_bytes(SslConnection *arg0)
{
    s32 offset = arg0->init_off;
    s32 remaining = arg0->init_num;
    char *buf = arg0->init_buf->data;
    s32 result;
    do {
        arg0->rwstate = 2;
        result = bio_write(arg0->write_bio, buf + offset, remaining);
        if (result <= 0) {
            arg0->init_off = offset;
            arg0->init_num = remaining;
            return result;
        }
        arg0->rwstate = 1;
        if (result == remaining) {
            return offset + result;
        }
        remaining -= result;
        offset += result;
    } while (1);
}
