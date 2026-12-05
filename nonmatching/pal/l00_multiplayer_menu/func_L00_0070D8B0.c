/* cflags: -fno-expensive-optimizations */
/* PAL SCES_532.85 near miss.
 * BYTES 4/336 (1 word differs). One instruction differs at +0xE0. The emitted register move and the retail
 * stack-relative add pass the same message pointer. All 11 relocations match.
 * Validates the request and builds either a short tagged message or a general request record. The local
 * definition of D_L00_00220AB8 reproduces GP access for this isolated probe. It starts at -1 in PAL and the
 * initializer at 0070CF40 updates it. Both routines need a shared storage owner before integration.
 * Run python3 tools/check_func.py --version pal func_L00_0070D8B0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0070D8B0.c --diff.
 */
#include "common.h"

#include "pal/global_002234A4.h"
#include "pal/request_761c88.h"

typedef struct {
    u8 pad00[0x34];
    const char *f34;
    u8 pad38[0x28];
    s32 f60;
    u8 pad64[4];
    s32 f68;
} RequestContext;

typedef struct {
    char f0[15];
    u8 fF;
    char f10[384];
} RequestPacket;

extern void *func_L00_00709A50(u32);
extern s32 func_L00_00709AB8(u8 *);
extern s32 func_L00_007771D8(s32, s32);
extern s32 func_L00_0077CD30(s32, s32, s32, u8 *, s32);
extern void func_0011AFC8(char *, const char *, u32);
extern s32 func_0011AB04(const char *);

s32 D_L00_00220AB8 = -1;

s32 func_L00_0070D8B0(PalRequest761C88 *request) {
    char shortcut[0x40];
    u8 packet[0x190];
    u32 result = 0;
    RequestContext *ctx = (RequestContext *)D_002234A4;
    u8 *descriptor;
    s32 short_handle;

    short_handle = ctx->f60;
    descriptor = func_L00_00709A50(request->word_00);

    if (descriptor != NULL) {
        if (request->word_04 == 0 && request->word_00 == D_L00_00220AB8) {

            s32 tag = func_L00_00709AB8(descriptor);
            result = (u32)(shortcut + 1);
            shortcut[0] = tag;
            func_0011AFC8((char *)result, request->text_1b, 0x3F);
            ((char *)result)[0x3E] = 0;
            result = func_L00_007771D8(short_handle, (s32)shortcut);
        } else {
            const char *name = ctx->f34 + 4;
            s32 handle = ctx->f68;
            s32 length;
            u8 *record;

            result = (u32)packet;
            func_0011AFC8((char *)result, name, 0xE);
            ((char *)result)[0xE] = 0;
            packet[0xF] = func_L00_00709AB8(descriptor);
            result = (u32)(packet + 0x10);
            func_0011AFC8((char *)result, request->text_1b, 0x17F);
            ((char *)result)[0x17F] = 0;
            record = packet;
            length = func_0011AB04(record + 0x10) + 0x11;

            if (request->word_04 == 1) {
                result = func_L00_0077CD30(handle, 1, request->word_08, record, length);
            } else if (request->word_04 == 0) {
                result = func_L00_0077CD30(handle, 0, request->word_08, record, length);
            } else {
                result = 0;
            }
        }
    }

    return result;
}
