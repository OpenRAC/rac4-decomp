/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DownloadBuffer DownloadBuffer;
struct DownloadBuffer {
    u32 capacity;
    u32 used;
    u8 *data;
    s32 writing;
    s32 has_data;
    s32 file_offset;
};
typedef struct ReceiveSpan ReceiveSpan;
struct ReceiveSpan {
    u8 *address;
    s32 size;
    DownloadBuffer *buffer;
};
extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_svdownload_manager_cpp[];

/* Hands out the free space of the buffer to receive into next through `span`. Returns 0 when
   neither buffer can take data. */
s32 net_download_get_buffer(u8 *download, s32 a1, ReceiveSpan *span) {
    DownloadBuffer *buffer;
    s32 found;
    DownloadBuffer *e0;
    DownloadBuffer *e1;
    DownloadBuffer *e2;
    DownloadBuffer *e3;
    u32 t;
    s32 used;
    s32 ge;

    buffer = NULL;
    found = 0;
    e0 = (DownloadBuffer *)(download + 0x8B90);
    if (e0->writing == 0 && (e1 = (DownloadBuffer *)(download + 0x8BA8), e1->writing == 0)) {
        t = e1->used;
        if (e0->used == 0) {
            buffer = t == 0 ? e0 : e1;
        } else if (t == 0) {
            buffer = e0;
        } else {
            assert_fail((char *)str_svdownload_manager_cpp, 0x356);
        }
    } else if (*(s32 *)(download + 0x8B9C) != 0 && (e2 = (DownloadBuffer *)(download + 0x8BA8), ge = e2->used >= e2->capacity, ge == 0)) {
        buffer = e2;
    } else if (*(s32 *)(download + 0x8BB4) != 0) {
        e3 = (DownloadBuffer *)(download + 0x8B90);
        if (e3->used < e3->capacity) {
            buffer = e3;
        }
    }
    if (buffer != NULL) {
        if (buffer->data == 0) {
            assert_fail((char *)str_svdownload_manager_cpp, 0x368);
        }
        used = buffer->used;
        found = 1;
        span->buffer = buffer;
        span->size = buffer->capacity - used;
        span->address = buffer->data + used;
        buffer->has_data = found;
        if (buffer->used == 0) {
            buffer->file_offset = *(s32 *)(download + 0x8B8C);
        }
    }
    return found;
}
