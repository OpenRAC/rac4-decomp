/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 first;
    u32 second;
    u32 third;
} Values;

typedef struct {
    u32 id;
    u8 pad04[0x9C];
    void *user;
    u8 padA4[0x18];
    void (*notify)(void *, u32, Values *, u32);
} Session;

extern char D_00197B78[];
extern s32 func_01EA9850(u8 *, u16 *);
extern s32 func_01EA98C0(u8 *, u32 *);
extern s32 func_0011D5D8(const char *, ...);
extern s32 func_01EC51F8(u32);

/* Read one setting, its kind and its number: a word is only read over, three halfwords go to the session's listener. */
s32 func_01EC8AA8(Session *session, s32 type, u8 *data, u32 size) {
    u16 number;
    u16 first;
    u16 second;
    u16 third;
    Values values;
    u32 word;
    u8 *cursor = data + 1;
    u32 kind;

    kind = *data;
    func_01EA9850(cursor, &number);
    cursor += 2;
    switch (kind) {
    case 0:
        func_01EA98C0(cursor, &word);
        break;
    case 1:
        func_01EA9850(cursor, &first);
        cursor += 2;
        func_01EA9850(cursor, &second);
        cursor += 2;
        func_01EA9850(cursor, &third);
        if (session->notify != NULL) {
            u32 id = session->id;

            values.first = first;
            values.second = second;
            values.third = third;
            session->notify(session->user, number, &values, 1);
            if (func_01EC51F8(id) == 0) {
                return 0xCB23;
            }
        }
        break;
    default:
        func_0011D5D8(D_00197B78, kind);
        return 2;
    }
    return 0;
}
