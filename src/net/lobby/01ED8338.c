/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 {
    char text[0x18];
} Type1;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Type2;

extern void libc_memset(void *, s32, s32);
extern s32 func_01ED78C8(s8 *a, s32 a1, void *b);
extern s32 func_01ED8278(void *, void *, s32);
extern s8 net_session_key[0x11];
extern s32 D_1BC948;
extern void *D_1BCB40;
extern Type2 D_1BD290;

/* resubmits the pending request using the saved record and callback */
void func_01ED8338(void) {
    union {
        Type1 header;
        s32 words[0xC];
    } request;
    Type2 *p;
    s32 pending;

    p = &D_1BD290;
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
    func_01ED8278(&request, D_1BCB40, D_1BC948);
}
