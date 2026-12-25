/* Not matching yet: BYTES 51/336 (25 words differ) (tools/try_func.py func_L00_00709AC8 --diff). Not part of the build. */
#include "common.h"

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

extern void *func_L00_00709A50(u32);
extern s32 func_L00_00709AB8(void *);
extern s32 func_L00_007771D8(s32, s32);
extern s32 func_L00_0077CD30(s32, s32, s32, u8 *, s32);
extern char *func_0011AFC8(char *, const char *, u32);
extern s32 func_0011AB04(char *);
extern u8 *D_002233A4;
s32 D_00220A08 = 0;

/* Sends a private message to a looked-up player: as a note to the news service when it is addressed to
 * the local id, else as a chat request (to all or to the target). Returns the service's answer. */
s32 func_L00_00709AC8(Message *message) {
    s32 result = 0;
    Lobby *lobby = (Lobby *)D_002233A4;
    s32 news = lobby->news;
    void *player = func_L00_00709A50(message->id);

    if (player != 0) {
        char *text;

        if (message->kind == 0 && message->id == D_00220A08) {
            Note note;

            note.status = func_L00_00709AB8(player);
            text = note.text;
            func_0011AFC8(text, message->text, 0x3F);
            text[0x3E] = 0;
            result = func_L00_007771D8(news, (s32)&note);
        } else {
            Request request;
            s32 service;
            s32 length;
            u8 *data;


            service = lobby->service;
            text = request.name;
            func_0011AFC8(text, (char *)lobby->profile + 4, 0xE);
            text[0xE] = 0;
            request.status = func_L00_00709AB8(player);
            text = request.text;
            func_0011AFC8(text, message->text, 0x17F);
            text[0x17F] = 0;
            data = (u8 *)&request;
            length = func_0011AB04(request.text) + 0x11;
            if (message->kind == 1) {
                result = func_L00_0077CD30(service, 1, message->target, data, length);
            } else if (message->kind == 0) {
                result = func_L00_0077CD30(service, 0, message->target, data, length);
            } else {
                result = 0;
            }
        }
    }
    return result;
}
