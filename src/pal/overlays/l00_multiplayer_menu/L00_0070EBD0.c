#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/request_761c88.h"

typedef struct ConfirmationPanel ConfirmationPanel;

typedef struct {
    u8 pad00[0x144];
    s32 (*status)(ConfirmationPanel *);
} ConfirmationMethods;

struct ConfirmationPanel {
    u8 pad00[0x58];
    ConfirmationMethods *methods;
};

typedef struct {
    u8 pad00[0x108];
    ConfirmationPanel *panel;
    u8 pad10C[0xC];
    s32 pendingState;
} ConfirmationContext;

typedef struct {
    s32 id;
    char name[1];
} MenuPeer;

typedef struct {
    u8 pad00[0x3C];
    MenuPeer *peer;
} MenuPeerState;

extern const char *func_0045E850(s32 id);
extern void func_L00_0070B098(void);
extern s32 func_0011D920(s8 *destination, s8 *format, ...);
extern s32 func_L00_0070D8B0(PalRequest761C88 *request);

extern char D_L00_00220B38[];
extern u8 D_L00_003F3D78[];
extern s32 D_L00_003F3D58[];
extern s8 D_L00_004B7130[];

s32 D_L00_00220AFC = -1;
s32 D_L00_00220B00 = -1;
s32 D_L00_00220B04 = -1;
s32 D_L00_00220B08 = -1;
u8 D_L00_00220B10 = 0;

/* Handle the response to the peer confirmation and queue the panel state. */
void func_L00_0070EBD0(void)
{
    ConfirmationContext *ctx = (ConfirmationContext *)D_00220DD4;
    const char *text = func_0045E850(0x33E9);
    s32 result = func_L00_0071D890(ctx, (s32)text, (s32)D_L00_003F3D78, 3, NULL, 0, 0.6f, 0);

    if (result == 1) {
        ConfirmationPanel *panel;
        char *label = D_L00_00220B38;

        D_L00_00220B10 = result;
        text = func_0045E850(0x33EA);
        func_L00_0071D890(ctx, (s32)label, (s32)text, 4, NULL, 0, 0.6f, 0);
        panel = ctx->panel;
        if (panel->methods->status(panel) != 12) {
            ctx->pendingState = 12;
        }
    } else {
        func_L00_0070B098();
    }
}

/* Format and submit the peer request before updating the cached peer fields. */
void func_L00_0070EE10(s32 first, s32 second)
{
    PalRequest761C88 request;
    MenuPeer *peer;
    s32 id;
    s32 reset = -1;

    request.word_08 = D_L00_00220AFC;
    request.word_00 = D_L00_003F3D58[1];
    request.word_04 = 1;
    peer = ((MenuPeerState *)D_002234A4)->peer;
    id = peer->id;
    func_0011D920((s8 *)request.text_1b, D_L00_004B7130, first, second, id, peer->name);
    func_L00_0070D8B0(&request);

    D_L00_00220AFC = reset;
    D_L00_00220B00 = id;
    D_L00_00220B08 = first;
    D_L00_00220B04 = second;
    D_L00_00220B10 = 0;
}
