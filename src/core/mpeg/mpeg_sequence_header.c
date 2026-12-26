/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 disable_interrupts(void);
extern void enable_interrupts(void);
extern s32 mpeg_error();
typedef struct {
    u8 pad0[0xE8];
    s32 first_structure;
    u8 padEC[0x134 - 0xEC];
    u32 width;
    s32 height;
    u8 pad13C[0x144 - 0x13C];
    u32 bit_rate;
    u32 vbv_buffer_size;
    u8 pad14C[0x828 - 0x14C];
    s32 refill_needed;
    u32 last_command;
    u8 pad830[0x850 - 0x830];
    u32 load_intra_matrix;
    u32 load_non_intra_matrix;
    u8 pad858[0x868 - 0x858];
    void *mpeg;
} MpegDecoder;
typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} MpegEvent;
static __inline__ void send_command(MpegDecoder *dec, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    dec->last_command = cmd & 0xF0000000;
    if (dec->last_command == 0x20000000 || dec->last_command == 0x30000000 || dec->last_command == 0x40000000) {
        dec->refill_needed = 0;
    } else {
        dec->refill_needed = 1;
    }
}
static __inline__ void load_default_matrix(MpegDecoder *dec, u8 *matrix, u32 cmd) {
    extern s32 mpeg_dispatch_callback();
    extern void mpeg_header_wait_ipu();
    MpegEvent event;
    s32 interrupts_were_on;

    event.type = 2;
    mpeg_dispatch_callback(dec->mpeg, &event);
    mpeg_header_wait_ipu(dec);
    *(volatile u32 *)0x10002000 = 0;
    mpeg_header_wait_ipu(dec);
    interrupts_were_on = disable_interrupts();
    *(volatile u32 *)0x1000B410 = (u32)matrix & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 4;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (interrupts_were_on) {
        enable_interrupts();
    }
    send_command(dec, cmd);
    mpeg_header_wait_ipu(dec);
    event.type = 3;
    mpeg_dispatch_callback(dec->mpeg, &event);
}

/* Reads a sequence header: picture size, bit rate and the two quantiser matrices, or loads the default ones. */
void mpeg_sequence_header(MpegDecoder *decoder) {
    extern u32 mpeg_get_bits();
    extern void mpeg_header_wait_ipu();
    extern void mpeg_extension_and_user_data();
    extern void mpeg_init_frame_buffers();
    extern char str_vertical_size_2800[];
    extern u8 mpeg_default_intra_matrix[];
    extern u8 mpeg_default_nonintra_matrix[];
    u32 bits;

    decoder->first_structure = 0;
    bits = mpeg_get_bits(decoder, 32);
    decoder->width = bits >> 20;
    decoder->height = (bits >> 8) & 0xFFF;
    if (decoder->height > 2800) {
        mpeg_error(decoder, str_vertical_size_2800);
    }
    bits = mpeg_get_bits(decoder, 30);
    decoder->bit_rate = bits >> 12;
    decoder->vbv_buffer_size = (bits >> 1) & 0x3FF;
    if ((decoder->load_intra_matrix = mpeg_get_bits(decoder, 1)) != 0) {
        mpeg_header_wait_ipu(decoder);
        send_command(decoder, 0x50000000);
        mpeg_header_wait_ipu(decoder);
    } else {
        load_default_matrix(decoder, mpeg_default_intra_matrix, 0x50000000);
    }
    if ((decoder->load_non_intra_matrix = mpeg_get_bits(decoder, 1)) != 0) {
        mpeg_header_wait_ipu(decoder);
        send_command(decoder, 0x58000000);
        mpeg_header_wait_ipu(decoder);
    } else {
        load_default_matrix(decoder, mpeg_default_nonintra_matrix, 0x58000000);
    }
    mpeg_extension_and_user_data(decoder);
    mpeg_init_frame_buffers(decoder->mpeg);
}
