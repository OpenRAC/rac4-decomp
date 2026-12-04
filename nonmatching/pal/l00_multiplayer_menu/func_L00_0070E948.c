/* PAL SCES_532.85 near miss.
 * BYTES 3/280 (3 words differ). The three GP stores at +0xCC to +0xD4 are reordered. The decoded opcodes,
 * registers and destination addresses of the three stores agree when compared by destination.
 * Parses three fields from a matching request, caches them and formats the localized response. The updated
 * draft reaches 280 bytes. The local GP definitions are standalone probes for instruction selection. Pending
 * IDs at 00220B00, 00220B04 and 00220B08 already have a shared owner in L00_0070EBD0.c. Reconcile all GP
 * definitions and initial values before integration.
 * Run python3 tools/check_func.py --version pal func_L00_0070E948
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0070E948.c --diff.
 */
#include "common.h"
#include "pal/request_761c88.h"
#include "pal/global_002234A4.h"

typedef struct {
    s32 id;
    char name[1];
} MenuPeer;

typedef struct {
    u8 pad00[0x3C];
    MenuPeer *peer;
} MenuPeerState;

s32 D_L00_00220AF4 = -1;
s32 D_L00_00220AF8 = -1;
s32 D_L00_00220B00 = -1;
s32 D_L00_00220B04 = -1;
s32 D_L00_00220B08 = -1;
u8 D_L00_00220B0D = 0;
extern s8 D_L00_00220B28[];
extern s8 D_L00_003F3E78[];
extern const char *func_0045E850(s32);
extern s32 func_0011D920(s8 *, s8 *, ...);
extern s32 func_0011D9A8(s8 *, s8 *, ...);
extern void func_L00_0070ECB0(void);

s32 func_L00_0070E948(s32 mode, PalRequest761C88 *request) {
    s32 first, second, third;
    s32 result = 2;
    s32 previous;

    if (mode == 1) {
        func_L00_0070ECB0();
        goto done;
    }
    if (((MenuPeerState *)D_002234A4)->peer->id != -1) {
        s32 waiting = 0;
        previous = D_L00_00220AF8;
        if (previous != -1) {
            waiting = 0 < (u32)~D_L00_00220AF4;
        }
        if ((u8)waiting && request->word_08 == previous) {
            if (func_0011D9A8((s8 *)request->text_1b, D_L00_00220B28, &first, &second, &third) == 3) {
                const char *text;
                s8 *output = D_L00_003F3E78;
                D_L00_00220B08 = first;
                D_L00_00220B00 = third;
                result = 0;
                D_L00_00220AF8 = -1;
                D_L00_00220B04 = second;
                D_L00_00220AF4 = -1;
                D_L00_00220B0D = 1;
                text = func_0045E850(0x3449);
                func_0011D920(output, (s8 *)text, request->text_1b + 0x1B);
            }
        }
    }
done:
    return result;
}
