#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/request_761c88.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Session {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x20];
    s32 *x34;
    u8 pad38[0x30];
    u8 *x68;
} Session;

extern s32 D_L00_00220AB8;
extern const char *func_0045E850(s32 id);
extern char *libc_strncpy(char *, char *, s32);
extern char *libc_strcpy(char *, const char *);
extern s32 mp_news_check_text(u8 *arg0, u8 *arg1, s32 arg2);
extern s32 func_L00_0070D8B0(PalRequest761C88 *request);
extern void func_L00_0070D3B0(s32, PalRequest761C88 *, s32);
extern s32 func_L00_007697C0(s32 identifier);

/* Retries `mp_news_check_text` on name behind error dialogs, then sends a request for it via func_L00_0070D8B0. */
s32 func_L00_0070E0C8(char *name, s32 mode, s32 value)
{
    Session *session = D_002234A4;
    s32 *player = session->x34;
    struct Context *context = mp_menu_manager;
    u8 *names = session->x68;
    s32 done = 0;
    s32 result = 0;
    s32 state;
    PalRequest761C88 request;

    while (done == 0 && result == 0) {
        result = mp_news_check_text(names, (u8 *)name, 0);
        if (result == 0) {
            state = session->x10;
            session->x10 = 0;
            if (state == 3) {
                done = 1;
                func_L00_0071D890(context, (s32)func_0045E850(0x3114), (s32)func_0045E850(0x3115), 4,
                                  func_L00_0071DD50, 0, 0.6f, 0);
            } else if (func_L00_0071D890(context, (s32)func_0045E850(0x2ED6), (s32)func_0045E850(0x3430), 0x18,
                                         func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
                done = 1;
            }
        }
    }

    if (result != 0) {
        request.word_00 = D_L00_00220AB8;
        request.word_04 = mode;
        if (mode == 1) {
            request.word_08 = value;
        }
        libc_strncpy(request.text_1b, name, 0x180);
        done = 0;
        request.text_1b[0x17F] = 0;
        do {
            result = func_L00_0070D8B0(&request);
            if (result == 0) {
                if (func_L00_0071D890(context, (s32)func_0045E850(0x2ED6), (s32)func_0045E850(0x3430), 0x18,
                                      func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
                    done = 1;
                }
            } else {
                if (mode == 0) {
                    request.word_08 = player[0];
                    libc_strcpy(request.text_0c, (char *)(player + 1));
                    func_L00_0070D3B0(0, &request, 0);
                }
                done = 1;
            }
        } while (done == 0);
        if (result != 0) {
            func_L00_007697C0(0xC3);
        }
    }
    return result;
}
