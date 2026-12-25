/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Message {
    u32 type;
    u8 pad4[0x10];
    union {
        struct { void *first; u8 *second; s32 length; s32 rest; } short_;
        struct { s32 f0; void *first; u8 *second; s32 length; s32 rest; } long_;
    } from;
} Message;

extern s32 D_00167EF4;
extern s32 D_00167EF8;
extern s32 func_01E9B468(s32);
extern s32 func_01E9B640(s32, Message **, s32 *, u8 **, s32 *);
extern s32 func_01E9B700(s32, Message *, u8 *);
extern s32 func_01E9D9F8(Message *);
extern s32 func_01E9DA40(Message *);
extern s32 func_01E9DA90(Message *);
extern s32 func_01E9DBE0(Message *);
extern s32 func_01E9DCA8(Message *);

/* Flushes the outgoing ring and hands every message of the incoming one to the handler of its type. */
s32 func_01E9D390(void) {
    Message *message;
    s32 length;
    u8 *second;
    s32 rest;
    s32 result;

    message = 0;
    second = 0;
    length = 0;
    rest = 0;
    func_01E9B468(D_00167EF8);
    for (;;) {
        Message *current;

        result = func_01E9B640(D_00167EF4, &message, &length, &second, &rest);
        current = message;
        if (current == 0 || length <= 0) return result;
        switch (current->type) {
        case 1:
            func_01E9D9F8(current);
            func_01E9B700(D_00167EF4, message, second);
            break;
        case 3:
            func_01E9DA40(current);
            func_01E9B700(D_00167EF4, message, second);
            break;
        case 14:
        case 15:
        case 16:
            func_01E9DCA8(current);
            func_01E9B700(D_00167EF4, message, second);
            break;
        case 6:
        case 7:
        case 8:
            current->from.long_.first = current;
            current->from.long_.second = second;
            current->from.long_.length = length;
            current->from.long_.rest = rest;
            func_01E9DA90(message);
            continue;
        case 13:
            current->from.short_.first = current;
            current->from.short_.second = second;
            current->from.short_.length = length;
            current->from.short_.rest = rest;
            func_01E9DBE0(message);
            func_01E9B700(D_00167EF4, message, second);
            break;
        case 0:
        default:
            func_01E9B700(D_00167EF4, message, second);
            break;
        }
    }
}
