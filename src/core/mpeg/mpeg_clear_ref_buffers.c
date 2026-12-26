/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad[0x28];
    s32 has_picture;
} FrameBuffer;

typedef struct {
    u8 pad[0x1C8];
    FrameBuffer *a;
    FrameBuffer *b;
    u8 pad1[8];
    FrameBuffer *c;
    FrameBuffer *d;
    u8 pad2[8];
    FrameBuffer *e;
} Inner;
typedef struct {
    u8 pad[0x40];
    u8 *in;
} Mpeg;

/* Marks the six reference frame descriptors as holding no picture. Returns 1. */
s32 mpeg_clear_ref_buffers(Mpeg *mpeg) {
    u8 *decoder = mpeg->in;

    if (*(FrameBuffer **)(decoder + 0x1C8)) {
        (*(FrameBuffer **)(decoder + 0x1C8))->has_picture = 0;
    }
    if (*(FrameBuffer **)(decoder + 0x1D8)) {
        (*(FrameBuffer **)(decoder + 0x1D8))->has_picture = 0;
    }
    if (*(FrameBuffer **)(decoder + 0x1E8)) {
        (*(FrameBuffer **)(decoder + 0x1E8))->has_picture = 0;
    }
    if (*(FrameBuffer **)(decoder + 0x1CC)) {
        (*(FrameBuffer **)(decoder + 0x1CC))->has_picture = 0;
    }
    if (*(FrameBuffer **)(decoder + 0x1DC)) {
        (*(FrameBuffer **)(decoder + 0x1DC))->has_picture = 0;
    }
    if (*(FrameBuffer **)(decoder + 0x1EC)) {
        (*(FrameBuffer **)(decoder + 0x1EC))->has_picture = 0;
    }
    return 1;
}
