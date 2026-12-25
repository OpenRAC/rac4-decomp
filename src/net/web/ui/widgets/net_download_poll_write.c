/* cflags: @ee296 @eeas -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { u32 f0, f4; s32 f8, fC, f10, f14; } Part;
typedef struct {
    u8 pad0[0x8B7C];
    s32 f8B7C;
    u8 pad8B80[0x10];
    Part f8B90;
    Part f8BA8;
} Download;
typedef struct Device Device;
typedef struct { u8 pad0[0x34]; s32 (*f34)(Device *, s32); } DeviceCalls;
struct Device { u8 pad0[0x10]; DeviceCalls *f10; };

extern char D_0019E470[];
extern Device *func_01EEE45C(void);
extern void assert_fail(char *, s32);
extern void func_01F093F0(Download *, Part *);

static inline void reset(Part *p)
{
    p->f4 = 0;
    p->fC = 0;
    p->f10 = 0;
    p->f14 = -1;
}

static inline s32 is_full(Part *p)
{
    return p->f4 >= p->f0;
}

static inline s32 is_used(Part *p)
{
    return p->f4 != 0;
}

/* When the part being written is done, clears it and starts writing the other one if it is full or the download has ended. */
void net_download_poll_write(Download *download)
{
    Part *a = &download->f8B90;
    Part *b;
    Device *device;

    if (a->fC != 0) {
        b = &download->f8BA8;
        if (b->fC != 0) {
            assert_fail(D_0019E470, 0x2C2);
        }
        device = func_01EEE45C();
        if (device->f10->f34(device, download->f8B90.f8) == 0) {
            return;
        }
        reset(a);
        if (is_full(b) || (download->f8B7C == 3 && is_used(b))) {
            func_01F093F0(download, b);
        }
        return;
    }
    b = &download->f8BA8;
    if (b->fC != 0) {
        device = func_01EEE45C();
        if (device->f10->f34(device, download->f8BA8.f8) == 0) {
            return;
        }
        reset(b);
        if (is_full(a) || (download->f8B7C == 3 && is_used(a))) {
            func_01F093F0(download, a);
        }
        return;
    }
    if (download->f8B7C == 3) {
        s32 first = a->f10;
        s32 second = b->f10;
        if (first != 0) {
            if (second != 0) {
                assert_fail(D_0019E470, 0x2E3);
            }
            func_01F093F0(download, a);
            return;
        }
        if (second != 0) {
            func_01F093F0(download, b);
        }
    }
}
