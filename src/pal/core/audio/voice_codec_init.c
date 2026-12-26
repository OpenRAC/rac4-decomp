#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Type1 {
    u16 f0;
    char f2[13];
    u8 unkF[0x19];
    s64 f28;
    s64 f30;
    u16 f38;
    u16 f3A;
    u16 f3C;
    u16 f3E;
    u16 f40;
    u8 unk42[6];
    s64 f48;
    s64 f50;
    s64 f58;
    s64 f60;
    u16 f68;
    u16 f6A;
} Type1;

typedef struct Object Object;

typedef struct {
    s16 *samples;
    u16 count;
    u8 pad[2];
    u8 *buffer;
    u16 length;
    u16 used;
    u8 flag;
    u8 pad11;
    u16 cursor;
    u8 active;
    u8 pad15[3];
} Plane;

typedef struct {
    u8 *codec;
    Object *objects[3];
    Plane input;
    Plane output[3];
} Context;

extern Context voice_codec_state;
extern s16 voice_codec_encode_pcm_buffer[], voice_codec_decode_pcm_buffer[];
extern u8 bss_end, voice_codec_decode_packet_buffers[3][10];
extern u8 voice_decode_block_buffers[3][0x800], voice_playback_queued_blocks[];
extern char D_001A4DF0[], D_001A4E10[], D_001A4E30[], D_001A4E58[];
extern char D_001A4E80[], D_001A4EA8[], D_001A4ED0[];
extern void *libc_memset(void *, s32, u32);
extern s32 voice_get_codec_info(Type1 *);
extern void libc_assert_fail(char *, s32, char *);
extern s32 voice_select_vu_mode(s32 mode);
extern s32 voice_create_decoders(Object **, Object **, Object **);
extern s32 voice_open_encoder(u8 **);
extern s32 voice_create_activity_detector(u8 *);
extern void func_001630A0(void *);

/* Sets up the voice codec: clears its state, assigns the static sample and compressed buffers
   for one encoder and three decoders, and starts it. Returns the state. */
s32 voice_codec_init(void)
{
    Type1 config;
    Context *ctx = &voice_codec_state;
    s32 length;
    s64 bits;
    s32 i;

    if (ctx) {
        libc_memset(ctx, 0, sizeof(*ctx));
        ctx->codec = NULL;
        ctx->objects[0] = NULL;
        ctx->objects[1] = NULL;
        ctx->objects[2] = NULL;
        voice_get_codec_info(&config);
        bits = config.f60;
        length = bits >> 3;
        if (bits & 7)
            ++length;
        ctx->input.samples = voice_codec_encode_pcm_buffer;
        if (!ctx->input.samples)
            libc_assert_fail(D_001A4DF0, 0x1DB, D_001A4E10);
        libc_memset(ctx->input.samples, 0, config.f3C * 2);
        ctx->input.count = config.f3C;
        ctx->input.buffer = &bss_end;
        if (!ctx->input.buffer)
            libc_assert_fail(D_001A4DF0, 0x1E1, D_001A4E30);
        length += 2;
        libc_memset(ctx->input.buffer, 0, length);
        ctx->input.length = length;
        ctx->input.used = 0;
        ctx->input.flag = 0;
        ctx->input.cursor = 0;
        ctx->input.active = 0;
        ctx->output[0].samples = voice_codec_decode_pcm_buffer;
        if (!ctx->output[0].samples)
            libc_assert_fail(D_001A4DF0, 0x1EF, D_001A4E58);
        libc_memset(ctx->output[0].samples, 0, config.f3C * 2);
        ctx->output[0].buffer = voice_codec_decode_packet_buffers[0];
        if (!ctx->output[0].buffer)
            libc_assert_fail(D_001A4DF0, 0x1F5, D_001A4E80);
        libc_memset(ctx->output[0].buffer, 0, length);
        ctx->output[0].length = length;
        ctx->output[0].used = 0;
        ctx->output[0].flag = 0;
        ctx->output[0].cursor = 0;
        ctx->output[0].active = 0;
        ctx->output[1].samples = ctx->output[0].samples;
        ctx->output[1].buffer = voice_codec_decode_packet_buffers[1];
        if (!ctx->output[1].buffer)
            libc_assert_fail(D_001A4DF0, 0x207, D_001A4EA8);
        libc_memset(ctx->output[1].buffer, 0, length);
        ctx->output[1].length = length;
        ctx->output[1].used = 0;
        ctx->output[1].flag = 0;
        ctx->output[1].cursor = 0;
        ctx->output[1].active = 0;
        ctx->output[2].samples = ctx->output[0].samples;
        ctx->output[2].buffer = voice_codec_decode_packet_buffers[2];
        if (!ctx->output[2].buffer)
            libc_assert_fail(D_001A4DF0, 0x217, D_001A4ED0);
        libc_memset(ctx->output[2].buffer, 0, length);
        ctx->output[2].length = length;
        ctx->output[2].used = 0;
        ctx->output[2].flag = 0;
        ctx->output[2].cursor = 0;
        ctx->output[2].active = 0;
        voice_select_vu_mode(4);
        voice_create_decoders(&ctx->objects[0], &ctx->objects[1], &ctx->objects[2]);
        voice_open_encoder(&ctx->codec);
        for (i = 0; i < 3; i++) {
            libc_memset(voice_decode_block_buffers[i], 0, 0x800);
            voice_playback_queued_blocks[i] = 0;
        }
        voice_create_activity_detector(ctx->codec);
        func_001630A0(ctx->codec);
    }
    return (s32)ctx;
}
