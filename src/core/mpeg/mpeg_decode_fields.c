/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct MpegPicture {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ long pts;
    /* 0x20 */ long dts;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 codingType;
    /* 0x30 */ s32 structure;
    /* 0x34 */ s32 progressive;
    /* 0x38 */ s32 progressiveFrame;
    /* 0x3C */ s32 topFirst;
    /* 0x40 */ s32 repeatFirst;
    /* 0x44 */ s32 displayX0;
    /* 0x48 */ s32 displayX1;
    /* 0x4C */ s32 displayX2;
    /* 0x50 */ s32 displayY0;
    /* 0x54 */ s32 displayY1;
    /* 0x58 */ s32 displayY2;
    /* 0x5C */ s32 width;
    /* 0x60 */ s32 height;
} MpegPicture;
typedef struct MpegReferences {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ s32 iCount;
    /* 0x0B8 */ s32 pCount;
    /* 0x0BC */ u8 pad1[0xFC - 0xBC];
    /* 0x0FC */ s32 resetReferences;
    /* 0x100 */ u8 pad2[0x14C - 0x100];
    /* 0x14C */ s32 progressiveSequence;
    /* 0x150 */ u8 pad3[0x158 - 0x150];
    /* 0x158 */ s32 displayWidth;
    /* 0x15C */ s32 displayHeight;
    /* 0x160 */ s32 pictureType;
    /* 0x164 */ u8 pad4[0x184 - 0x164];
    /* 0x184 */ s32 pictureStructure;
    /* 0x188 */ s32 topFieldFirst;
    /* 0x18C */ u8 pad5[0x194 - 0x18C];
    /* 0x194 */ s32 repeatFirstField;
    /* 0x198 */ s32 frameProgressive;
    /* 0x19C */ s32 offsetX0;
    /* 0x1A0 */ s32 offsetX1;
    /* 0x1A4 */ s32 offsetX2;
    /* 0x1A8 */ s32 offsetY0;
    /* 0x1AC */ s32 offsetY1;
    /* 0x1B0 */ s32 offsetY2;
    /* 0x1B4 */ s32 closedGroup;
    /* 0x1B8 */ s32 brokenLink;
    /* 0x1BC */ u8 pad6[0x1C8 - 0x1BC];
    /* 0x1C8 */ MpegPicture *pastFrame;
    /* 0x1CC */ MpegPicture *futureFrame;
    /* 0x1D0 */ MpegPicture *currentFrame;
    /* 0x1D4 */ MpegPicture *bFrame;
    /* 0x1D8 */ MpegPicture *pastTop;
    /* 0x1DC */ MpegPicture *futureTop;
    /* 0x1E0 */ MpegPicture *currentTop;
    /* 0x1E4 */ MpegPicture *bTop;
    /* 0x1E8 */ MpegPicture *pastBottom;
    /* 0x1EC */ MpegPicture *futureBottom;
    /* 0x1F0 */ MpegPicture *currentBottom;
    /* 0x1F4 */ MpegPicture *bBottom;
    /* 0x1F8 */ u8 pad7[0x838 - 0x1F8];
    /* 0x838 */ long inputPts;
    /* 0x840 */ long inputDts;
} MpegReferences;
typedef struct MpegFieldState {
    s32 ended;
    s32 pendingCount;
    s32 outputState;
    u8 padC[0x18 - 0xC];
    s32 (*onInput)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 firstOutput;
    u8 padC4[0xE8 - 0xC4];
    s32 firstStructure;
    u8 padEC[0x128 - 0xEC];
    s32 pictureIndex;
    s32 pad12C;
    s32 secondField;
    u8 pad134[0x184 - 0x134];
    s32 fieldStructure;
    u8 pad188[0x878 - 0x188];
    s32 aborted;
} MpegFieldState;
typedef struct MpegFieldHandle {
    u8 pad0[8];
    s32 frameIndex;
    u8 padC[0x40 - 0xC];
    MpegFieldState *ctx;
} MpegFieldHandle;

/* mpeg_decode_fields: Process a pair of fields on handle if index is below limit or limit is
 * -1. Return -1 for unexpected parity, 1 for a decoded pair or 0 otherwise. */
s32 mpeg_decode_fields(MpegFieldHandle *handle, s32 index, s32 limit) {
    extern s32 mpeg_dec_picture(void *);
    extern s32 mpeg_read_headers_until_picture(MpegFieldState *);
    extern s32 mpeg_output_held_picture(MpegFieldHandle *);
    extern void mpeg_output_frame(void *, s32, s32);
    MpegFieldState *ctx = handle->ctx;
    s32 decode = 0;
    s32 result;
    s32 expectedField;
    s32 event[8];

    ctx->secondField = 0;
    if (limit == -1 || index < limit) {
        decode = 1;
    }
    if (ctx->outputState == 0) {
        handle->frameIndex = 0;
        ctx->outputState = 1;
    }
    if (mpeg_update_ref_image((MpegReferences *)ctx, 0) != 0 && decode != 0) {
        mpeg_dec_picture(ctx);
    }
    if (ctx->aborted != 0) {
        return 0;
    }
    ctx->secondField = 1;
    if (mpeg_read_headers_until_picture(ctx) == 0) {
        mpeg_output_held_picture(handle);
        ctx->ended = 1;
        return 0;
    }
    expectedField = (ctx->firstStructure ^ 1) != 0 ? 1 : 2;
    if (ctx->fieldStructure != expectedField) {
        return -1;
    }
    {
        s32 selection = 0;
        if (mpeg_update_ref_image((MpegReferences *)ctx, 1) != 0) {
            selection = 1;
        }
        result = 0;
        if (selection != 0 && decode != 0) {
            if (mpeg_dec_picture(ctx) != 0) {
                result = 1;
            }
        }
    }
    if (ctx->aborted != 0) {
        return 0;
    }
    mpeg_output_frame(ctx, ctx->pictureIndex, ctx->pendingCount);
    ctx->secondField = 0;
    handle->frameIndex = ctx->pictureIndex - ctx->firstOutput;
    ctx->pictureIndex += 1;
    ctx->pendingCount += 1;
    if (decode == 0) {
        event[0] = 1;
        if (handle != 0) {
            MpegFieldState *selection = handle->ctx;
            if (selection != 0) {
                s32 (*fn)(void *, s32 *, s32) = selection->onInput;
                if (fn != 0) {
                    s32 savedGp;
                    savedGp = (s32)CpuSwapGp((void *)selection->gp);
                    fn(handle, event, *(s32 *)((u8 *)selection + event[0] * 12 + 0x10));
                    CpuSwapGp((void *)savedGp);
                }
            }
        }
    }
    return result;
}
