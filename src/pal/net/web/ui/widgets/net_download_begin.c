/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

typedef struct {
    char pad0[0x8B84];
    s32 f8B84;
    s32 f8B88;
    s32 f8B8C;
    Type2 f8B90;
    Type2 f8BA8;
} Type1;

extern char str_svdownload_manager_cpp[];
extern void assert_fail(char *, s32);

static inline void func_01F097B0_reset(Type2 *p) {
    p->f4 = 0;
    p->fC = 0;
    p->f10 = 0;
    p->f14 = -1;
}

/* Stores two arguments, resets two sub-records, reports when the second argument is zero. */
s32 net_download_begin(Type1 *download, s32 a1, s32 a2, s32 status, s32 total_size) {
    download->f8B84 = status;
    download->f8B88 = total_size;
    download->f8B8C = 0;
    func_01F097B0_reset(&download->f8B90);
    func_01F097B0_reset(&download->f8BA8);
    if (total_size == 0) {
        assert_fail(str_svdownload_manager_cpp, 0x309);
    }
    return 1;
}
