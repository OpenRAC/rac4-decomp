/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef void *(*AllocFn)(s32);
typedef struct { s32 f0; char _p4[0x2C]; s32 f30; char _p34[0xC]; AllocFn f40; s32 f44; s32 f48; char _p4C[0x3C8]; s32 f414; s32 f418; void *f41C; void *f420; char _p424[0x800]; } Obj;
extern s32 D_0016A930;
extern AllocFn D_0016A934;
extern s32 D_0016A938;
extern s32 D_0016A93C;
extern s32 D_0016A940;
extern s32 D_0016A944;
extern char D_00199F28[];
extern char D_00199FA8[];
extern void libc_assert_fail(void *, s32, void *);
extern void *libc_memset(void *, s32, u32);
/* Allocates and clears a secure link with its two buffers and stores it through out. Returns 0,
   or -4 if out of memory. */
s32 ssl_link_create(Obj **out) {
    Obj *link;
    if (D_0016A934 == 0) {
        libc_assert_fail(D_00199F28, 0xFA, D_00199FA8);
    }
    link = D_0016A934(sizeof(Obj));
    *out = link;
    if (link == 0) {
        return -4;
    }
    libc_memset(link, 0, sizeof(Obj));
    link->f40 = D_0016A934;
    link->f44 = D_0016A938;
    link->f48 = D_0016A93C;
    link->f0 = 1;
    link->f414 = D_0016A940;
    link->f418 = D_0016A944;
    D_0016A930++;
    link->f41C = D_0016A934(D_0016A940);
    link->f420 = D_0016A934(D_0016A944);
    link->f30 = 0;
    return 0;
}
