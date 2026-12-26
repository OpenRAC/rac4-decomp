/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 a; s32 _4; s32 b; char _pC[0xC]; } DownloadBuffer;
typedef struct {
    void *vt;
    char _p4[0xB4];
    char connection[0x8B90 - 0xB8];
    DownloadBuffer slots[2];
    char _p8BC0[4];
    char timer[4];
} NetDownload;
extern char net_download_vtable[];
extern void net_download_release(NetDownload *);
extern s32 web_get_heap(void);
extern void heap_free(s32, s32);
extern void timer_delete(void *, s32);
extern void http_connection_destroy(void *, s32);
extern void web_download_manager_free(NetDownload *);

/* Destructor: releases both entries and the other members and frees the object when bit 0 of
   flags is set. */
void net_download_destruct(NetDownload *self, u32 flags) {
    s32 i;
    self->vt = net_download_vtable;
    net_download_release(self);
    for (i = 0; i < 2; i++) {
        if (self->slots[i].b != 0) {
            heap_free(web_get_heap(), self->slots[i].b);
            self->slots[i].b = 0;
            self->slots[i].a = 0;
        }
    }
    timer_delete(self->timer, 2);
    http_connection_destroy(self->connection, 2);
    if (flags & 1) {
        web_download_manager_free(self);
    }
}
