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
extern Stream D_002120D0;
extern s32 D_00212710[];
extern u8 D_0021DC00[];
extern s32 D_0021DBDC;
extern Peers *D_0021DFE8;
extern s32 D_0021DF60;
extern s32 D_0021E054;
extern s32 D_0021E050;
extern u8 D_0021B2D0[6][320];

s32 D_0021E098 = 0;
s32 D_0021E09C = 0;
s32 D_0021E0A0 = 6;
void *D_0021E0A4 = NULL;
s32 D_0021E0AC = 0;
s32 *D_0021E0B0 = NULL;
s32 D_0021E0C0 = 0;
s32 D_0021E0C4 = 0;
s32 D_0021E0C8 = 0;
u8 D_0021E0CC = 0;
s32 D_0021E0D0 = -1;
extern s32 D_0021DC10;

extern s32 func_00161448(void);
extern s32 func_001614C0(s32 *);
extern s32 func_001614A8(void);
extern s32 func_00162908(s32);
extern s32 func_00162D60(void);
extern s32 func_00162DC0(void *, u8 *);
extern s32 func_00161930(void);
extern void func_00163300(void);
extern s32 func_00163290(s32);
extern void func_00161CF0(void);
extern s32 func_01E9E990(s32, s32, s32);
extern s32 func_01E9EA88(s32, s32);
extern s32 func_01E9EA18(s32, s32);
extern s32 func_01E9E5D0(s32, s32);
extern s32 func_01E9E630(s32 *);
extern s32 func_01E9E270(s32, s32, s32, s32, s32, void *);

extern s32 *D_0021DDA4;

void func_00161E60(void)
{
    s32 id;
    s32 message;
    s32 status;
    s32 connection;
    s32 primary = 1;
    s32 idx;
    s32 i;
    s32 ready;
    u8 *block;
    void *destination;

    connection = D_00172160.primary;
    if (!connection) {
        connection = D_00172160.secondary;
        primary = 0;
        if (!connection)
            return;
    }
    D_0021E098++;
    D_002120D0.active = 0;
    func_00161448();
    func_01E9E990(connection, D_002120D0.channel, (s32)D_0021DC00);
    func_01E9EA88(connection, (s32)&D_0021DC10);
    if (!D_0021E0C0)
        func_001614C0(&D_0021E0C0);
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
            D_0021E09C = 0;
    } else {
        s32 found;
        s32 i;
        func_01E9E5D0((s32)&id, D_00172160.secondary);
        id = func_00162908(id);
        found = 0;
        for (i = 0; !found && i < D_0021E0AC; i++) {
            if (D_0021E0B0[i] != -1 && D_0021E0B0[i] != id)
                found = 1;
        }
        if (!found)
            D_0021E09C = 0;
    }
    if (D_0021E09C && D_0021E0C0 && func_001614A8())
        ready = 1;
    else
        ready = 0;
    if (!D_0021E0CC) {
        if (ready) {
            if (!D_002120D0.state && D_0021DC10 == 1 && func_001614A8())
                D_002120D0.state = 2;
        } else {
            goto reset;
        }
    } else if (ready) {
        if (D_0021E0C0 == 1 && D_002120D0.state == 2) {
            func_01E9E630(&D_0021E0C4);
            D_002120D0.state = 1;
        }
    } else if (D_002120D0.state == 1) {
        func_01E9EA18(connection, D_002120D0.id);
        D_002120D0.ticks = 0;
        D_002120D0.state = 0;
        D_0021E0C4 = 0;
    } else if (D_002120D0.state == 2) {
        D_002120D0.ticks = 0;
        D_002120D0.state = 0;
        D_0021E0C4 = 0;
    }
    goto update;
reset:
    if (D_002120D0.state) {
        D_002120D0.ticks = 0;
        D_002120D0.state = 0;
        D_0021E0C4 = 0;
    }
update:
    func_01E9E630(&D_0021E0C8);
    if (D_0021E098 % 30 == 0 && D_002120D0.state == 1)
        D_002120D0.ticks++;
    D_0021E0CC = ready;
    if ((D_0021E0D0 != D_0021E054 || D_0021DF60 == 30 || *D_0021DDA4 >= 2) && D_0021E050 < 120000 && func_00162D60()) {
        block = D_0021B2D0[6 - D_0021E0A0];
        D_0021E0D0 = D_0021E054;
        idx = 1;
        do {
            --idx;
            func_00162DC0(D_0021E0A4, block);
            if (--D_0021E0A0 == 0)
                goto complete;
        } while (idx);
        goto flush;
complete:
        {
            destination = (void *)func_00161930();
            if (destination) {
                __builtin_memcpy(destination, D_0021B2D0, sizeof(D_0021B2D0));
                D_0021E0A0 = 6;
            }
        }
flush:
        D_00172160.flush = 1;
    }
    func_00163300();
    for (i = 0; i < 10; i++) {
        if (D_00212710[i] != -1 && func_00163290(D_00212710[i]) == 1)
            D_00212710[i] = -1;
    }
    func_00161CF0();
    if (primary && D_0021E054 % 60 == 0) {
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
            func_01E9E270(D_00172160.kind | 0x50, connection, D_00172160.slot, D_0021DBDC, 4, &message);
        }
    }
}
