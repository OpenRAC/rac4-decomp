/* cflags: -G0 -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 tag;
    void *program;
    s32 f8;
    s32 fC;
    s32 f10;
    void *f14;
    s32 f18;
    s32 f1C;
} VuUploadPacket;

typedef struct {
    s32 tag;
    void *program;
} VuUploadTag;

extern VuUploadPacket voice_vu_transform_upload_tag;
extern VuUploadTag voice_vu_transform_chain_tag;
extern s32 voice_vu_transform_tags_built;
extern u128 voice_transform_program_chain[];
extern u128 voice_vu_decoder_program[];
extern s32 voice_fft_twiddle_table;
extern void flush_cache(s32);
extern void voice_vu_start_chain_dma(void *);

/* Initialize both packets once and submit the selected one. */
void voice_vu_load_transform_program(s32 arg0)
{
    if (voice_vu_transform_tags_built == 0) {
        voice_vu_transform_upload_tag.tag |= (s32)((u32)voice_vu_decoder_program - (u32)voice_transform_program_chain) >> 4;
        voice_vu_transform_upload_tag.program = voice_transform_program_chain;
        voice_vu_transform_upload_tag.f10 |= 0x7E;
        voice_vu_transform_upload_tag.f14 = &voice_fft_twiddle_table;
        voice_vu_transform_upload_tag.f1C = 0x6C7E0080;
        voice_vu_transform_chain_tag.tag |= (s32)((u32)voice_vu_decoder_program - (u32)voice_transform_program_chain) >> 4;
        voice_vu_transform_chain_tag.program = voice_transform_program_chain;
        flush_cache(0);
        voice_vu_transform_tags_built = 1;
    }
    if (arg0 != 0) {
        voice_vu_start_chain_dma(&voice_vu_transform_chain_tag);
    } else {
        voice_vu_start_chain_dma(&voice_vu_transform_upload_tag);
    }
}
