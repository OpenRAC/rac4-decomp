/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 capacity, used; void *f8; s32 writing, f10, file_offset;
} DownloadBuffer;

typedef struct {
    void *vtbl;
    char pad4[0xB4];
    char sub[0x8B7C - 0xB8];
    s32 state;
    s32 f8B80;
    char pad8B84[0xC];
    DownloadBuffer entries[2];
    s32 f8BC0;
    char timer[4];
} NetDownload;

extern u8 net_download_vtable[];
extern u8 str_svdownload_manager_cpp[];
void http_connection_init(void *, s32, s32);
void timer_construct(void *, s32);
void assert_fail(void *, s32);
void net_download_set_state(void *, s32);

/* Constructs the object: clears its two entries, then gives each half of the item count. */
void net_download_construct(NetDownload *self, s32 a1, s32 a2, s32 a3, s32 t0, s32 x, s32 y, u32 n) {
    DownloadBuffer *e;
    s32 i;
    u32 half;

    self->vtbl = net_download_vtable;
    http_connection_init(self->sub, y, 2);
    e = self->entries;
    for (i = 1; i != -1; i--) {
        e->capacity = 0;
        e->used = 0;
        e->f8 = 0;
        e->writing = 0;
        e->f10 = 0;
        e->file_offset = -1;
        e++;
    }
    timer_construct(self->timer, 0);
    if (x == 0) {
        assert_fail(str_svdownload_manager_cpp, 0x5E);
    }
    self->f8BC0 = x;
    self->state = 0;
    net_download_set_state(self, 0);
    self->f8B80 = 0;
    if (n < 2) {
        assert_fail(str_svdownload_manager_cpp, 0x67);
    }
    half = n >> 1;
    if (half == 0) {
        assert_fail(str_svdownload_manager_cpp, 0x6A);
    }
    for (i = 0; i < 2; i++) {
        self->entries[i].f8 = 0;
        self->entries[i].capacity = half;
    }
}
