/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 *base;
    u16 limit;
    u16 pad6;
    u16 *pos;
    u8 *bitp;
    u8 work[16];
} Reader;

typedef struct {
    s16 *output;
    u16 length;
    u16 pad6;
    u8 *base;
    u16 limit;
    u16 position;
    u8 bit;
} Buffer;

typedef struct {
    u8 pad0[12];
    f32 *data;
    u32 pad10;
    f32 *first;
    f32 *second;
    u8 pad1C[0x18];
    f32 scale;
    s16 low;
    s16 high;
    u8 pad3C[0x20];
    s16 phase;
    u8 pad5E[14];
    f32 history[2];
} Channel;

typedef struct {
    u8 pad0[0x1C];
    Channel *channel;
    u8 pad20[8];
    Buffer *buffer;
} Context;

extern const s32 voice_param_bit_widths[];
extern void voice_read_bits(Reader *, u8 *, s32);
extern void voice_decode_parameters(Channel *, s32 *, void *, f32 *);
extern void voice_build_spectral_envelope(f32, f32 *, f32 *, f32, s32, s32, s32, s32);
extern void voice_advance_synth(Channel *, f32 *, void *, s32 *, f32 *, s32 *);
extern void voice_copy_memory(void *, const void *, u32);

void voice_decode_three_frames(void *arg0, void *arg1, void *arg2, void *level0, void *out0, s32 a, s32 b, s32 c,
                   void *level1, void *out1, s32 d, s32 e, s32 f, void *level2, void *out2, s32 g, s32 h, s32 j)
{
    f32 sel0[20], sel1[20], sel2[20];
    s32 bits0[20], bits1[20], bits2[20];
    Reader reader0, reader1, reader2;
    u8 byte0, byte1, byte2;
    s32 pos;
    f32 **slot0, **slot1, **slot2;
    Context *context0, *context1, *context2;
    s32 i;
    s32 sample;
    Channel *ch0, *ch1, *ch2;
    Buffer *buf0, *buf1, *buf2;
    s16 *output0;
    u16 *length0;
    u16 *position0;
    u8 *bit0;
    s16 *output1;
    u16 *length1;
    u16 *position1;
    u8 *bit1;
    s16 *output2;
    u16 *length2;
    u16 *position2;
    u8 *bit2;
    u8 *base0, *base1, *base2;
    u16 limit0, limit1, limit2;
    f32 *data0, *data1, *data2;
    u16 savedPos0, savedPos1, savedPos2;
    u8 savedBit0, savedBit1, savedBit2;

    context0 = arg0;
    context1 = arg1;
    context2 = arg2;
    ch0 = context0->channel;
    ch1 = context1->channel;
    ch2 = context2->channel;
    buf0 = context0->buffer;
    buf1 = context1->buffer;
    buf2 = context2->buffer;
    output0 = buf0->output;
    position0 = &buf0->position;
    bit0 = &buf0->bit;
    output1 = buf1->output;
    position1 = &buf1->position;
    bit1 = &buf1->bit;
    output2 = buf2->output;
    position2 = &buf2->position;
    bit2 = &buf2->bit;
    length0 = &buf0->length;
    length1 = &buf1->length;
    length2 = &buf2->length;
    base0 = buf0->base;
    limit0 = buf0->limit;
    base1 = buf1->base;
    limit1 = buf1->limit;
    base2 = buf2->base;
    limit2 = buf2->limit;
    pos = 0;
    slot0 = &ch0->data;
    slot1 = &ch1->data;
    slot2 = &ch2->data;
    data0 = *slot0;
    data1 = *slot1;
    data2 = *slot2;
    savedPos0 = *position0;
    savedPos1 = *position1;
    savedPos2 = *position2;
    savedBit0 = *bit0;
    savedBit1 = *bit1;
    savedBit2 = *bit2;
    reader0.limit = limit0;
    reader0.pos = position0;
    reader0.base = base0;
    reader0.bitp = bit0;
    reader1.limit = limit1;
    reader1.pos = position1;
    reader1.base = base1;
    reader1.bitp = bit1;
    reader2.limit = limit2;
    reader2.pos = position2;
    reader2.base = base2;
    reader2.bitp = bit2;
    for (i = 0; i < 17; i++) {
        voice_read_bits(&reader0, &byte0, voice_param_bit_widths[i]);
        bits0[i] = byte0;
        voice_read_bits(&reader1, &byte1, voice_param_bit_widths[i]);
        bits1[i] = byte1;
        voice_read_bits(&reader2, &byte2, voice_param_bit_widths[i]);
        bits2[i] = byte2;
    }
    voice_decode_parameters(ch0, bits0, data0, sel0);
    voice_decode_parameters(ch1, bits1, data1, sel1);
    voice_decode_parameters(ch2, bits2, data2, sel2);

    for (sample = 0; sample < 80; sample++)
        output0[sample] = (s16)(data0[sample] + 0.5f);
    if (ch0->phase == 1)
        voice_build_spectral_envelope(sel0[4], sel0 + 5, ch0->data, ch0->scale, ch0->low, ch0->high, 0, 0);
    if (ch1->phase == 1)
        voice_build_spectral_envelope(sel1[4], sel1 + 5, ch1->data, ch1->scale, ch1->low, ch1->high, 0, 0);
    if (ch2->phase == 1)
        voice_build_spectral_envelope(sel2[4], sel2 + 5, ch2->data, ch2->scale, ch2->low, ch2->high, 0, 0);
    voice_advance_synth(ch0, sel0, output0, &pos, level0, out0);
    voice_advance_synth(ch1, sel1, output1, &pos, level1, out1);
    voice_advance_synth(ch2, sel2, output2, &pos, level2, out2);
    *length0 = 80;
    *length1 = 80;
    *length2 = 80;
    if (ch0->phase == 0) {
        ch0->phase = 1;
        voice_copy_memory(ch0->history, sel0 + 2, 8);
    } else {
        ch0->phase = 0;
        *position0 = savedPos0;
        *bit0 = savedBit0;
    }
    if (ch1->phase == 0) {
        ch1->phase = 1;
        voice_copy_memory(ch1->history, sel1 + 2, 8);
    } else {
        ch1->phase = 0;
        *position1 = savedPos1;
        *bit1 = savedBit1;
    }
    if (ch2->phase == 0) {
        ch2->phase = 1;
        voice_copy_memory(ch2->history, sel2 + 2, 8);
    } else {
        ch2->phase = 0;
        *position2 = savedPos2;
        *bit2 = savedBit2;
    }
    voice_copy_memory(ch0->first, data0 + 514, 0x104);
    voice_copy_memory(ch0->second, data0 + 579, 0x104);
    voice_copy_memory(ch1->first, data1 + 514, 0x104);
    voice_copy_memory(ch1->second, data1 + 579, 0x104);
    voice_copy_memory(ch2->first, data2 + 514, 0x104);
    voice_copy_memory(ch2->second, data2 + 579, 0x104);
}
