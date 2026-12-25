/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Type2 Type2;
typedef struct {
    u8 pad0[0x44];
    s32 (*f44)(Type2 *);
} Type4;
struct Type2 {
    u8 pad0[0xB0];
    Type4 *fB0;
};
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
} Type3;
typedef struct {
    u8 pad0[0x8B7C];
    s32 f8B7C;
    u8 pad8B80[0x40];
    u8 *f8BC0;
    u8 pad8BC4[0x10];
    s8 f8BD4[4];
} Type1;
extern Type3 web_element_context;
extern void *func_01EF33D4(s8 *arg0, u8 *arg1);
extern u32 func_01EED8A4__pal(s32, s32, s32);

/* Looks up the entry named by the object; when its query gives nothing, checks a default record, then queries again. */
s32 func_01F09218__pal(Type1 *download) {
    Type2 *entry;
    if (download->f8B7C == 0) {
        return 1;
    }
    entry = func_01EF33D4(download->f8BD4, download->f8BC0);
    if (entry == 0) {
        return 1;
    }
    if (entry->fB0->f44(entry) == 0) {
        Type3 t = web_element_context;
        func_01EED8A4__pal(t.f4, 0x11, 0x11);
    }
    return entry->fB0->f44(entry);
}
