/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct ImageTag ImageTag;
struct ImageTag {
    char _p0[0x10];
    s32 selectable;
};

/* Returns 1 when the image tag is selectable, else 0. */
s32 image_tag_is_selectable(ImageTag *tag) {
    s32 result;

    result = 0;
    if (tag->selectable != 0) {
        result = (s32) tag != -0xBC;
    }
    return result;
}
