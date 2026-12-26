/* cflags: @ee296 @eeas -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 capacity, used; s32 data, writing, has_data, file_offset; } DownloadBuffer;
typedef struct {
    u8 pad0[0x8B7C];
    s32 state;
    u8 pad8B80[0x10];
    DownloadBuffer first_buffer;
    DownloadBuffer second_buffer;
} NetDownload;
typedef struct StorageDevice StorageDevice;
typedef struct { u8 pad0[0x34]; s32 (*is_write_done)(StorageDevice *, s32); } StorageDeviceVtable;
struct StorageDevice { u8 pad0[0x10]; StorageDeviceVtable *vtable; };

extern char str_svdownload_manager_cpp[];
extern StorageDevice *web_get_host(void);
extern void assert_fail(char *, s32);
extern void net_download_write_buffer(NetDownload *, DownloadBuffer *);

static inline void reset(DownloadBuffer *p)
{
    p->used = 0;
    p->writing = 0;
    p->has_data = 0;
    p->file_offset = -1;
}

static inline s32 is_full(DownloadBuffer *p)
{
    return p->used >= p->capacity;
}

static inline s32 is_used(DownloadBuffer *p)
{
    return p->used != 0;
}

/* When the part being written is done, clears it and starts writing the other one if it is full or the download has ended. */
void net_download_poll_write(NetDownload *download)
{
    DownloadBuffer *a = &download->first_buffer;
    DownloadBuffer *b;
    StorageDevice *device;

    if (a->writing != 0) {
        b = &download->second_buffer;
        if (b->writing != 0) {
            assert_fail(str_svdownload_manager_cpp, 0x2C2);
        }
        device = web_get_host();
        if (device->vtable->is_write_done(device, download->first_buffer.data) == 0) {
            return;
        }
        reset(a);
        if (is_full(b) || (download->state == 3 && is_used(b))) {
            net_download_write_buffer(download, b);
        }
        return;
    }
    b = &download->second_buffer;
    if (b->writing != 0) {
        device = web_get_host();
        if (device->vtable->is_write_done(device, download->second_buffer.data) == 0) {
            return;
        }
        reset(b);
        if (is_full(a) || (download->state == 3 && is_used(a))) {
            net_download_write_buffer(download, a);
        }
        return;
    }
    if (download->state == 3) {
        s32 first = a->has_data;
        s32 second = b->has_data;
        if (first != 0) {
            if (second != 0) {
                assert_fail(str_svdownload_manager_cpp, 0x2E3);
            }
            net_download_write_buffer(download, a);
            return;
        }
        if (second != 0) {
            net_download_write_buffer(download, b);
        }
    }
}
