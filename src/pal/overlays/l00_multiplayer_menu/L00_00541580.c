/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    void *error;
} PalPromptStreams;

extern PalPromptStreams *D_00163EF4__pal;
extern s8 D_L00_004B0538[];
extern const char D_L00_004B0550[];
extern s32 func_L00_00548028(void);
extern s32 func_L00_00548040(s32, s32, s8 *, s32);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011AB04(const char *);
extern s32 func_0011C978(void *, const char *, ...);

s32 func_L00_00541580(char *buffer, s32 capacity, s32 verify)
{
    s32 length;
    s8 *prompt = (s8 *)func_L00_00548028();
    if (prompt == NULL) {
        prompt = D_L00_004B0538;
    }
    for (;;) {
        if (func_L00_00548040((s32)buffer, capacity, prompt, verify) != 0) {
            func_L00_004F89C8(9, 0x77, 0x6D, 0, 0);
            func_0011A518(buffer, 0, capacity);
            return -1;
        }
        length = func_0011AB04(buffer);
        if (length >= 4) {
            return length;
        }
        func_0011C978(D_00163EF4__pal->error, D_L00_004B0550, 4);
    }
}
