/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    void *f10;
    s16 f14;
    u8 pad16[2];
    void *f18;
    s16 f1C;
    s16 f1E;
    u8 f20;
    u8 pad21;
    s16 f22;
    u8 f24;
    u8 pad25[3];
    void *f28;
    u8 pad2C[4];
    void *f30;
    s16 f34;
    s16 f36;
    u8 f38;
    u8 pad39;
    s16 f3A;
    u8 f3C;
    u8 pad3D[3];
    void *f40;
    u8 pad44[4];
    void *f48;
    s16 f4C;
    s16 f4E;
    u8 f50;
    u8 pad51;
    s16 f52;
    u8 f54;
    u8 pad55[3];
    void *f58;
    u8 pad5C[4];
    void *f60;
    s16 f64;
    s16 f66;
    u8 f68;
    u8 pad69;
    s16 f6A;
    u8 f6C;
    u8 pad6D[3];
} NellyState;

typedef struct {
    u8 pad0[0x3C];
    u16 f3C;
    u8 pad3E[0x60 - 0x3E];
    s64 f60;
    u8 pad68[8];
} Sp0_1629A0;

typedef struct {
    u8 data[0x800];
} Buf800;

extern NellyState voice_codec_state;
extern u8 D_0021D610[];
extern u8 D_0021DC28;
extern u8 D_0021D390[];
extern u8 D_0021D890[3][10];
extern Buf800 D_0021BB90[3];
extern u8 D_0021DC18[];

void *libc_memset(void *, s32, s32);
s32 func_001510E8(Sp0_1629A0 *);
void libc_assert_fail(const char *, s32, const char *);
void voice_select_vu_mode(s32);
void voice_create_decoders(s32 *, s32 *, s32 *);
void voice_open_encoder(NellyState *);
void func_0014D210(s32);
void func_001630A0(s32);

/* Sets up the voice codec: clears its state, assigns the static sample and compressed buffers
   for one encoder and three decoders, and starts it. Returns the state. */
NellyState *voice_codec_init(void) {
    NellyState *codec = &voice_codec_state;
    Sp0_1629A0 info;
    s32 packet_bytes;
    s32 i;

    if (codec != NULL) {
        libc_memset(codec, 0, 0x70);
        codec->f0 = 0;
        codec->f4 = 0;
        codec->f8 = 0;
        codec->fC = 0;
        func_001510E8(&info);
        packet_bytes = (s32)(info.f60 >> 3);
        if ((info.f60 & 7) != 0) {
            packet_bytes++;
        }
        codec->f10 = D_0021D610;
        if (codec->f10 == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1DB, "pNMS->IOBlockEncode.pPCMBuffer");
        }
        libc_memset(codec->f10, 0, info.f3C * 2);
        codec->f14 = info.f3C;
        codec->f18 = &D_0021DC28;
        if (codec->f18 == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1E1, "pNMS->IOBlockEncode.pNellyBuffer");
        }
        packet_bytes += 2;
        libc_memset(codec->f18, 0, packet_bytes);
        codec->f1C = packet_bytes;
        codec->f1E = 0;
        codec->f20 = 0;
        codec->f22 = 0;
        codec->f24 = 0;
        codec->f28 = D_0021D390;
        if (codec->f28 == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1EF, "pNMS->IOBlockDecode[0].pPCMBuffer");
        }
        libc_memset(codec->f28, 0, info.f3C * 2);
        codec->f30 = D_0021D890[0];
        if (codec->f30 == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x1F5, "pNMS->IOBlockDecode[0].pNellyBuffer");
        }
        libc_memset(codec->f30, 0, packet_bytes);
        codec->f34 = packet_bytes;
        codec->f40 = codec->f28;
        codec->f36 = 0;
        codec->f38 = 0;
        codec->f3A = 0;
        codec->f3C = 0;
        codec->f48 = D_0021D890[1];
        if (codec->f48 == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x207, "pNMS->IOBlockDecode[1].pNellyBuffer");
        }
        libc_memset(codec->f48, 0, packet_bytes);
        codec->f4C = packet_bytes;
        codec->f58 = codec->f28;
        codec->f4E = 0;
        codec->f50 = 0;
        codec->f52 = 0;
        codec->f54 = 0;
        codec->f60 = D_0021D890[2];
        if (codec->f60 == NULL) {
            libc_assert_fail("network/nellymoser_wrapper.cpp", 0x217, "pNMS->IOBlockDecode[2].pNellyBuffer");
        }
        libc_memset(codec->f60, 0, packet_bytes);
        codec->f64 = packet_bytes;
        codec->f66 = 0;
        codec->f68 = 0;
        codec->f6A = 0;
        codec->f6C = 0;
        voice_select_vu_mode(4);
        voice_create_decoders(&codec->f4, &codec->f8, &codec->fC);
        voice_open_encoder(codec);
        for (i = 0; i < 3; i++) {
            libc_memset(&D_0021BB90[i], 0, 0x800);
            D_0021DC18[i] = 0;
        }
        func_0014D210(codec->f0);
        func_001630A0(codec->f0);
    }
    return codec;
}
