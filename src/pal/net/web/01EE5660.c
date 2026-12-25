/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/pal/core.h"

typedef struct Obj Obj;
typedef struct Sub Sub;

typedef struct {
    u8 pad0[0x2C];
    void (*f2C)(Sub *, s32, s32, void *);
    void (*f30)(Sub *, u8 *, u32, s32 *, s32 *);
} SubOps;
struct Sub { u8 pad0[8]; SubOps *ops; };

typedef struct {
    u8 pad0[0x5C];
    s32 (*f5C)(Obj *, u8 *, s32, s32 *, s32 *, s32 *);
} ObjOps;
struct Obj {
    ObjOps *ops;
    u8 pad04[0x1C];
    Sub *sub;
    u8 pad24[0x8AA4];
    s32 state;
};

extern void *libc_memset(void *, s32, u32);
extern void func_01EEBEA4__pal(Obj *, s32);
extern void func_01EED528(s32);

/* Poll the sub-object and pass any completed result back to it. */
void func_01EE5660__pal(Obj *o)
{
    struct {
        s32 status;
        s32 pad04;
        s32 out[2];
        u8 data[0x8000];
        s32 result, size, length, flags;
    } work;

    work.status = 0;
    libc_memset(work.data, 0, sizeof(work.data));
    work.size = 0;
    work.flags = 0;
    if (o->state == 32)
        return;

    o->sub->ops->f30(o->sub, work.data, sizeof(work.data), &work.size, &work.flags);
    if (work.size <= 0)
        return;
    if (o->ops->f5C(o, work.data, work.size, &work.result, &work.length, &work.status)) {
        func_01EEBEA4__pal(o, 9);
        if (work.length > 0)
            o->sub->ops->f2C(o->sub, work.result, work.length, work.out);
        libc_memset(work.data, 0, sizeof(work.data));
        work.size = 0;
    } else if (work.status == 11) {
        func_01EED528(37);
        func_01EEBEA4__pal(o, 1);
    }
}
