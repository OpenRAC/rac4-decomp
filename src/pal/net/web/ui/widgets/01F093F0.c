/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

typedef struct {
    u8 pad00[0x8B88];
    u32 f8B88;
    u32 f8B8C;
    u8 pad8B90[0x44];
    u8 f8BD4[1];
} Type1;

typedef struct {
    u8 *record;
    u8 *storage;
    s32 f8;
    u32 fC;
    s32 inProgress;
    u32 count;
    u32 f18;
} NetworkSubmission;

typedef struct NetworkSink NetworkSink;
typedef struct {
    u8 pad00[0x30];
    void (*submit)(NetworkSink *, NetworkSubmission *);
} NetworkSinkMethods;

struct NetworkSink {
    u8 pad00[0x10];
    const NetworkSinkMethods *methods;
};

extern char D_0019E4F0[];
extern void assert_fail(char *, s32);
extern s32 func_01EEE45C(void);

/* Package the pending subrecord and notify the submission sink. */
void func_01F093F0__pal(Type1 *owner, Type2 *record)
{
    NetworkSubmission submission;
    NetworkSink *sink;

    if (record->f10 == 0)
        assert_fail(D_0019E4F0, 0x296);
    if (record->fC != 0)
        assert_fail(D_0019E4F0, 0x297);

    submission.record = (u8 *)owner + 4;
    submission.storage = owner->f8BD4;
    submission.f8 = record->f8;
    submission.fC = record->f4;
    submission.inProgress = owner->f8B8C < owner->f8B88;
    submission.f18 = record->f14 + record->f4;
    submission.count = owner->f8B88;
    sink = (NetworkSink *)func_01EEE45C();
    sink->methods->submit(sink, &submission);

    record->f10 = 0;
    record->fC = 1;
}
