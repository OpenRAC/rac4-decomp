#include "common.h"
#include "names/net.h"

// Returns the word at +0x10 of the object that the pointer at field refers to, or 0 if either pointer is null.
s32 net_field_get_size(void **field) {
    s32 r;
    void *p;

    r = 0;
    if (field != NULL) {
        p = *field;
        if (p != NULL) {
            r = *(s32 *)((u8 *)p + 0x10);
        }
    }
    return r;
}
