/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x10684];
    u8 a, b, c;
    u8 pad10687[0x2D];
    s32 state;
    s32 options;
    s32 semBC, semC0, semC4, semC8;
} MenuState;

typedef struct {
    s32 command;
    u32 value;
    s32 next;
} Request;

typedef struct {
    s32 waiting;
    u8 pad04[0x1C];
} SemInfo;

extern MenuState D_L00_004885B0;
extern Request D_L00_00498CB0;
extern s32 func_00126C10(s32, SemInfo *);
extern s32 func_00126BF0(s32);
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);

static inline u32 packMode(u32 type)
{
    u32 a = D_L00_004885B0.a << 8;
    u32 b = D_L00_004885B0.b << 4;
    u32 c = D_L00_004885B0.c << 2;
    return ((b | a) & 0x3F0) | ((type << 24) | c);
}

s32 func_L00_00511788(s32 state, s32 mode, u32 value)
{
    Request *r = &D_L00_00498CB0;
    s32 result = 0;
    SemInfo info;
    s32 i, type;

    func_00126BE0(D_L00_004885B0.semC8);
    switch (state) {
    case 0:
        result = func_00126C10(D_L00_004885B0.semC4, &info);
        if (result < 0)
            goto done;
        for (i = 0; i < info.waiting; i++)
            func_00126BF0(D_L00_004885B0.semC4);
        result = func_00126C10(D_L00_004885B0.semBC, &info);
        if (result < 0)
            goto done;
        for (i = 0; i < info.waiting; i++)
            func_00126BF0(D_L00_004885B0.semBC);
        if (mode < 0) {
            r->command = 2;
            r->value = 0;
        } else if (mode == 10 || mode == 11) {
            if (mode == 10)
                r->command = 6;
            else if (mode == 11)
                r->command = 7;
            r->value = value;
        } else {
            switch (mode) {
            case 4: r->command = 5; type = 1; break;
            case 8: r->command = 5; type = 2; break;
            case 7: r->command = 5; type = 3; break;
            case 13: r->command = 5; type = 4; break;
            default:
                result = -1;
                goto done;
            }
            r->value = packMode(type);
        }
        r->next = 0;
        break;
    case 1:
        if (D_L00_004885B0.state != 0) {
            result = -1;
            goto done;
        }
        break;
    case 2:
        if (D_L00_004885B0.state != 1) {
            result = -1;
            goto done;
        }
        break;
    case 3:
        if (D_L00_004885B0.state != 2) {
            result = -1;
            goto done;
        }
        r->next = 2;
        break;
    case 4:
        if (D_L00_004885B0.state != 3) {
            result = -1;
            goto done;
        }
        break;
    case 5:
        switch (D_L00_004885B0.state) {
        case 4:
            r->next = 3;
            break;
        case 7:
            r->next = 7;
            r->value = packMode(3);
            r->command = 8;
            break;
        default:
            result = -1;
            goto done;
        }
        break;
    case 7:
        if (D_L00_004885B0.state != 5) {
            result = -1;
            goto done;
        }
        r->next = 5;
        break;
    case 12:
        if (D_L00_004885B0.state != 4) {
            result = -1;
            goto done;
        }
        r->next = 3;
        break;
    case 13:
        if (D_L00_004885B0.state != 12) {
            result = -1;
            goto done;
        }
        r->next = 8;
        break;
    case 6:
        if (D_L00_004885B0.state != 4) {
            result = -1;
            goto done;
        }
        r->next = 3;
        break;
    case 8:
        if (D_L00_004885B0.state != 6) {
            result = -1;
            goto done;
        }
        r->next = 4;
        break;
    }
    D_L00_004885B0.state = state;
done:
    func_00126BC0(D_L00_004885B0.semC8);
    return result;
}
