#include "common.h"
#include "names/net.h"

extern s32 dme_heap_free(s32 *);

/* Runs the object's optional cleanup callback, then releases the record. */
void media_codec_destroy(void *arg0) {
    void (*fp)(s32);
    if (arg0 != 0) {
        fp = *(void (**)(s32))((u8 *)arg0 + 0x24);
        if (fp != 0) {
            fp(*(s32 *)((u8 *)arg0 + 0x38));
        }
        dme_heap_free((s32 *)&arg0);
    }
}
