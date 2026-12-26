/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 encoder;
    s32 first_decoder;
    s32 second_decoder;
    s32 third_decoder;
    void *encode_pcm;
    s16 encode_pcm_samples;
    u8 pad16[2];
    void *encode_packet;
    s16 encode_packet_bytes;
    s16 f1E;
    u8 f20;
    u8 pad21;
    s16 f22;
    u8 f24;
    u8 pad25[3];
    void *first_decode_pcm;
    u8 pad2C[4];
    void *first_decode_packet;
    s16 first_packet_bytes;
    s16 f36;
    u8 f38;
    u8 pad39;
    s16 f3A;
    u8 f3C;
    u8 pad3D[3];
    void *second_decode_pcm;
    u8 pad44[4];
    void *second_decode_packet;
    s16 second_packet_bytes;
    s16 f4E;
    u8 f50;
    u8 pad51;
    s16 f52;
    u8 f54;
    u8 pad55[3];
    void *third_decode_pcm;
    u8 pad5C[4];
    void *third_decode_packet;
    s16 third_packet_bytes;
    s16 f66;
    u8 f68;
    u8 pad69;
    s16 f6A;
    u8 f6C;
    u8 pad6D[3];
} VoiceCodec;

typedef struct {
    u8 pad0[0x3C];
    u16 frame_samples;
    u8 pad3E[0x60 - 0x3E];
    s64 frame_bits;
    u8 pad68[8];
} VoiceCodecInfo;

typedef struct {
    u8 data[0x800];
} Buf800;

extern VoiceCodec voice_codec_state;
extern u8 voice_codec_encode_pcm_buffer[];
extern u8 bss_end;
extern u8 voice_codec_decode_pcm_buffer[];
extern u8 voice_codec_decode_packet_buffers[3][10];
extern Buf800 voice_decode_block_buffers[3];
extern u8 voice_playback_queued_blocks[];

void *libc_memset(void *, s32, s32);
s32 voice_get_codec_info(VoiceCodecInfo *);
void libc_assert_fail(const char *, s32, const char *);
void voice_select_vu_mode(s32);
void voice_create_decoders(s32 *, s32 *, s32 *);
void voice_open_encoder(VoiceCodec *);
void voice_create_activity_detector(s32);
void voice_codec_set_activity_levels(s32);

/* Sets up the voice codec: clears its state, assigns the static sample and compressed buffers
   for one encoder and three decoders, and starts it. Returns the state. */
VoiceCodec *voice_codec_init(void) {
    VoiceCodec *codec = &voice_codec_state;
    VoiceCodecInfo info;
    s32 packet_bytes;
    s32 i;

    if (codec != NULL) {
        libc_memset(codec, 0, 0x70);
        codec->encoder = 0;
        codec->first_decoder = 0;
        codec->second_decoder = 0;
        codec->third_decoder = 0;
        voice_get_codec_info(&info);
        packet_bytes = (s32)(info.frame_bits >> 3);
        if ((info.frame_bits & 7) != 0) {
            packet_bytes++;
        }
        codec->encode_pcm = voice_codec_encode_pcm_buffer;
        if (codec->encode_pcm == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1DB, "pNMS->IOBlockEncode.pPCMBuffer");
        }
        libc_memset(codec->encode_pcm, 0, info.frame_samples * 2);
        codec->encode_pcm_samples = info.frame_samples;
        codec->encode_packet = &bss_end;
        if (codec->encode_packet == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1E1, "pNMS->IOBlockEncode.pNellyBuffer");
        }
        packet_bytes += 2;
        libc_memset(codec->encode_packet, 0, packet_bytes);
        codec->encode_packet_bytes = packet_bytes;
        codec->f1E = 0;
        codec->f20 = 0;
        codec->f22 = 0;
        codec->f24 = 0;
        codec->first_decode_pcm = voice_codec_decode_pcm_buffer;
        if (codec->first_decode_pcm == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1EF, "pNMS->IOBlockDecode[0].pPCMBuffer");
        }
        libc_memset(codec->first_decode_pcm, 0, info.frame_samples * 2);
        codec->first_decode_packet = voice_codec_decode_packet_buffers[0];
        if (codec->first_decode_packet == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1F5, "pNMS->IOBlockDecode[0].pNellyBuffer");
        }
        libc_memset(codec->first_decode_packet, 0, packet_bytes);
        codec->first_packet_bytes = packet_bytes;
        codec->second_decode_pcm = codec->first_decode_pcm;
        codec->f36 = 0;
        codec->f38 = 0;
        codec->f3A = 0;
        codec->f3C = 0;
        codec->second_decode_packet = voice_codec_decode_packet_buffers[1];
        if (codec->second_decode_packet == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x207, "pNMS->IOBlockDecode[1].pNellyBuffer");
        }
        libc_memset(codec->second_decode_packet, 0, packet_bytes);
        codec->second_packet_bytes = packet_bytes;
        codec->third_decode_pcm = codec->first_decode_pcm;
        codec->f4E = 0;
        codec->f50 = 0;
        codec->f52 = 0;
        codec->f54 = 0;
        codec->third_decode_packet = voice_codec_decode_packet_buffers[2];
        if (codec->third_decode_packet == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x217, "pNMS->IOBlockDecode[2].pNellyBuffer");
        }
        libc_memset(codec->third_decode_packet, 0, packet_bytes);
        codec->third_packet_bytes = packet_bytes;
        codec->f66 = 0;
        codec->f68 = 0;
        codec->f6A = 0;
        codec->f6C = 0;
        voice_select_vu_mode(4);
        voice_create_decoders(&codec->first_decoder, &codec->second_decoder, &codec->third_decoder);
        voice_open_encoder(codec);
        for (i = 0; i < 3; i++) {
            libc_memset(&voice_decode_block_buffers[i], 0, 0x800);
            voice_playback_queued_blocks[i] = 0;
        }
        voice_create_activity_detector(codec->encoder);
        voice_codec_set_activity_levels(codec->encoder);
    }
    return codec;
}
