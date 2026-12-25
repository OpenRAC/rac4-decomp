/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void voice_write_bits(void *arg0, u8 arg1, s16 arg2);
extern s16 voice_pack_bit_widths[];

typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Params;

typedef struct {
    char pad0[0x3C];
    s32 f3C;
    s32 f40;
} Obj;

/* Sets up a bit writer on the output buffer and writes the seventeen frame codes with their
   table widths. */
void voice_pack_frame(u8 *codes, s32 buffer, s32 byte_pos, s32 bit_pos, s32 limit, u16 flag) {
    Params writer;
    u8 *src;
    s16 *widths = voice_pack_bit_widths;
    s32 i;

    writer.f4 = limit;
    writer.f10 = byte_pos;
    writer.f14 = bit_pos;
    writer.f0 = buffer;
    ((Obj *)codes)->f40 = flag;
    ((Obj *)codes)->f3C = 0;
    src = codes;
    for (i = 0x10; i >= 0; i--) {
        voice_write_bits(&writer, *src, *widths);
        src += 4;
        widths++;
    }
}
