#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    u8 *f4;
    s32 f8;
    s32 fC;
} Type1;

typedef struct {
    u8 pad0[0x225];
    u8 f225;
    u8 pad226[0x3F];
    u8 f265;
} Type2;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 func_00161638(s32 arg0, s32 arg1);
extern s32 func_00161970(void);
extern s32 func_00162CA0(void *request, s32 param_a, s32 param_b, s32 param_c);

extern Type2 online_session_state[];
extern s32 D_0021DF60;
extern s32 D_2120D8[];
extern u8 D_21B2B0[];

s32 D_0021E09C = 0;
void *D_0021E0A4 = 0;
s32 D_0021E0D4 = 0;

/* Record callback of the voice stream: in mode 1 compresses captured speech until at least 0x20
   bytes are ready and copies them out, otherwise passes the buffer to func_00161638; the
   request's last word gets the length. */
void func_00162540(Type1 *request) {
    s16 sp0;
    s32 mode;
    u8 *out;
    s32 count;
    s32 len;
    s32 pcm;
    s32 encoded;

    if (request == NULL || online_session_state[0].f265 == 0) {
        return;
    }
    request->fC = 0;
    mode = D_2120D8[0];
    request->f0 = mode;
    if (mode == 1) {
        out = request->f4;
        count = (D_0021DF60 == 0x1E) + 1;
        len = D_0021E0D4;
        while (--count != -1 && len < 0x20) {
            sp0 = 0;
            pcm = func_00161970();
            if (pcm != 0) {
                encoded = func_00162CA0(D_0021E0A4, pcm, (s32)(D_21B2B0 + D_0021E0D4), (s32)&sp0);
                D_0021E09C = sp0;
                if (sp0 != 0) {
                    D_0021E0D4 += encoded;
                }
            }
            len = D_0021E0D4;
        }
        if (len < 0x20) {
            online_session_state[0].f225 = 1;
            return;
        }
        libc_memcpy(out, D_21B2B0, len);
        request->fC = D_0021E0D4;
        online_session_state[0].f225 = 1;
        D_0021E0D4 = 0;
    } else {
        request->fC = func_00161638((s32)request->f4, request->f8);
    }
}
