#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void func_005C17B0(void *, void *, s32);
extern void *mp_message_type_get(u32 arg0);
extern s32 mp_message_type_parse(u8 *arg0, s32 *arg1, u8 **arg2);
extern void mp_message_dispatch(s32 *arg0);

typedef struct {
    s32 f0;
    s32 f4;
    s32 channel;
    char sender_name[32];
    u8 text[64];
} IncomingText;

typedef struct {
    s32 type_id;
    s32 channel_index;
    s32 f8;
    char sender_name[15];
    char body[384];
} ParsedMessage;

typedef struct {
    u8 f0[4];
    u8 channel_enabled[2];
} MessageType;

/* Parse the message and dispatch it if the selected entry is enabled. */
void func_L00_007094D8(IncomingText *arg0)
{
    u8 input[64];
    ParsedMessage message;
    s32 id;
    u8 *body;
    u8 *text = arg0->text;
    MessageType *entry;
    s32 index;

    func_005C17B0(input, text, libc_strlen(text));
    if (mp_message_type_parse(input, &id, &body) == 0) {
        return;
    }

    entry = mp_message_type_get(id);
    index = 2;
    if (arg0->channel == 0) {
        index = 0;
    } else if (arg0->channel == 1) {
        index = 1;
    }
    if (index >= 2) {
        return;
    }

    if (entry->channel_enabled[arg0->channel] != 0) {
        message.type_id = id;
        message.channel_index = index;
        message.f8 = arg0->f4;
        libc_strncpy(message.sender_name, arg0->sender_name, 14);
        message.sender_name[14] = 0;
        libc_strncpy(message.body, (char *)body, 384);
        message.body[383] = 0;
        mp_message_dispatch(&message.type_id);
    }
}
