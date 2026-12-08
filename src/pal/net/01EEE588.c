/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"

typedef struct {
    s32 version;
    char label[0x44];
    s32 id;
} VersionedLabel;

typedef struct {
    u8 pad00[0x2C];
    s32 version;
    char label[0x44];
    s32 id;
} LabelRecord;

extern void *func_0011A370(void *, const void *, u32);
extern u32 func_0011AB04(const char *);
extern char D_0019C480[];

/* Import the label and check its version and extent. */
void func_01EEE588(LabelRecord *dst, const VersionedLabel *src)
{
    u32 count = 0x40;

    dst->version = src->version;
    if (dst->version == 1) {
        count = 0x14;
    } else {
        func_01F0C090(D_0019C480, 0x106);
    }
    func_0011A370(dst->label, src->label, count);
    if (dst->label[count] != 0)
        func_01F0C090(D_0019C480, 0x10C);
    if (func_0011AB04(dst->label) > 0x40)
        func_01F0C090(D_0019C480, 0x10D);

    dst->id = src->id;
}
