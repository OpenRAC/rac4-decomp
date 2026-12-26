#include "common.h"
#include "pal/global_0021DE54.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Page Page;
typedef struct {
    u8 pad00[0x18];
    s32 (*input)(Page *, s32);
    u8 pad1C[0x15C - 0x1C];
    void (*fallback)(Page *, s32);
} PageMethods;
struct Page {
    u8 pad00[0xC];
    Page *next;
    u8 pad10[0x48];
    PageMethods *methods;
    u8 pad5C[0x4C];
    u8 modal, alternate;
};
struct Context {
    u8 pad00[0x108];
    Page *page;
    u8 pad10C[4];
    s32 timer;
    u8 blocked;
    u8 pad115[3];
    s32 pending;
};
typedef struct {
    u8 pad00[0x14];
    s32 message;
} Session;

struct Context *mp_menu_manager = NULL;
extern s32 online_session_state_pal[];
extern u8 D_L00_00220DE0;
extern s32 mp_menu_pad_event(struct Context *, struct Flags *);
extern s32 func_0015C818(void);
extern void func_L00_0071A200(char *);
extern s32 func_L00_00709E20(s32);
extern void mp_lobby_update(void);
extern void mp_menu_change_page(struct Context *);
extern s32 gui_context_select(s32);
extern s32 net_set_last_result_pal(void);
extern void net_set_last_result(s32);
extern s32 ez_net_ctl_get_status(void *, s32, s32);
extern const char *text_get(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, f32, s32);
extern void mp_lobby_log_out(void);

static inline Page *modalPage(struct Context *ctx)
{
    Page *p = ctx->page;
    Page *modal = NULL;
    if (p) {
        if (p->modal != 1) p = NULL;
        modal = p;
    }
    return modal;
}

/* Runs the menu for a frame: hands the input to the open page, updates the pages behind it and reports a lost
 * connection after 120 frames. */
void mp_menu_manager_update(struct Context *ctx)
{
    s32 action = mp_menu_pad_event(ctx, first_player_pad);
    s32 used = 0;
    Page *p;
    s32 message;

    if (!modalPage(ctx)) {
        if (func_0015C818()) func_L00_0071A200((char *)ctx);
        used = func_L00_00709E20(action);
        mp_lobby_update();
        mp_menu_change_page(ctx);
    } else {
        func_L00_00709E20(0);
        mp_lobby_update();
    }
    if (ctx->page) {
        if (!used) {
            if (ctx->page->alternate == 1) gui_context_select(4);
            if (!ctx->page->methods->input(ctx->page, action))
                ctx->page->methods->fallback(ctx->page, action);
            if (ctx->page->alternate == 1) gui_context_select(0);
        }
        for (p = ctx->page->next; p; p = p->next) {
            if (p->alternate == 1) gui_context_select(4);
            p->methods->input(p, 0);
            if (p->alternate == 1) gui_context_select(0);
        }
    }
    if (!mp_menu_manager) return;
    message = ((Session *)mp_session_pal)->message;
    ((Session *)mp_session_pal)->message = 0;
    if (!message && !online_session_state_pal[0x2C4 / 4] && !net_set_last_result_pal()) {
        ctx->timer = 0;
    } else if (!ctx->blocked) {
        if (online_session_state_pal[0x2C4 / 4] == 2 || message == 8 || message == 2) {
            if (++ctx->timer > 120 && !modalPage(ctx)) {
                u8 reply[64];
                char text[64];
                s32 result;
                ctx->timer = 0;
                ez_net_ctl_get_status(reply, (s32)text, 64);
                D_L00_00220DE0 = 1;
                result = mp_menu_show_message_box(ctx, (s32)text_get(0x2ED6), (s32)text_get(0x1189), 0x20, 0, 0, 0.6f, 0);
                D_L00_00220DE0 = 0;
                if (result == 0x20) {
                    mp_lobby_log_out();
                    ctx->pending = 14;
                    return;
                }
                online_session_state_pal[0x2C4 / 4] = 0;
                net_set_last_result(0);
                ctx->timer = 0;
            }
        } else if (message == 0 || message == 0x48 || message == 0x38) {
            used = 0; /* no further use, but the codes are compared */
        }
    }
    mp_menu_change_page(ctx);
}
