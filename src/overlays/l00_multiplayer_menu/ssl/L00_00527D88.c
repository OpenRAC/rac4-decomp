/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct Sub {
    u8 pad[0x184];
    s32 f184;
    void *f188;
} Sub;
typedef struct Obj {
    u8 pad[0x54];
    void *f54;
} Obj;

extern void *libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);

/* frees the buffer held by the object's sub-struct and clears its fields */
void func_L00_00527D88(Obj *arg0) {
    Sub *p = arg0->f54;
    if (p->f188 != 0) {
        libc_memset(p->f188, 0, p->f184);
        func_004FAD28(((Sub *)arg0->f54)->f188);
        ((Sub *)arg0->f54)->f188 = 0;
    }
    ((Sub *)arg0->f54)->f184 = 0;
}
