/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 x0;
    u8 p4[0x14];
    s32 x18;
    s32 x1C;
    u8 p20[0x14];
    s32 x34;
    s32 x38;
    s32 x3C;
    s32 x40;
    u8 p44[0xC];
    s32 x50;
    u8 p54[0xC];
    s32 x60;
} AudioDecInterleavedView;

typedef struct {
    u8 pad[0x7F00];
    u8 buf[0x100];
} AudioStagingArea;

extern u8 D_00328750[];
extern AudioStagingArea D_00320850;
extern s32 snd_send_sync_command_5b(void);
extern void func_004EFD88(u8 *, s32, s32, s32);

/* Writes the flags of a sound block. */
static __inline__ void set_flags(u8 *flags, s32 value) {
    *flags = value;
}

/* Sends buffered interleaved audio: gathers 0x100 bytes per channel into a staging buffer, sets flag bytes at the ends of
 * each 0x1000 byte loop and sends the block. */
void func_004EFFB0(s32 *decoder_ptr) {
    AudioDecInterleavedView *decoder = (AudioDecInterleavedView *)decoder_ptr;
    s32 pending = 0;
    s32 channel, byte_index, gathered;
    u8 *source;

    switch (decoder->x0) {
    case 1:
        if (decoder->x3C < 0x1000) {
            return;
        }
        pending = 0x1000 - decoder->x50;
        break;
    case 2:
        pending = (snd_send_sync_command_5b() - decoder->x60) & 0xFFF;
        break;
    case 3:
        return;
    }
    while (pending >= 0x100 && decoder->x3C >= decoder->x18 << 8) {
        s32 pending_after = pending - 0x100;

        for (channel = 0; channel < decoder->x18; channel++) {
            AudioStagingArea *staging = &D_00320850;
            u8 *block = staging->buf;
            u8 *dest = &D_00328750[0];
            s32 size = 0x1000;

            gathered = 0;
            source = (u8 *)decoder->x34 + (decoder->x38 - decoder->x3C + decoder->x40) % decoder->x40;
            source += channel * decoder->x1C;
            do {
                for (byte_index = 0; byte_index < decoder->x1C; byte_index++) {
                    *dest++ = *source++;
                    gathered++;
                }
                source += decoder->x1C * (decoder->x18 - 1);
            } while (gathered < 0x100);
            if (decoder->x60 + 0x100 == size) {
                set_flags(&staging->buf[0xF1], 3);
            }
            if (decoder->x60 == 0) {
                set_flags(&block[1], 6);
                set_flags(&block[0x11], 2);
            }
            func_004EFD88((u8 *)decoder, (s32)&D_00328750[0], 0x100, (channel << 12) + decoder->x60);
        }
        decoder->x60 = (decoder->x60 + 0x100) % 0x1000;
        decoder->x3C -= decoder->x18 << 8;
        decoder->x50 += 0x100;
        pending = pending_after;
    }
}
