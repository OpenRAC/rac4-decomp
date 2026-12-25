/* Not matching yet: BYTES 5/564 (4 words differ) (tools/try_func.py func_01ECA4D8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x4];
    s32 f4;
    s32 f8;
} Field;

typedef struct {
    u32 f0;
    s32 f4;
    char _p8[0x28 - 0x8];
    Field **f28;
    s32 *f2C;
} Layout;

/* The head of an object that is sent to another member; the object's fields follow it in the send buffer. */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u16 f6;
    u16 f8;
    u8 padA[2];
    s32 fC;
    s32 f10;
    char f14[16];
} Head;

typedef struct {
    Head head;
    u8 data[0x200];
} Message;

typedef struct {
    u8 pad0[0x404];
    s32 f404;
    u8 pad408[0x58];
    s32 f460;
} Group;

typedef struct {
    u8 pad0[0xF8];
    u32 fF8;
    u8 padFC[0x3C];
    Group *f138;
    u8 pad13C[0x30];
    Layout *f16C;
} Table;

typedef struct {
    Group *f0;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s32 fC;
    s32 f10[9];
    s32 f34;
    s32 f38;
    u8 *f3C;
} Request;

typedef struct {
    s32 f0[12];
} Response;

extern Table *D_00167F38;
extern Table D_001B7258;
extern s32 *D_00167EFC;
extern u8 D_001B6A58[];
extern s32 func_01EC9F18(const char *, s32, s32);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_01EA4EE0(s32);
extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA1270(Request *, Response *, s32);

/* Sends a new object to the member that is to own it: the head with its name and type, then each of its fields. If that member has an object of
 * this name already, only its number is given back. Returns 0 or an error number. */
s32 func_01ECA4D8(s32 *out, s32 mode, s32 flagA, s32 delay, s32 flag9, s32 value, s32 flagB, const u8 *src, const char *name, u32 type, u32 owner) {
    Message message;
    Request request;
    Response response;
    Layout *layout;
    s32 size, length, i, id;

    if (out == 0) {
        return 0x17;
    }
    if (src == 0) {
        return 0x17;
    }
    if (name == 0) {
        return 0x17;
    }
    if (type >= D_00167F38->fF8) {
        return 0x17;
    }
    if (owner >= 0x100) {
        return 0x17;
    }
    if (D_001B7258.f138 == 0) {
        return 0x17;
    }
    id = func_01EC9F18(name, (s32)D_001B7258.f138, owner);
    *out = id;
    if (id != -1) {
        return 0;
    }
    layout = &D_001B7258.f16C[type];
    func_0011A9EC(message.head.f14, name);
    message.head.f6 = id;
    message.head.f0 = func_01EA4EE0(owner);
    message.head.f1 = type;
    message.head.f2 = flag9;
    message.head.f4 = flagA;
    message.head.f3 = flagB;
    message.head.f8 = 0;
    message.head.fC = D_00167EFC[4] + delay;
    message.head.f10 = value;
    size = sizeof(Head);
    func_0011A370(D_001B6A58, &message, sizeof(Head));
    for (i = 0; i < layout->f4; i++) {
        length = layout->f28[i]->f4 * layout->f28[i]->f8;
        func_0011A370(D_001B6A58 + size, src + layout->f2C[i], length);
        size += length;
    }
    func_0011A518(&request, 0, sizeof(request));
    request.f4 = 0x50;
    request.fC = owner;
    request.f0 = D_001B7258.f138;
    request.f34 = request.f0->f460;
    request.f8 = 4;
    request.f3C = D_001B6A58;
    request.f38 = size;
    func_01EA1270(&request, &response, 0);
    return 0;
}
