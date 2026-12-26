/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad0;
    void *source;
    void *dest;
} VoiceBuffer;
typedef struct {
    u8 pad0[0x1C];
    VoiceBuffer *buffer;
} Voice;
extern void voice_vu_load_decoder_program(s32);
extern void voice_scratchpad_start_dma(void *, s32, s32);
extern void voice_scratchpad_wait_dma(void);
extern s32 voice_copy_memory(void *, void *, s32);
extern s32 voice_vu_mode[];
extern s32 voice_vu_program_loaded[];
extern void * D_0016F820[];
extern s32 voice_sine_table[];
extern s32 D_0019FF50[];
extern s32 voice_sine_table_size[];
extern s32 D_001A0004[];

/* Load the decoder's VU program once, in mode 4, with its scratchpad table and work area, then
 * copy the buffer of voice into its work area. Return 0. */
s32 voice_decoder_load_work_area(Voice *voice) {
    if (voice_vu_mode[0] == 4) {
        voice_vu_load_decoder_program(voice_vu_program_loaded[0]);
        voice_scratchpad_start_dma(voice_sine_table, 0x70003210, voice_sine_table_size[0]);
        voice_copy_memory(D_0016F820[0], D_0019FF50, D_001A0004[0]);
        voice_scratchpad_wait_dma();
        voice_vu_program_loaded[0] = 1;
    }
    voice_copy_memory(voice->buffer->dest, voice->buffer->source, 0x3210);
    return 0;
}
