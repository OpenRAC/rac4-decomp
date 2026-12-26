/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 capacity;
    u32 used;
    s32 data;
    s32 writing;
    s32 f10;
    s32 f14;
} DownloadBuffer;

typedef struct {
    char pad0[0x8B84];
    s32 f8B84;
    s32 f8B88;
    s32 f8B8C;
    DownloadBuffer f8B90;
    DownloadBuffer f8BA8;
} Type1;

extern char str_svdownload_manager_cpp[];
extern void assert_fail(char *, s32);
extern void net_download_write_buffer(Type1 *, DownloadBuffer *);

/* Commits t0 bytes written at a3 to one of the two sub-records, flushing it when it is full and both are idle. */
void net_download_on_data(Type1 *a0, s32 a1, DownloadBuffer *a2, s32 a3, s32 t0) {
    s32 ge;

    if (a2 != &a0->f8B90 && a2 != &a0->f8BA8) {
        assert_fail(str_svdownload_manager_cpp, 0x322);
    }
    if (a3 != a2->data + a2->used) {
        assert_fail(str_svdownload_manager_cpp, 0x323);
    }
    a0->f8B8C += t0;
    a2->used += t0;
    if (a2->capacity < a2->used) {
        assert_fail(str_svdownload_manager_cpp, 0x329);
    }
    ge = a2->used >= a2->capacity;
    if (ge != 0 && a0->f8B90.writing == 0 && a0->f8BA8.writing == 0) {
        net_download_write_buffer(a0, a2);
    }
}
