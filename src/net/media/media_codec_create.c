/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00178298. */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    void *(*create)(void);
    void (*reset)(void *);
    void (*destroy)(void *);
    s32 (*encode)(void *, void *, s32);
    s32 (*decode)(void *, void *, s32, s32);
} StreamOps;

typedef struct {
    s32 type;
    s32 mode;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    void (*reset)(void *);
    void (*destroy)(void *);
    s32 (*encode)(void *, void *, s32);
    s32 (*decode)(void *, void *, s32, s32);
    u8 pad30[8];
    void *context;
} Stream;

extern s32 dme_heap_calloc(void *out, unsigned long size);
extern u32 media_null_codec_create(void);
extern void media_codec_destroy();
extern void media_null_codec_destroy(void);
extern void media_null_codec_reset(void);
extern s32 media_null_codec_encode(void);
extern s32 media_null_codec_decode(void);
extern StreamOps *media_codec_type2_api;
extern StreamOps *media_codec_type3_api;
extern StreamOps *media_codec_type4_api;

/* Creates a media codec of the given type (0 and 1 copy data unchanged, 2 to 4 use registered
   codec tables) in mode 1 or 2, probably encode and decode. Returns NULL on failure. */
void *media_codec_create(s32 type, s32 mode) {
    Stream *codec;

    codec = 0;
    dme_heap_calloc(&codec, 0xA1C);
    if (codec == 0) {
        return 0;
    }
    codec->type = type;
    codec->mode = mode;
    if (codec->mode == 1) {
        switch (codec->type) {
        case 0:
        case 1:
            codec->context = (void *)media_null_codec_create();
            codec->reset = (void (*)(void *))media_null_codec_reset;
            codec->destroy = (void (*)(void *))media_null_codec_destroy;
            codec->f8 = 0;
            codec->fC = 0;
            codec->f10 = 0;
            codec->f14 = 0;
            codec->f18 = 0;
            codec->f1C = 0;
            codec->encode = (s32 (*)(void *, void *, s32))media_null_codec_encode;
            codec->decode = (s32 (*)(void *, void *, s32, s32))media_null_codec_decode;
            break;
        case 2:
            codec->f8 = 0x140;
            codec->fC = 0x21;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (media_codec_type2_api != 0) {
                codec->context = media_codec_type2_api->create();
                codec->reset = media_codec_type2_api->reset;
                codec->destroy = media_codec_type2_api->destroy;
                codec->encode = media_codec_type2_api->encode;
                codec->decode = media_codec_type2_api->decode;
            }
            break;
        case 4:
            codec->f8 = 0x168;
            codec->fC = 7;
            codec->f10 = 0x168;
            codec->f14 = 0x168;
            codec->f18 = 0x168;
            codec->f1C = 0x168;
            if (media_codec_type4_api != 0) {
                codec->context = media_codec_type4_api->create();
                codec->reset = media_codec_type4_api->reset;
                codec->destroy = media_codec_type4_api->destroy;
                codec->encode = media_codec_type4_api->encode;
                codec->decode = media_codec_type4_api->decode;
            }
            break;
        case 3:
            codec->f8 = 0x140;
            codec->fC = 8;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (media_codec_type3_api != 0) {
                codec->context = media_codec_type3_api->create();
                codec->reset = media_codec_type3_api->reset;
                codec->destroy = media_codec_type3_api->destroy;
                codec->encode = media_codec_type3_api->encode;
                codec->decode = media_codec_type3_api->decode;
            }
            break;
        }
    } else if (codec->mode == 2) {
        switch (codec->type) {
        case 0:
        case 1:
            codec->context = (void *)media_null_codec_create();
            codec->reset = (void (*)(void *))media_null_codec_reset;
            codec->destroy = (void (*)(void *))media_null_codec_destroy;
            codec->f8 = 0;
            codec->fC = 0;
            codec->f10 = 0;
            codec->f14 = 0;
            codec->f18 = 0;
            codec->f1C = 0;
            codec->encode = (s32 (*)(void *, void *, s32))media_null_codec_encode;
            codec->decode = (s32 (*)(void *, void *, s32, s32))media_null_codec_decode;
            break;
        case 2:
            codec->f8 = 0x140;
            codec->fC = 0x21;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (media_codec_type2_api != 0) {
                codec->context = media_codec_type2_api->create();
                codec->reset = media_codec_type2_api->reset;
                codec->destroy = media_codec_type2_api->destroy;
                codec->encode = media_codec_type2_api->encode;
                codec->decode = media_codec_type2_api->decode;
            }
            break;
        case 4:
            codec->f8 = 0x168;
            codec->fC = 7;
            codec->f10 = 0x168;
            codec->f14 = 0x168;
            codec->f18 = 0x168;
            codec->f1C = 0x168;
            if (media_codec_type4_api != 0) {
                codec->context = media_codec_type4_api->create();
                codec->reset = media_codec_type4_api->reset;
                codec->destroy = media_codec_type4_api->destroy;
                codec->encode = media_codec_type4_api->encode;
                codec->decode = media_codec_type4_api->decode;
            }
            break;
        case 3:
            codec->f8 = 0x140;
            codec->fC = 8;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (media_codec_type3_api != 0) {
                codec->context = media_codec_type3_api->create();
                codec->reset = media_codec_type3_api->reset;
                codec->destroy = media_codec_type3_api->destroy;
                codec->encode = media_codec_type3_api->encode;
                codec->decode = media_codec_type3_api->decode;
            }
            break;
        }
    } else {
        media_codec_destroy(codec);
        codec = 0;
    }
    if (codec != 0 && codec->context == 0) {
        media_codec_destroy(codec);
        codec = 0;
    }
    return codec;
}
