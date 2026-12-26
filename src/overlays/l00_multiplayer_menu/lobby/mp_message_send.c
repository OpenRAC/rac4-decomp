#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 id;
    s32 kind;
    s32 target;
    u8 pad0C[0xF];
    char text[1];
} Message;

typedef struct {
    char name[0xF];
    u8 status;
    char text[0x180];
} Request;

typedef struct {
    u8 status;
    char text[0x3F];
} Note;

typedef struct {
    u8 pad00[0x34];
    u8 *profile;
    u8 pad38[0x28];
    s32 news;
    u8 pad64[4];
    s32 service;
} Lobby;

extern void *mp_message_type_get(u32);
extern s32 mp_message_type_letter(void *);
extern s32 mp_channel_send_chat(s32, s32);
extern s32 func_L00_0077CD30(s32, s32, s32, u8 *, s32);
extern char *libc_strncpy(char *, const char *, u32);
extern s32 libc_strlen(char *);
extern u8 *mp_session;
s32 D_00220A08 = 0xffffffff;

/* Hands the finished request to the service, when the message is of a kind that is sent on. */
static inline void send_request(s32 service, Message *message, Request *request, s32 length, s32 *result) {
    if (message->kind == 1) {
        *result = func_L00_0077CD30(service, 1, message->target, (u8 *)request, length);
    } else {
        *result = 0;
        if (message->kind == 0) {
            *result = func_L00_0077CD30(service, 0, message->target, (u8 *)request, length);
        }
    }
}

/* Sends a private message to a looked-up player: as a note to the news service when it is addressed to
 * the local id, else as a chat request (to all or to the target). Returns the service's answer. */
s32 mp_message_send(Message *message) {
    s32 result = 0;
    Lobby *lobby = (Lobby *)mp_session;
    s32 news = lobby->news;
    void *player = mp_message_type_get(message->id);

    if (player != 0) {
        char *text;

        if (message->kind == 0 && message->id == D_00220A08) {
            Note note;

            note.status = mp_message_type_letter(player);
            text = note.text;
            libc_strncpy(text, message->text, 0x3F);
            text[0x3E] = 0;
            result = mp_channel_send_chat(news, (s32)&note);
        } else {
            Request request;
            char *name;
            s32 service;
            s32 length;

            name = (char *)lobby->profile + 4;
            service = lobby->service;
            text = request.name;
            libc_strncpy(text, name, 0xE);
            text[0xE] = 0;
            request.status = mp_message_type_letter(player);
            text = request.text;
            libc_strncpy(text, message->text, 0x17F);
            /* FAKEMATCH: the last store of `text` is never read. It makes cse2 forget that `text` is the address of
             * request.text, so that the call below builds the address again (addiu a0,sp,0x50), as on the disc. */
            do {
                text[0x17F] = 0;
                text = 0;
            } while (0);
            length = libc_strlen(request.text) + 0x11;
            send_request(service, message, &request, length, &result);
        }
    }
    return result;
}
