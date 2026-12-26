/* cflags: -G0 -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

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

/* If `voice_vu_transform_tags_built` is 0: ORs the qword count of `voice_transform_program_chain`..`voice_vu_decoder_program` into `voice_vu_transform_upload_tag` and `voice_vu_transform_chain_tag`, stores their
   fields, calls `flush_cache`(0), sets `voice_vu_transform_tags_built`; then passes `voice_vu_transform_chain_tag` (arg0 != 0) or `voice_vu_transform_upload_tag` to `voice_vu_start_chain_dma`. */
void voice_vu_load_transform_program(s32 arg0) {
    if (voice_vu_transform_tags_built == 0) {
        voice_vu_transform_upload_tag.tag |= voice_vu_decoder_program - voice_transform_program_chain;
        voice_vu_transform_upload_tag.program = voice_transform_program_chain;
        voice_vu_transform_upload_tag.f10 |= 0x7E;
        voice_vu_transform_upload_tag.f14 = &voice_fft_twiddle_table;
        voice_vu_transform_upload_tag.f1C = 0x6C7E0080;
        voice_vu_transform_chain_tag.tag |= voice_vu_decoder_program - voice_transform_program_chain;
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
