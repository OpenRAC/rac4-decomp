/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
typedef struct { s32 f0, used, f8, writing, has_data, file_offset; } DownloadBuffer;
typedef struct {
    u8 pad[0x8B84];
    s32 status;
    s32 total_size;
    s32 received_size;
    DownloadBuffer first_buffer;
    DownloadBuffer second_buffer;
} NetDownload;
static inline void reset(DownloadBuffer *p) {
    p->used = 0;
    p->writing = 0;
    p->has_data = 0;
    p->file_offset = -1;
}
/* Resets the download: status 500, no total or received bytes, and both buffers empty. */
void net_download_reset(NetDownload *download) {
    download->total_size = 0;
    download->status = 500;
    download->received_size = 0;
    reset(&download->first_buffer);
    reset(&download->second_buffer);
}
