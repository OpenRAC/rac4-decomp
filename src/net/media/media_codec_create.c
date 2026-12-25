/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00178298. */
#include "common.h"
#include "names/net.h"

typedef struct {
    void *(*create)(void);
    void (*f4)(void *);
    void (*f8)(void *);
    s32 (*fC)(void *, void *, s32);
    s32 (*f10)(void *, void *, s32, s32);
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
    void (*f20)(void *);
    void (*f24)(void *);
    s32 (*f28)(void *, void *, s32);
    s32 (*f2C)(void *, void *, s32, s32);
    u8 pad30[8];
    void *context;
} Stream;

extern s32 dme_heap_calloc(void *out, unsigned long size);
extern u32 media_null_codec_create(void);
extern void func_01ED3278();
extern void func_01ED3A30(void);
extern void func_01ED3A38(void);
extern s32 func_01ED3A40(void);
extern s32 func_01ED3A48(void);
extern StreamOps *D_00167F44;
extern StreamOps *D_00167F48;
extern StreamOps *D_00167F4C;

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
            codec->f20 = (void (*)(void *))func_01ED3A38;
            codec->f24 = (void (*)(void *))func_01ED3A30;
            codec->f8 = 0;
            codec->fC = 0;
            codec->f10 = 0;
            codec->f14 = 0;
            codec->f18 = 0;
            codec->f1C = 0;
            codec->f28 = (s32 (*)(void *, void *, s32))func_01ED3A40;
            codec->f2C = (s32 (*)(void *, void *, s32, s32))func_01ED3A48;
            break;
        case 2:
            codec->f8 = 0x140;
            codec->fC = 0x21;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (D_00167F44 != 0) {
                codec->context = D_00167F44->create();
                codec->f20 = D_00167F44->f4;
                codec->f24 = D_00167F44->f8;
                codec->f28 = D_00167F44->fC;
                codec->f2C = D_00167F44->f10;
            }
            break;
        case 4:
            codec->f8 = 0x168;
            codec->fC = 7;
            codec->f10 = 0x168;
            codec->f14 = 0x168;
            codec->f18 = 0x168;
            codec->f1C = 0x168;
            if (D_00167F4C != 0) {
                codec->context = D_00167F4C->create();
                codec->f20 = D_00167F4C->f4;
                codec->f24 = D_00167F4C->f8;
                codec->f28 = D_00167F4C->fC;
                codec->f2C = D_00167F4C->f10;
            }
            break;
        case 3:
            codec->f8 = 0x140;
            codec->fC = 8;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (D_00167F48 != 0) {
                codec->context = D_00167F48->create();
                codec->f20 = D_00167F48->f4;
                codec->f24 = D_00167F48->f8;
                codec->f28 = D_00167F48->fC;
                codec->f2C = D_00167F48->f10;
            }
            break;
        }
    } else if (codec->mode == 2) {
        switch (codec->type) {
        case 0:
        case 1:
            codec->context = (void *)media_null_codec_create();
            codec->f20 = (void (*)(void *))func_01ED3A38;
            codec->f24 = (void (*)(void *))func_01ED3A30;
            codec->f8 = 0;
            codec->fC = 0;
            codec->f10 = 0;
            codec->f14 = 0;
            codec->f18 = 0;
            codec->f1C = 0;
            codec->f28 = (s32 (*)(void *, void *, s32))func_01ED3A40;
            codec->f2C = (s32 (*)(void *, void *, s32, s32))func_01ED3A48;
            break;
        case 2:
            codec->f8 = 0x140;
            codec->fC = 0x21;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (D_00167F44 != 0) {
                codec->context = D_00167F44->create();
                codec->f20 = D_00167F44->f4;
                codec->f24 = D_00167F44->f8;
                codec->f28 = D_00167F44->fC;
                codec->f2C = D_00167F44->f10;
            }
            break;
        case 4:
            codec->f8 = 0x168;
            codec->fC = 7;
            codec->f10 = 0x168;
            codec->f14 = 0x168;
            codec->f18 = 0x168;
            codec->f1C = 0x168;
            if (D_00167F4C != 0) {
                codec->context = D_00167F4C->create();
                codec->f20 = D_00167F4C->f4;
                codec->f24 = D_00167F4C->f8;
                codec->f28 = D_00167F4C->fC;
                codec->f2C = D_00167F4C->f10;
            }
            break;
        case 3:
            codec->f8 = 0x140;
            codec->fC = 8;
            codec->f10 = 0x140;
            codec->f14 = 0x140;
            codec->f18 = 0x140;
            codec->f1C = 0x140;
            if (D_00167F48 != 0) {
                codec->context = D_00167F48->create();
                codec->f20 = D_00167F48->f4;
                codec->f24 = D_00167F48->f8;
                codec->f28 = D_00167F48->fC;
                codec->f2C = D_00167F48->f10;
            }
            break;
        }
    } else {
        func_01ED3278(codec);
        codec = 0;
    }
    if (codec != 0 && codec->context == 0) {
        func_01ED3278(codec);
        codec = 0;
    }
    return codec;
}
