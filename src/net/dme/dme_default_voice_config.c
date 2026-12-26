/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct DmeVoiceConfig DmeVoiceConfig;
struct DmeVoiceConfig {
    s32 version;
    char _p4[0x4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 input_channels;
    s32 input_bits;
    s32 input_sample_rate;
    s32 output_channels;
    s32 output_bits;
    s32 output_sample_rate;
};

void libc_memset(void *, s32, s32);

/* Fills a voice configuration with mono 16-bit input and output at 8 kHz. Returns 0, or 0x17 for
   null. */
s32 dme_default_voice_config(DmeVoiceConfig *config) {
    if (config == NULL) {
        return 0x17;
    }
    libc_memset(config, 0, 0x70);
    config->f8 = 1;
    config->fC = 1;
    config->f10 = 0x9C4;
    config->f1C = 0;
    config->f14 = 0x2000;
    config->input_channels = 1;
    config->input_bits = 0x10;
    config->input_sample_rate = 0x1F40;
    config->output_channels = 1;
    config->f18 = 0x2000;
    config->output_bits = 0x10;
    config->output_sample_rate = 0x1F40;
    config->version = 1;
    return 0;
}
