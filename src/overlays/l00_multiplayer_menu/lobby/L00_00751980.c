#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x40];
    s32 online;
} Friend;

typedef struct {
    u8 pad0[0x5C];
    void *friends;
} Session;

typedef struct {
    s32 f0;
    s32 f4;
    s32 id;
    char name[0xF];
    char text[0x185];
} Message;

extern void *mp_menu_manager;
extern char D_00221368[];
extern char D_002213A0[];
extern Session *mp_session;
extern u32 libc_strlen(const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern char *text_get(s32);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, s32, s32, f32, s32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_00751828(s32, char *);
extern Friend *func_L00_007766E8(void *, s32);

/* Tells whether the player with an id is on a friend list and online. */
static __inline__ u8 is_online(void *friends, s32 id)
{
    Friend *found = func_L00_007766E8(friends, id);
    u8 result;

    return result = found != 0 && found->online != 0;
}

/* Shows a message from another player and sends the reply that is typed, or tells that the player has left. */
s32 func_L00_00751980(s32 shown, Message *message)
{
    s32 result = 0;
    void *ui = mp_menu_manager;
    void *friends = mp_session->friends;

    if (shown != 0) {
        char text[0x100];
        char reply[0x180];
        char left[0x100];
        f32 scale;

        libc_sprintf(text, D_002213A0, message->name, message->text);
        scale = 0.6f;
        if (mp_menu_show_message_box(ui, text_get(0xFE0), text, 0xC0, 0, 0, scale, 0) == 0x40) {
            reply[0] = 0;
            if (func_L00_00719B80(ui, text_get(0xFE1), reply, 0, 0x2F, 0, 0, 0, 1) != 2 && libc_strlen(reply) != 0) {
                if (is_online(friends, message->id)) {
                    func_L00_00751828(message->id, reply);
                } else {
                    libc_sprintf(left, text_get(0x3414), message->name);
                    mp_menu_show_message_box(ui, D_00221368, left, 4, 0, 0, scale, 0);
                }
            }
        }
        result = 2;
    }
    return result;
}
