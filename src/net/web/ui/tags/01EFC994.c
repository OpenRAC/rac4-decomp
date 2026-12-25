/* cflags: @ee296 @eeas -Os -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Voice {
    u8 pad0[0xB0];
    struct {
        u8 pad0[0x7C];
        f32 (*f7C)(struct Voice *, s32, s32);
    } *fB0;
    u8 padB4[4];
    char fB8[0x208];
    s32 f2C0;
    u8 pad2C4[0x18];
    s32 f2DC;
    s32 f2E0;
    u8 pad2E4[0x200];
    f32 f4E4;
} Voice;

extern s32 utf8_next_char_offset(char *, s32);

/* Steps both ends of the search back for as long as the measure lies above the limit. */
void func_01EFC994(Voice *voice) {
    f32 measure = voice->fB0->f7C(voice, voice->f2DC, voice->f2C0);

    while (measure > voice->f4E4) {
        voice->f2DC = utf8_next_char_offset(voice->fB8, voice->f2DC);
        voice->f2E0 = utf8_next_char_offset(voice->fB8, voice->f2E0);
        measure = voice->fB0->f7C(voice, voice->f2DC, voice->f2C0);
    }
}
