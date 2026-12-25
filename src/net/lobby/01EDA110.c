/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, u32);
// Clears 0x30 bytes and returns the destination.
void *func_01EDA098(void *p) {
    return libc_memset(p, 0, 0x30);
}

typedef struct { s32 f0; char _p4[0x2C]; } E_01ED97B8;
extern E_01ED97B8 D_001B7948[];
/* Returns the next handler number at or after i that is in use and named by the mask, or 32. */
s32 func_01ED97B8(u32 mask, s32 i) {
    for (; i < 32; i++) {
        if (D_001B7948[i].f0 != 0 && (mask & (1 << i))) {
            return i;
        }
    }
    return 32;
}

typedef struct {
    s32 w[5];
} Cursor;

typedef struct {
    Cursor cursor;
    char _p14[0x1C];
    u8 f30;
    s32 f34;
    u32 f38;
    s32 f3C;
    s32 f40;
    u32 f44;
} Packet;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u32 f10;
    char f14;
    char f15[7];
} Header;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    void (*f18)(s32, s32, s32, s32 *, s32, s32, s32, s32);
    s32 f1C;
    char _p20[0x10];
} Handler;

extern Handler D_001B7930[];
extern s32 func_01EDA408(s32, Packet *, Header *);
extern s32 func_01ED9CA0(Header *, Packet *, Handler *, s32 *);
extern void func_01EDA0B8(Packet *, Handler *);
extern void func_01ED9BE8(Handler *, Packet *);

/* Hands a packet to every handler its mask names: data packets with the read position restored between handlers, the
   others as a connect or disconnect notice. */
s32 func_01EDA110(Packet *packet) {
    Header header;
    Cursor saved;
    s32 done[32];
    u32 mask;
    s32 i;
    s32 kind;
    s32 id;
    s32 result;
    Handler *handler;

    switch (packet->f30) {
    case 0:
    case 3:
        libc_memset(done, 0, sizeof(done));
        result = func_01EDA408(2, packet, &header);
        if (result != 0) {
            return result;
        }
        if ((header.fC & 3) == 0) {
            return -0x15;
        }
        mask = header.f10;
        if (mask == 0) {
            return -0x15;
        }
        for (i = func_01ED97B8(mask, 0); i != 32; i = func_01ED97B8(mask, i + 1)) {
            handler = &D_001B7930[i];
            saved = packet->cursor;
            result = func_01ED9CA0(&header, packet, handler, done);
            packet->cursor = saved;
            func_01EDA0B8(packet, handler);
            if (result != 0) {
                func_01ED9BE8(handler, packet);
                return result;
            }
        }
        break;
    case 2:
    case 4:
        mask = packet->f38;
        if (packet->f30 == 4) {
            kind = 1;
            id = packet->f40;
        } else {
            id = packet->f3C;
            kind = 2;
        }
        for (i = func_01ED97B8(mask, 0); i != 32; i = func_01ED97B8(mask, i + 1)) {
            handler = &D_001B7930[i];
            handler->f18(kind, id, packet->f34, packet->f30 == 4 ? &packet->f40 : 0, 0, 0, 0, handler->f1C);
            func_01EDA0B8(packet, handler);
            if (packet->f44 >= 200) {
                func_01EDA098(handler);
            }
        }
        break;
    case 1:
    default:
        if (packet->f30 != 1) {
            return -0x15;
        }
        break;
    }
    return 0;
}
