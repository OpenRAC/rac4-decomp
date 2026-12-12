#include "common.h"

typedef struct {
    s32 state;
    u8 pad4[4];
    s32 primary;
    s32 secondary;
    s32 local;
    u8 pad14[0x225 - 0x14];
    u8 flush;
    u8 pad226[0x250 - 0x226];
    u8 host;
    s32 slot;
    s32 offline;
    u8 pad25C[0x7F8 - 0x25C];
    u8 kind;
} Profile;

typedef struct {
    s32 state;
    s32 active;
    s32 id;
    s32 arg;
    s32 ticks;
    s32 channel;
} Stream;

typedef struct {
    u8 pad[0x104];
    u8 peers[10];
    u8 rest[0x1AC - 0x10E];
    u16 mask;
} Peers;

extern Profile D_00172160;
extern Stream D_00212150;
extern s32 D_00212790[];
extern u8 D_0021DC80[];
extern s32 D_0021DC5C;
extern Peers *D_0021DFE8;
extern s32 D_21DFE8;
extern s32 D_0021E0DC;
extern s32 D_0021E0D8;
extern u8 D_0021B350[6][320];

s32 D_0021E120 = 0;
s32 D_0021E124 = 0;
s32 D_0021E128 = 6;
void *D_0021E12C = NULL;
s32 D_0021E134 = 0;
s32 *D_0021E138 = NULL;
s32 D_0021E148 = 0;
s32 D_0021E14C = 0;
s32 D_0021E150 = 0;
u8 D_0021E154 = 0;
s32 D_0021E158 = -1;
extern s32 D_0021DC90;

extern s32 func_00161448(void);
extern s32 func_001614D0(s32 *);
extern s32 func_001614A8(void);
extern s32 func_00162908(s32);
extern s32 func_00162D60(void);
extern s32 func_00162DC8(void *, u8 *);
extern s32 func_00161930(void);
extern void func_00163308(void);
extern s32 func_00163298(s32);
extern void func_00161CF0(void);
extern s32 func_01E9E990(s32, s32, s32);
extern s32 func_01E9EA88(s32, s32);
extern s32 func_01E9EA18(s32, s32);
extern s32 func_01E9E5D0(s32, s32);
extern s32 func_01E9E630(s32 *);
extern s32 func_01E9E270(s32, s32, s32, s32, s32, void *);

void func_00161E70(void)
{
    s32 id;
    s32 message;
    s32 status;
    s32 connection;
    s32 primary = 1;
    s32 idx;
    s32 i;
    s32 ready;
    s32 changed;
    s32 recent;
    u8 available;
    u8 *block;
    void *destination;

    connection = D_00172160.primary;
    if (!connection) {
        connection = D_00172160.secondary;
        primary = 0;
        if (!connection)
            return;
    }
    D_0021E120++;
    D_00212150.active = 0;
    func_00161448();
    func_01E9E990(connection, D_00212150.channel, (s32)D_0021DC80);
    func_01E9EA88(connection, (s32)&D_0021DC90);
    if (!D_0021E148)
        func_001614D0(&D_0021E148);
    if (primary) {
        s32 found;
        s32 i;
        Peers *peers = D_0021DFE8;
        found = 0;
        for (i = 0; !found && i < 10; i++) {
            if (peers && peers->peers[i] != 255 && peers->peers[i] != D_00172160.local)
                found = 1;
        }
        if (!found)
            D_0021E124 = 0;
    } else {
        s32 found;
        s32 i;
        func_01E9E5D0((s32)&id, D_00172160.secondary);
        id = func_00162908(id);
        found = 0;
        for (i = 0; !found && i < D_0021E134; i++) {
            if (D_0021E138[i] != -1 && D_0021E138[i] != id)
                found = 1;
        }
        if (!found)
            D_0021E124 = 0;
    }
    if (D_0021E124 && D_0021E148 && func_001614A8())
        ready = 1;
    else
        ready = 0;
    if (!D_0021E154) {
        if (ready) {
            if (!D_00212150.state && D_0021DC90 == 1 && func_001614A8())
                D_00212150.state = 2;
        } else {
            goto reset;
        }
    } else if (ready) {
        if (D_0021E148 == 1 && D_00212150.state == 2) {
            func_01E9E630(&D_0021E14C);
            D_00212150.state = 1;
        }
    } else if (D_00212150.state == 1) {
        func_01E9EA18(connection, D_00212150.id);
        D_00212150.ticks = 0;
        D_00212150.state = 0;
        D_0021E14C = 0;
    } else if (D_00212150.state == 2) {
        D_00212150.ticks = 0;
        D_00212150.state = 0;
        D_0021E14C = 0;
    }
    goto update;
reset:
    if (D_00212150.state) {
        D_00212150.ticks = 0;
        D_00212150.state = 0;
        D_0021E14C = 0;
    }
update:
    func_01E9E630(&D_0021E150);
    if (D_0021E120 % 30 == 0 && D_00212150.state == 1)
        D_00212150.ticks++;
    D_0021E154 = ready;
    if (D_0021E158 != D_0021E0DC || D_21DFE8 == 30)
        changed = 1;
    else
        changed = 0;
    recent = D_0021E0D8 < 120000;
    available = func_00162D60();
    if (changed && recent && available) {
        block = D_0021B350[6 - D_0021E128];
        D_0021E158 = D_0021E0DC;
        idx = 1;
        do {
            --idx;
            func_00162DC8(D_0021E12C, block);
            if (--D_0021E128 == 0)
                goto complete;
        } while (idx);
        goto flush;
complete:
        {
            destination = (void *)func_00161930();
            if (destination) {
                __builtin_memcpy(destination, D_0021B350, sizeof(D_0021B350));
                D_0021E128 = 6;
            }
        }
flush:
        D_00172160.flush = 1;
    }
    func_00163308();
    for (i = 0; i < 10; i++) {
        if (D_00212790[i] != -1 && func_00163298(D_00212790[i]) == 1)
            D_00212790[i] = -1;
    }
    func_00161CF0();
    if (primary && D_0021E0DC % 60 == 0) {
        status = func_001614A8();
        if (D_00172160.host) {
            Peers *peers = D_0021DFE8;
            if (peers) {
                s32 mask = 1 << D_00172160.slot;
                if (status)
                    peers->mask |= mask;
                else
                    peers->mask &= ~mask;
            }
        } else if (D_00172160.state >= 10) {
            message = status;
            if (D_00172160.offline)
                return;
            func_01E9E270(D_00172160.kind | 0x50, connection, D_00172160.slot, D_0021DC5C, 4, &message);
        }
    }
}
