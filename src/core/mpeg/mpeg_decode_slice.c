/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 mpeg_error();
typedef struct {
    u8 pad0[0x12C];
    s32 error;
    u8 pad130[0x6DC - 0x130];
    s32 not_coded;
    u8 pad6E0[0x820 - 0x6E0];
    s32 cur_buffer;
    u8 pad824[0x848 - 0x824];
    s32 next_bits;
    s32 bits_valid;
    u8 pad850[0x868 - 0x850];
    s32 mpeg;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} MpegDecoder;
extern s32 mpeg_read_slice_header();
extern void mpeg_bits_wait_ipu();
extern void mpeg_request_input();
extern void mpeg_abort_ipu_dma();
extern void mpeg_recover_from_bdec_error();
extern s32 mpeg_peek_bits();
extern s32 mpeg_read_mb_address_increment();
extern s32 mpeg_decode_macroblock();
extern s32 mpeg_skip_macroblock();
extern s32 mpeg_motion_comp_start();
extern void mpeg_do_motion_compensation();
extern char str_too_many_macroblocks_in_picture[];

/* Decodes a run of macroblocks into the two work buffers in turn; returns 0 at the end or the number of what went wrong. */
s32 mpeg_decode_slice(MpegDecoder *dec, s32 mb_count) {
    s32 pmv[8];
    s32 field_select[4];
    s32 dmvector[4];
    s32 mb_address, mba_increment;
    s32 mb_type, motion_type, dct_type;
    s32 result;

    mb_address = 0;
    mba_increment = 0;
    result = mpeg_read_slice_header(dec, mb_count, &mb_address, &mba_increment, pmv);
    if (result != 0) {
        return result;
    }
    dec->error = 0;
    for (;;) {
        s32 ok;
        if (!(mb_address < mb_count)) {
            return 0;
        }
        *(s32 *)((u8 *)dec + dec->cur_buffer * 0x140 + 0x6DC) = 0;
        ok = 1;
        mpeg_bits_wait_ipu(dec);
        while (*(volatile s32 *)0x1000B020 != 0 && !(*(volatile s32 *)0x10002010 & 0x4000)) {
            if (*(volatile s32 *)0x1000B420 == 0 && !(*(volatile s32 *)0x1000B400 & 0x100)) {
                mpeg_request_input(dec->mpeg);
            }
            if (dec->aborted != 0) {
                mpeg_abort_ipu_dma();
                result = 0;
                goto done;
            }
        }
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            s32 v;
            dec->next_bits = top;
            if (top < 0) {
                s32 b = bp & 0x1F;
                if (b != 0) {
                    v = 0x20 - b;
                } else {
                    v = 0;
                }
            } else {
                v = 0x20;
            }
            dec->bits_valid = v;
        }
        if (*(volatile s32 *)0x10002010 & 0x4000) {
            mpeg_recover_from_bdec_error(dec);
            ok = 0;
        }
        result = ok;
    done:
        if (result == 0) {
            return dec->aborted == 0 ? 2 : 4;
        }
        if (mba_increment == 0) {

            if (mpeg_peek_bits(dec, 0x17) == 0 || dec->error != 0) {
                dec->error = 0;
                return 3;
            }
            mba_increment = mpeg_read_mb_address_increment(dec);
            if (dec->error != 0) {
                dec->error = 0;
                return 1;
            }
        }
        if (!(mb_address < mb_count)) {
            mpeg_error(dec, str_too_many_macroblocks_in_picture);
            return 2;
        }
        if (mba_increment == 1) {
            if (mpeg_decode_macroblock(dec, &mb_type, &motion_type, &dct_type, pmv, field_select, dmvector) == 0) {
                dec->error = 0;
                return 1;
            }
        } else {
            if (mpeg_skip_macroblock(dec, pmv, &motion_type, field_select, &mb_type) == 0) {
                dec->error = 0;
                return 2;
            }
        }
        if (mpeg_motion_comp_start(dec, mb_address, mba_increment, mb_type, motion_type, pmv, field_select, dmvector) == 0) {
            dec->error = 0;
            return 2;
        }
        if (mb_address != 0) {
            mpeg_do_motion_compensation(dec, dec->cur_buffer ^ 1);
        }
        mb_address++;
        dec->cur_buffer ^= 1;
        mba_increment--;
    }
}
