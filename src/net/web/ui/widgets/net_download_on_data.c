/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 capacity;
    u32 used;
    u32 data;
    u32 writing;
    u32 f10;
    u32 f14;
} DownloadBuffer;

typedef struct {
    u8 pad00[0x8B8C];
    u32 received_size;
    DownloadBuffer first_buffer;
    DownloadBuffer second_buffer;
} NetDownload;

extern char str_svdownload_manager_cpp[];
extern void assert_fail(char *, s32);
extern void net_download_write_buffer(NetDownload *, DownloadBuffer *);

static inline s32 buf_full(DownloadBuffer *b)
{
    return b->used >= b->capacity;
}

/* Records `length` more bytes received into buffer `buffer` at address `data_address`, and writes the buffer out
   once it is full and no write is running. */
void net_download_on_data(NetDownload *download, s32 a1, DownloadBuffer *buffer, u32 data_address, u32 length)
{
    if (buffer != &download->first_buffer && buffer != &download->second_buffer) {
        assert_fail(str_svdownload_manager_cpp, 0x322);
    }
    if (data_address != buffer->data + buffer->used) {
        assert_fail(str_svdownload_manager_cpp, 0x323);
    }
    download->received_size += length;
    buffer->used += length;
    if (buffer->capacity < buffer->used) {
        assert_fail(str_svdownload_manager_cpp, 0x329);
    }
    if (buf_full(buffer) && download->first_buffer.writing == 0 && download->second_buffer.writing == 0) {
        net_download_write_buffer(download, buffer);
    }
}
