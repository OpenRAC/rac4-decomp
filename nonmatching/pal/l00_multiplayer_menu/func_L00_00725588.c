/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE ours 280 / disc 284. The shared success exits and dialog argument
 * setup are scheduled differently. A missing panel allows the dialog.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00725588 nonmatching/pal/l00_multiplayer_menu/func_L00_00725588.c --diff
 */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_confirmation.h"
#include "pal/multiplayer_menu.h"

extern const char D_L00_00220F08[];
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern const char *func_0045E850(s32);

typedef struct {
    s32 status;
    u8 pad04[0x2C];
    u8 pending;
} MenuProfileView;

typedef struct {
    u8 pad00[0x3C];
    MenuProfileView *profile;
} MenuRootView;

typedef struct {
    PalConfirmationContext confirmation;
    s32 pending_profile;
} MenuProfileDialog;

static inline PalConfirmationPanel *visible_panel(PalConfirmationContext *context)
{
    PalConfirmationPanel *panel = context->panel;
    if (panel == NULL)
        return NULL;
    return panel->visible == 1 ? panel : NULL;
}

/* Gate the menu object: clear a pending prompt, or open the 0x1732 dialog. */
s32 func_L00_00725588(PalMultiplayerMenu *object)
{
    u8 *obj = (u8 *)object;
    MenuRootView *menu = D_002234A4;
    MenuProfileDialog *ctx = (MenuProfileDialog *)D_00220DD4;
    MenuProfileView *row = menu->profile;
    PalConfirmationPanel *kept;

    if (obj[0x390] != 0) {
        kept = visible_panel(&ctx->confirmation);
        if (kept == NULL) {
            obj[0x390] = 0;
            ctx->confirmation.pending_state = 0x1B;
            goto accepted;
        }
    }
    if (row->pending != 0) {
        kept = visible_panel(&ctx->confirmation);
        if (kept != NULL)
            return 1;
        ctx->pending_profile = 8;
        goto accepted;
    }
    if (row->status >= 0) {
        return 0;
    }
    kept = visible_panel(&ctx->confirmation);
    if (kept != NULL) {
        return 1;
    }
    func_L00_00719A28(ctx, (s32)func_0045E850(0x1732), (s32)D_L00_00220F08, 4, 0, 0, 0, 0.6f);
    ctx->confirmation.pending_state = 0x2A;
accepted:
    return 1;
}
