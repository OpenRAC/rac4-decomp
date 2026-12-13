/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 82/832 (37 words differ).
 * First differing words at +0x6C, +0x70, +0x78, +0x7C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01ECA198 nonmatching/pal/net/func_01ECA198.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Peer;

typedef struct {
    Peer *peers[256];
    Peer *self;
    u32 index;
    s32 group;
    u8 pad40C[0x48];
    s32 f454;
    s32 f458;
    s32 f45C;
    s32 count;
    s32 f464;
    s32 f468;
    u8 pad46C[0xC];
    s32 f478;
    s32 f47C;
    s32 f480;
    s32 f484;
} Group;

typedef struct {
    void *owner;
    Group *group;
    char name[12];
    u32 f14;
    u32 f18;
    s32 f1C;
    void *f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
} Input;

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    char name[12];
} Record;

typedef struct {
    u32 bits[8];
    s32 low;
    s32 high;
} Bitmap;

typedef struct {
    s32 index;
    Bitmap mask;
} Sub;

typedef struct {
    Group *group;
    u8 kind;
    u8 pad5[3];
    s32 opcode;
    Sub sub;
    s32 length;
    void *packet;
} Request;

typedef struct {
    s32 status;
    Sub sub;
} Response;

typedef struct {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[8];
    s32 f10C;
    u8 pad110[0x10];
    s32 f120;
    s32 f124;
    u8 pad128[0xC];
    s32 f134;
    Group *f138;
    s32 f13C;
    u8 pad140[8];
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
} Context;

typedef struct {
    u8 pad0[0x138];
    Group *f138;
    u8 pad13C[4];
    void *f140;
    s32 f144;
} Registry;

extern Context *D_00167FB8;
extern Registry D_001B72D8;
extern void *func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, const char *, u32);
extern s32 func_01EC97B8(void);
extern void *func_01EC8F68(s32, u32);
extern s32 func_01EA47E8(s32 *, u32);
extern s32 func_01EA4EE0(s32);
extern s32 func_01EA0048(void *, Sub *);
extern s32 func_01E9FF68(void *, s32, s32 *);
extern s32 func_01EA1270(Request *, Response *, s32);
extern s32 func_01ECC958(void *, s32);
extern s32 func_01EA3B10(u8 *, s32);
extern void func_01ECCCD8(s32, s32);

s32 func_01ECA198(Input *input) {
    Group *group;
    Record *record;
    Context *context;
    Peer *peer;
    u8 packet[4];
    Request q;
    Response res;
    s32 i;
    s32 active;
    s32 bit;
    s32 status;
    u32 self;
    s32 v28, v2C, v30, v34, v38, v3C, v40, v44, v1C;

    if (input == NULL)
        return 0x17;
    if (input->owner == NULL)
        return 0x26;
    group = input->group;
    if (group == NULL)
        return 0x17;
    if (input->f14 >= 0x100)
        return 0x17;
    if (input->f18 >= 0x100)
        return 0x17;
    if (input->f20 == 0)
        return 0x17;
    if (D_001B72D8.f138 != NULL)
        return 0x10;
    if (group->f468 == 4)
        return 0xF;
    if (group->f454 != 1)
        return 0x17;

    context = D_00167FB8;
    D_001B72D8.f144 = input->f24;
    v28 = input->f28;
    v2C = input->f2C;
    v30 = input->f30;
    v34 = input->f34;
    v38 = input->f38;
    v3C = input->f3C;
    v40 = input->f40;
    v44 = input->f44;
    v1C = input->f1C;
    context->f14C = v2C;
    context->f154 = v34;
    context->f148 = v28;
    group->f47C = v3C;
    context->f150 = v30;
    group->f478 = v38;
    group->f480 = v40;
    group->f484 = v44;
    context->f13C = v1C;
    D_001B72D8.f140 = input->f20;
    context->f134 = 0;
    context->f120 = 0;
    context->f138 = group;
    func_01EC97B8();
    record = func_01EC8F68((s32)group, group->index);
    if (record == NULL)
        return 0x16;
    self = group->index;
    if (self == 0x100)
        return 8;
    peer = group->self;
    if (peer == NULL)
        return 0x17;
    peer->fC = 3;
    for (i = 0; i < group->count; i++) {
        peer = (Peer *)func_01EA47E8((s32 *)group, i);
        if (peer != NULL && peer->f20 != 0 && (u32)i != self) {
            peer->fC = 0;
        }
    }

    context = D_00167FB8;
    record->f8 = context->f100;
    record->fC = (u16)input->f14;
    record->f10 = context->f10C;
    record->f14 = (u16)input->f18;
    func_0011AFC8(record->name, input->name, 11);
    record->name[11] = 0;
    peer = group->self;
    if (peer == NULL)
        return 0x17;
    peer->f10 = input->f14;
    peer->f14 = input->f18;

    packet[0] = 3;
    packet[1] = func_01EA4EE0(group->index);
    packet[2] = input->f14;
    packet[3] = input->f18;
    func_0011A518(&q, 0, sizeof(q));
    q.kind = 0x50;
    q.group = group;
    func_01EA0048(group, &q.sub);
    q.opcode = 0x15;
    q.length = sizeof(packet);
    q.packet = packet;

    active = 0;
    for (i = 0; i < q.sub.mask.high; i++) {
        func_01E9FF68(&q.sub.mask, i, &bit);
        if (bit)
            active++;
    }
    if (active != 0) {
        func_01EA1270(&q, &res, 0);
    }
    peer = group->self;
    if (peer == NULL)
        return 0x17;
    if ((active | group->f45C) == 0) {
        peer->fC = 5;
        peer->f1C = 1;
        status = func_01ECC958(group, self);
        if (status != 0)
            return status;
        record->f10 = 0;
        record->f8 = 0;
        D_00167FB8->f124 = 1;
        func_01EA3B10((u8 *)group, 1);
        func_01ECCCD8((s32)group, self);
    }
    return 0;
}
