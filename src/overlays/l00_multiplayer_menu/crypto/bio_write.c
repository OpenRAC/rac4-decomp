/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Bio Bio;
typedef struct BioMethod {
    s32 pad0;
    s32 pad4;
    s32 (*fn)(Bio *, s32, s32);
} BioMethod;
struct Bio {
    BioMethod *vt;
    s64 (*cb)();
    s32 pad8;
    s32 is_initialized;
    s32 pad10;
    s32 flags;
    s32 pad18[5];
    s32 unk2C;
    s32 pad30[2];
    s64 bytes_written;
};

void ERR_put_error(s32, s32, s32, s32, s32);
s64 bio_ctrl(Bio *, s32, s32, s32);

/* Writes len bytes through the stream's method, with the callback run before and after, and adds
   the count to the written total. Returns the method result, or -2 if the stream cannot write. */
s32 bio_write(Bio *bio, s32 data, s32 len) {
    s64 (*callback)();
    s32 ret;

    if (bio == NULL) {
        return 0;
    }
    callback = bio->cb;
    if (bio->vt == NULL || bio->vt->fn == NULL) {
        ERR_put_error(0x20, 0x6A, 0x6F, 0, 0);
        return -2;
    }
    if (callback != NULL) {
        ret = callback(bio, 3, data, len, 0, 1);
        if (ret <= 0) {
            return ret;
        }
    }
    if (bio->is_initialized == 0) {
        ERR_put_error(0x20, 0x6A, 0x6E, 0, 0);
        return -2;
    }
    ret = bio->vt->fn(bio, data, len);
    if (ret > 0) {
        bio->bytes_written += ret;
    }
    if (bio->flags & 0x10) {
        ret = bio_ctrl(bio, 0xB, 0, 0);
        if (ret <= 0) {
            return ret;
        }
    }
    if (bio->unk2C <= 0) {
        ERR_put_error(0x20, 0x6A, 0x2A, 0, 0);
        return 0;
    }
    if (callback != NULL) {
        ret = callback(bio, 0x83, data, len, 0, ret);
    }
    return ret;
}
