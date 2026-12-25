#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

struct Context {
    u8 pad00[0x100];
    void *menu;
};

typedef struct {
    u8 pad00[0x68];
    s32 status;
} Account;

typedef struct {
    u8 pad00[0x34];
    Account *account;
    u8 *service, *profile;
    u8 pad40[0xC];
    u8 *f4C;
    u8 pad50[0x18];
    u8 *f68;
} Session;

typedef struct { u8 f0[0x10]; char f10[0x13]; u8 f23; u8 pad24[0x1BC]; } Slot;
extern Slot D_001DFE0D[];
u8 D_L00_00220A98 = 1;
extern void *libc_memset(void *, s32, s32);
extern u32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, u32);
extern void func_L00_005C9B98(s32, s32);
extern const char *func_0045E850(s32);
extern s32 func_L00_0070CB28(u8 *, char *);
extern void func_L00_007092B0(void);
extern void func_L00_0070A5F8(void);
extern void func_L00_00711260(void);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, f32, s32);
extern void func_L00_0071EA40(void *, s32);
extern s32 func_L00_0071AC10(void *);
extern s32 mp_account_sign_in(Account *, u8 *, char *, s32 *);
extern s32 func_L00_007665A0(u8 *);
extern s32 func_L00_0076CA60(u8 *, s32);
extern s32 func_L00_00776038(u8 *);
extern s32 func_L00_007819A8(u8 *);
extern s32 func_L00_0077CCD8(s32, s32);

/* Logs in with the profile of slot INDEX: the stored password when the slot keeps one, else the one typed in now. A failed
 * login shows its message; with RETRY a new password can be entered. Returns 1 when logged in. */
s32 func_L00_0070C718__pal(s32 index, s32 retry)
{
    char text[16];
    s32 out;
    u8 *entry = (u8 *)&D_001DFE0D[index];
    struct Context *ctx = mp_menu_manager;
    s32 result = 1;
    s32 finished;

    libc_memset(text, 0, sizeof(text));
    if (D_001DFE0D[index].f23 & 1) {
        libc_strncpy(text, D_001DFE0D[index].f10, 15);
    } else {
        do {
            void *menu = mp_menu_manager->menu;
            s32 previous = func_L00_0071AC10(menu);
            s32 action;
            finished = 1;
            action = func_L00_0071D9E8(ctx, func_0045E850(0x1183), text, 0, 16, 1, 0, NULL, 1);
            func_L00_0071EA40(menu, previous);
            if (action == 2 || !libc_strlen(text)) {
                if (mp_menu_show_message_box(ctx, 0, (s32)func_0045E850(0x1B9E), 20, 0, 0, 0.6f, 0) == 16)
                    result = 0;
                else finished = 0;
            }
        } while (!finished);
    }
    if (result) {
        s32 *output = &out;
        s32 complete;
        do {
            result = mp_account_sign_in(((Session *)D_002234A4)->account, entry, text, output);
            complete = 1;
            if (result) {
                Session *s = D_002234A4;
                func_L00_007819A8(s->f68);
                func_L00_0077CCD8((s32)s->f68, 10);
                func_L00_0076CA60(s->profile, 1);
                func_L00_007665A0(s->service);
                func_L00_00776038(s->f4C);
                func_L00_007092B0();
                func_L00_0070A5F8();
                func_L00_00711260();
                func_L00_005C9B98(index, 0);
            } else if (D_L00_00220A98) {
                const char *title;
                switch (((Session *)D_002234A4)->account->status) {
                case -998:
                    mp_menu_show_message_box(ctx, 0, (s32)func_0045E850(0x12D5), 4, 0, 0, 0.6f, 0);
                    if (retry && mp_menu_show_message_box(ctx, 0, (s32)func_0045E850(0xF61), 3, 0, 0, 0.6f, 0) == 1) {
                        if (func_L00_0070CB28(entry, text)) complete = 0;
                    }
                    break;
                case -978:
                    mp_menu_show_message_box(ctx, 0, (s32)func_0045E850(0x1CA9), 4, 0, 0, 0.6f, 0);
                    break;
                case -997:
                    mp_menu_show_message_box(ctx, 0, (s32)func_0045E850(0x12D6), 4, 0, 0, 0.6f, 0);
                    break;
                case -972:
                case -953:
                    title = func_0045E850(0x12CF);
                    mp_menu_show_message_box(ctx, (s32)title, (s32)func_0045E850(0x38BC), 4, 0, 0, 0.6f, 0);
                    break;
                default:
                    title = func_0045E850(0x2ED6);
                    mp_menu_show_message_box(ctx, (s32)title, (s32)func_0045E850(0xF78), 4, 0, 0, 0.6f, 0);
                }
            }
        } while (!complete);
    }
    return result;
}
