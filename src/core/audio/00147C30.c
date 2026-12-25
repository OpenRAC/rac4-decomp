/* cflags: -fno-opt-stack */
#include "common.h"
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
extern void func_00147810(s32);
extern void func_00147B00(void *, s32, s32);
extern void func_00147B68(void);
extern s32 func_001481C0(void *, void *, s32);
extern s32 voice_vu_mode[];
extern s32 D_0016F810[];
extern void * D_0016F820[];
extern s32 D_0019FA40[];
extern s32 D_0019FF50[];
extern s32 D_001A0000[];
extern s32 D_001A0004[];

/* Load the decoder's VU program once, in mode 4, with its scratchpad table and work area, then
 * copy the buffer of voice into its work area. Return 0. */
s32 func_00147C30(Voice *voice) {
    if (voice_vu_mode[0] == 4) {
        func_00147810(D_0016F810[0]);
        func_00147B00(D_0019FA40, 0x70003210, D_001A0000[0]);
        func_001481C0(D_0016F820[0], D_0019FF50, D_001A0004[0]);
        func_00147B68();
        D_0016F810[0] = 1;
    }
    func_001481C0(voice->buffer->dest, voice->buffer->source, 0x3210);
    return 0;
}
