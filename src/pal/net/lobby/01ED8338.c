/* cflags: @ee296 -O2 -G0 */
#include "net_request.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void *libc_memset(void *, s32, u32);

/* Resubmits the pending request using the saved record and callback. */
void func_01ED8338__pal(void)
{
    union {
        RequestHeader header;
        s32 words[0xC];
    } request;
    RequestRecord *p;
    s32 pending;

    p = &D_001BD290;
    if (p->f10 == 0) {
        return;
    }
    libc_memset(&request, 0, 0x30);
    func_01ED78C8(net_session_key, 0x8E, &request.header);
    pending = p->f10;
    request.words[11] = pending;
    request.words[6] = p->f0;
    request.words[7] = p->f4;
    request.words[8] = p->f8;
    request.words[9] = p->fC;
    request.words[10] = p->f14;
    p->f18 = 1;
    func_01ED8278((u8 *)&request, D_001BCB40, D_001BC948);
}
