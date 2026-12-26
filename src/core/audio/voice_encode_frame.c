/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void voice_begin_mode_three(void *arg0);
extern void voice_end_mode_three(void *arg0);
extern void voice_quantize_frame(struct Type1 *arg0, struct Type0 *arg1, struct Type2 *arg2);
extern void voice_pack_frame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5);
extern void voice_analyze_frame(s32 arg0, s32 arg1, void *arg2);
extern s32 voice_vu_mode[];

/* Checks the encoder and the frame request, analyzes one frame, quantizes it and packs its bits;
   returns 0 or an error code. */
s32 voice_encode_frame(u8 *encoder, u8 *request) {
    u8 frame[0x50];
    u8 codes[0x50];

    if (request == NULL) {
        return 0x181A;
    }
    if (*(s32 *)(request + 0x8) == 0) {
        return 0x17F2;
    }
    if (*(s32 *)(request + 0x0) == 0) {
        return 0x17ED;
    }
    if (!(*(u16 *)(request + 0xE) < *(u16 *)(request + 0xC))) {
        return 0x1801;
    }
    if (!(*(u16 *)(request + 0x12) < *(u16 *)(request + 0xC))) {
        return 0x1806;
    }
    if (!(*(u8 *)(request + 0x10) < 8U)) {
        return 0x17F7;
    }
    if (!(*(u8 *)(request + 0x14) < 8U)) {
        return 0x17FC;
    }
    if (encoder == NULL) {
        return 0x17D4;
    }
    if (*(s64 *)encoder != 0xFACE) {
        return 0x17D4;
    }
    if (encoder[0x18] != 0xA) {
        return 0x17DE;
    }
    if (voice_vu_mode[0] == 3) {
        voice_begin_mode_three(encoder);
    }
    voice_analyze_frame(*(s32 *)(request + 0x0), *(s32 *)(encoder + 0x1C), frame);
    voice_quantize_frame((struct Type1 *)codes, (struct Type0 *)*(s32 *)(encoder + 0x1C), (struct Type2 *)frame);
    voice_pack_frame(codes, *(s32 *)(request + 0x8), (s32)(request + 0x12), (s32)(request + 0x14), *(u16 *)(request + 0xC), 0);
    if (voice_vu_mode[0] == 3) {
        voice_end_mode_three(encoder);
    }
    return 0;
}
