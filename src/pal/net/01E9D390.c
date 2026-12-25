/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Ring Ring;

typedef struct {
    s32 command;
    s32 words[4];
    union {
        struct { u8 *first, *second; s32 firstSize, secondSize; } early;
        struct { s32 pad; u8 *first, *second; s32 firstSize, secondSize; } late;
    } spans;
} Message;

extern s32 D_00167EF8;
extern Ring *D_00167F74__pal;
extern void func_01E9B468(s32);
extern s32 func_01E9B640(Ring *, u8 **, s32 *, u8 **, s32 *);
extern s32 func_01E9B700(Ring *, u8 *, u8 *);
extern s32 func_01E9D9F8(Message *);
extern s32 func_01E9DA40(Message *);
extern s32 func_01E9DCA8(Message *);
extern s32 func_01E9DA90(Message *);
extern s32 func_01E9DBE0(Message *);

/* Handle every waiting message. Commands 6 to 8 keep the message's memory; all others give it back to the ring. */
s32 func_01E9D390(void)
{
    u8 *packet;
    s32 size;
    u8 *rest;
    s32 remaining;
    s32 status;

    packet = NULL;
    rest = NULL;
    size = 0;
    remaining = 0;
    func_01E9B468(D_00167EF8);
    for (;;) {
        Message *message;

        status = func_01E9B640(D_00167F74__pal, &packet, &size, &rest, &remaining);
        if (packet == NULL || size <= 0)
            return status;
        message = (Message *)packet;
        switch (message->command) {
        case 1:
            func_01E9D9F8(message);
            func_01E9B700(D_00167F74__pal, packet, rest);
            break;
        case 3:
            func_01E9DA40(message);
            func_01E9B700(D_00167F74__pal, packet, rest);
            break;
        case 14:
        case 15:
        case 16:
            func_01E9DCA8(message);
            func_01E9B700(D_00167F74__pal, packet, rest);
            break;
        case 6:
        case 7:
        case 8:
            message->spans.late.first = packet;
            message->spans.late.second = rest;
            message->spans.late.firstSize = size;
            message->spans.late.secondSize = remaining;
            func_01E9DA90((Message *)packet);
            continue;
        case 13:
            message->spans.early.first = packet;
            message->spans.early.second = rest;
            message->spans.early.firstSize = size;
            message->spans.early.secondSize = remaining;
            func_01E9DBE0((Message *)packet);
            func_01E9B700(D_00167F74__pal, packet, rest);
            break;
        case 0:
        default:
            func_01E9B700(D_00167F74__pal, packet, rest);
            break;
        }
    }
}
