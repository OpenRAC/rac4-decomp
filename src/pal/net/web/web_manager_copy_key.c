/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

extern void *libc_memcpy(void *, const void *, u32);
extern u32 libc_strlen(const char *);
extern char str_svbrowser_cpp[];

/* Import the label and check its version and extent. */
void web_manager_copy_key(LabelRecord *dst, const VersionedLabel *src)
{
    u32 count = 0x40;

    dst->version = src->version;
    if (dst->version == 1) {
        count = 0x14;
    } else {
        assert_fail(str_svbrowser_cpp, 0x106);
    }
    libc_memcpy(dst->label, src->label, count);
    if (dst->label[count] != 0)
        assert_fail(str_svbrowser_cpp, 0x10C);
    if (libc_strlen(dst->label) > 0x40)
        assert_fail(str_svbrowser_cpp, 0x10D);

    dst->id = src->id;
}
