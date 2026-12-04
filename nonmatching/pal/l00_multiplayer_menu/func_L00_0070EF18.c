/* PAL SCES_532.85 near miss.
 * SIZE ours 452 / disc 444. Clears the complete request before submitting it. The initialization changes the
 * code size and displaces the relocation checks.
 * The request sender reads offsets +0x68 through +0x74 and copies both fixed buffers. The retained draft
 * initializes all of those bytes before formatting and submitting kind 8. The result ticket is written by the
 * sender when its output pointer is present. The nine original retail calls independently match in order
 * after the candidate's extra clearing call.
 * Run python3 tools/check_func.py --version pal func_L00_0070EF18
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0070EF18.c --diff.
 */
#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"

typedef struct PalMenuRequestText {
    char text[0x40];
    char detail[0x20];
    s32 f60;
    s32 kind;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} PalMenuRequestText;

typedef struct {
    s32 id;
} Peer;

typedef struct {
    u8 pad00[0x3C];
    Peer *peer;
    u8 pad40[0x20];
    u8 *service;
} PeerState;

extern s8 D_L00_00220B40[];
extern char D_L00_00220B38[];
extern u8 D_L00_00220AE0;
extern s32 D_L00_00220AE4;
extern void *func_0011A518(void *destination, s32 fill, u32 count);
extern s32 func_0011D920(s8 *destination, s8 *format, ...);
extern const char *func_0045E850(s32 id);
extern s32 func_L00_0077C8F8(u8 *state, PalMenuRequestText *info, s32 *out);
extern s32 func_L00_0077CB80(u8 *state, s32 id, const char *text, s32 mode);

/* Submit a peer request and let the dialog response control retries. */
s32 func_L00_0070EF18(void)
{
    PalMenuRequestText info;
    PeerState *state = D_002234A4;
    s32 done = 0;
    s32 invalid = -1;
    s32 confirmed = 1;
    s32 result;
    s32 ticket;
    struct Context *menu;
    u8 *service = state->service;
    const char *label;
    const char *text;

    func_0011A518(&info, 0, sizeof(info));
    info.kind = 8;
    info.f60 = 0x50;
    menu = D_00220DD4;
    func_0011D920((s8 *)info.text, D_L00_00220B40, state->peer->id);

    do {
        result = func_L00_0077C8F8(service, &info, &ticket);
        if (result != 0 || ticket != invalid) {
            result = 1;
            done = 1;
        } else {
            label = func_0045E850(0x2ED6);
            text = func_0045E850(0x1303);
            if (func_L00_0071D890(menu, (s32)label, (s32)text, 24, NULL, 0, 0.6f, 0) == 16) {
                done = confirmed;
            }
        }
    } while (done == 0);

    if (result != 0) {
        service[0x168] = 0;
        D_L00_00220AE0 = 0;
        D_L00_00220AE4 = 0;
        do {
            result = func_L00_0077CB80(service, ticket, D_L00_00220B38, 0);
            done = 1;
            if (result == 0) {
                label = func_0045E850(0x2ED6);
                text = func_0045E850(0x1305);
                if (func_L00_0071D890(menu, (s32)label, (s32)text, 24, NULL, 0, 0.6f, 0) == 8) {
                    done = 0;
                }
            }
        } while (done == 0);
    }
    return result;
}
