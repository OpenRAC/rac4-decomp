/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    void *f0;
    char _p4[0x4];
    s32 f8;
    char _pC[0xC];
    s32 f18;
    s32 f1C;
};

s32 assert_fail(void *, s32);
s32 func_01F0C4EC(void *);
extern s32 D_00171170[];
extern s32 http_memory_sink_file_name[];

/* Constructs a memory buffer for a download, using heap `heap` and default capacity `default_capacity`. */
void func_01F0C410(Type1 *sink, s32 heap, s32 default_capacity) {
    sink->f1C = default_capacity;
    sink->f0 = D_00171170;
    if (heap == 0) {
        assert_fail(http_memory_sink_file_name, 0x61);
    }
    sink->f18 = heap;
    sink->f8 = 0;
    func_01F0C4EC(sink);
}
