/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"

typedef struct { u8 bytes[12]; } EventBytes;
typedef union {
    EventBytes raw;
    s32 words[3];
} EventPayload;

typedef struct {
    s32 first, second;
    s32 field8, fieldC, field10;
    s32 reserved;
    void *context;
} Event;

typedef struct {
    void (*dispatch)(Event *);
    void *context;
} EventCallback;

extern EventCallback D_00168000__pal;
extern void *libc_memset(void *, s32, u32);

/* Forward type-one events with their three payload words in callback order. */
void func_01EA6188__pal(s32 first, s32 second, const EventBytes *bytes, u32 type)
{
    EventPayload payload;
    Event event;
    s32 source = second;

    if (type >= 2)
        return;
    if (type != 1)
        return;
    libc_memset(&event, 0, sizeof(event));
    payload.raw = *bytes;
    event.first = first;
    event.second = source;
    event.fieldC = payload.words[0];
    event.context = D_00168000__pal.context;
    event.field8 = payload.words[1];
    event.field10 = payload.words[2];
    D_00168000__pal.dispatch(&event);
}
