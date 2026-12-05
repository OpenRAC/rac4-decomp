/* PAL SCES_532.85 near miss.
 * SIZE ours 268 / disc 272. Inlining the pending check loses its byte mask and changes predicate temporaries.
 * The visible-panel guard and the dialog argument order match.
 * The older archived call uses an obsolete dialog signature and fails to compile against the current header.
 * The new comparison reports 11 displaced positional relocation checks. All nine GP operations independently
 * match the retail opcode and address, and all five retail JAL targets are confirmed. The removal call uses
 * canonical func_L00_0070A010, mapped to PAL L00 0070DDF8.
 * The definitions below model GP access for this standalone probe. L00_0070EBD0.c already owns the pending
 * IDs and force flag. Integration needs one shared owner for each of these globals with the PAL initial
 * values preserved.
 * Run python3 tools/check_func.py --version pal func_L00_0070E838
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0070E838.c --diff.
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

extern s32 D_L00_003F3D58[7];
s32 D_L00_00220AFC = -1;
s32 D_L00_00220B04 = -1;
s32 D_L00_00220B08 = -1;
u8 D_L00_00220B0C = 0;
u8 D_L00_00220B10 = 0;
extern s8 D_L00_004B7130[], D_L00_00220B28[];
extern s8 D_L00_003F3E78[];
extern const char *func_0045E850(s32);
extern s32 func_0011D920(s8 *, s8 *, ...);
extern s32 func_0011D9A8(s8 *, s8 *, ...);
extern s32 func_L00_0070D8B0(PalRequest761C88 *);
extern void func_L00_0070ECB0(void);
extern void func_L00_0070A010(s32, s32);

#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"

typedef struct {
    u8 pad00[0xA8];
    u8 visible;
} ConfirmationPanel;

struct Context {
    u8 pad00[0x108];
    ConfirmationPanel *panel;
};

static inline ConfirmationPanel *active_panel(struct Context *ctx)
{
    ConfirmationPanel *panel = ctx->panel;
    ConfirmationPanel *active = NULL;

    if (panel != NULL) {
        if (panel->visible != 1) {
            panel = NULL;
        }
        active = panel;
    }
    return active;
}
static inline u8 pending_confirmation(void)
{
    u8 pending = 0;
    if (D_L00_00220B08 != -1) {
        pending = (u8)(D_L00_00220B04 != -1);
    }
    return pending;
}
s32 func_L00_0070E838(s32 mode, PalRequest761C88 *request) {
    struct Context *ctx = D_00220DD4;
    ConfirmationPanel *panel;

    s8 message[256];

    if (mode == 0 || active_panel(ctx) != NULL) {
        return 1;
    }

    if (D_L00_00220B10 == 0) {

        if (!pending_confirmation()) {
            goto clear_request;
        }
    }
    {
        const char *text = func_0045E850(0x362F);
        func_0011D920(message, (s8 *)text, request->text_1b);
        text = func_0045E850(0x3630);
        func_L00_0071D890(ctx, (s32)text, (s32)message, 4, NULL, 0, 0.6f, 0);
        D_L00_00220B10 = 0;
        D_L00_00220B04 = -1;
        D_L00_00220B08 = -1;
        return 2;
    }
clear_request:
    func_L00_0070A010(D_L00_003F3D58[0], request->word_08);
    if (D_L00_00220AFC == request->word_08) {
        D_L00_00220B0C = 0;
    }
    return 2;
}
