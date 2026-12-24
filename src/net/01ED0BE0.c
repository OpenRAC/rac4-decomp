/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 lookupCount;
    s32 active;
    u8 pad08[8];
    u32 count;
    u32 stride;
    u8 pad18[0x30];
    s32 (*notify)(void *);
    void *f4C;
    u8 pad50[0x28];
    u8 id;
    u8 f79;
    u8 pad7A[2];
    u32 f7C;
    u8 pad80[8];
    u16 *keys;
    u16 *lookup;
    u8 *slots;
} NetRoom;

extern NetRoom *func_01ED2458(void *);

typedef struct {
    u32 f0;
    void *f4;
    u16 f8;
    u16 fA;
} Slot;

typedef struct {
    u8 pad0[0x474];
    s32 f474;
} Sess;

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u32 f4;
} Packet;
typedef struct {
    u8 pad0[0x14];
    s32 (*f14)(s32, u16 *);
    s32 (*f18)(s32, u16 *);
    u8 pad1C[0x54];
    s32 (*f70)(s32, u8, u32 *);
} Api;
typedef struct {
    void *p;
    s32 len;
} Ent;
typedef struct {
    Ent entries[8];
    s32 total;
    s32 count;
} Iov;
typedef struct {
    u32 bits[8];
    s32 f20;
    s32 f24;
} Bitmap;
typedef struct {
    s32 status;
    u32 type;
    Bitmap map;
} Request;

extern Api *D_00167F3C;
extern void func_01ED3B08(void *);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9FFD8(Bitmap *, s32);
extern s32 func_01EA0EB8(s8, u8 *, u8 *, void *);

/* Returns a channel's row of player ids. */
u16 *func_01ED0BE0(void *session, u32 index)
{
    NetRoom *room = func_01ED2458(session);

    if (room == NULL) {
        return (u16 *)room;
    }
    if (room->id == 255 || index >= room->count || room->keys == NULL) {
        return NULL;
    }
    return room->keys + index * room->stride;
}

/* Takes over a free or matching player slot and tells the room which channels are in use. */
s32 func_01ED1818(Sess *s, s32 unused1, s32 unused2, Packet *p) {
    u8 flag[2];
    Request request;
    Iov iov;
    Ent *entries;
    s32 *first_length;
    s32 count;
    u16 local;
    u16 remote;
    u32 online;
    u32 found = 0;
    u32 index;
    u32 i;
    NetRoom *c;
    u16 *row;

    if (s == NULL) {
        return -1;
    }
    if (!p)
        return -1;
    c = func_01ED2458(s);
    if (c == NULL) {
        return -1;
    }
    if (c->lookupCount <= p->f4)
        return -1;
    D_00167F3C->f14(s->f474, &local);
    D_00167F3C->f18(s->f474, &remote);
    if (local != 0xFFFE && local == remote) {
        row = func_01ED0BE0(s, p->f2);
        if (row == NULL) {
            return 8;
        }
        index = c->stride;
        i = c->stride;
        while (i-- > 0) {
            if (row[i] == 0xFFFE) {
                if (index == c->stride && c->f7C != 0) {
                    online = 0;
                    D_00167F3C->f70(s->f474, c->id, &online);
                    if (online > c->stride + 1) {
                        index = i;
                        continue;
                    }
                }
                index = i;
                found = 1;
            } else if (p->f0 == row[i]) {
                index = i;
                found = 0;
                break;
            } else if (p->f0 == ((Slot *)c->slots)[i].f8) {
                index = i;
                found = 1;
                break;
            }
        }
        if (found == 0) {
            goto done;
        }
        row[index] = p->f0;
        ((Slot *)c->slots)[index].f8 = 0xFFFE;
        func_01ED3B08(((Slot *)c->slots)[index].f4);

        flag[1] = 0x1F;
        entries = iov.entries;
        first_length = &entries[0].len;
        iov.count = 0;
        iov.total = 0;
        flag[0] = 0;
        *first_length = sizeof(*p);
        entries[0].p = p;
        count = ++iov.count;
        iov.total += sizeof(*p);
        if (count < 8) {
            iov.entries[count].len = sizeof(flag);
            iov.entries[count].p = flag;
            iov.total += sizeof(flag);
            iov.count++;
        }
        func_0011A518(&request, 0, sizeof(request));
        request.type = 0x100;
        request.map.f24 = c->lookupCount;
        for (i = 0; i < c->lookupCount; i++) {
            if (c->lookup[i] != 0xFFFE) {
                func_01E9FFD8(&request.map, c->lookup[i]);
            }
        }
        func_01EA0EB8(0x50, (u8 *)s, (u8 *)&request, entries);
    }
done:
    return 8;
}
