/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct StaticImageTag StaticImageTag;
struct StaticImageTag {
    char _p0[0x10];
    s32 selectable;
};

/* Returns 1 when the static image tag is selectable, else 0. */
s32 static_image_tag_is_selectable(StaticImageTag *tag) {
    s32 result;

    result = 0;
    if (tag->selectable != 0) {
        result = (s32) tag != -0xB4;
    }
    return result;
}
