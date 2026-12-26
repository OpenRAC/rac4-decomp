/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 f0;
    u32 used;
    s32 data;
    s32 writing;
    s32 has_data;
    s32 file_offset;
} DownloadBuffer;

typedef struct {
    u8 pad00[0x8B88];
    u32 total_size;
    u32 received_size;
    u8 pad8B90[0x44];
    u8 f8BD4[1];
} NetDownload;

typedef struct {
    u8 *record;
    u8 *storage;
    s32 data;
    u32 size;
    s32 inProgress;
    u32 count;
    u32 end_offset;
} StorageWriteRequest;

typedef struct NetworkSink NetworkSink;
typedef struct {
    u8 pad00[0x30];
    void (*submit)(NetworkSink *, StorageWriteRequest *);
} NetworkSinkMethods;

struct NetworkSink {
    u8 pad00[0x10];
    const NetworkSinkMethods *methods;
};

extern char str_svdownload_manager_cpp[];
extern void assert_fail(char *, s32);
extern s32 web_get_host(void);

/* Package the pending subrecord and notify the submission sink. */
void net_download_write_buffer(NetDownload *owner, DownloadBuffer *record)
{
    StorageWriteRequest submission;
    NetworkSink *sink;

    if (record->has_data == 0)
        assert_fail(str_svdownload_manager_cpp, 0x296);
    if (record->writing != 0)
        assert_fail(str_svdownload_manager_cpp, 0x297);

    submission.record = (u8 *)owner + 4;
    submission.storage = owner->f8BD4;
    submission.data = record->data;
    submission.size = record->used;
    submission.inProgress = owner->received_size < owner->total_size;
    submission.end_offset = record->file_offset + record->used;
    submission.count = owner->total_size;
    sink = (NetworkSink *)web_get_host();
    sink->methods->submit(sink, &submission);

    record->has_data = 0;
    record->writing = 1;
}
