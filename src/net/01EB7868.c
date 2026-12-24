/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/net_peers.h"
#include "net_configured_address.h"

typedef struct {
    s32 status;
    PalNetTransportPeer *first, *second;
    u8 pad0C[0x18];
    u16 token;
    u8 pad26[0xE];
    u16 order;
    u8 pad36[0x16];
    s32 local;
} Slot;

typedef struct {
    void *transport;
    u8 pad04[0x180];
    Slot *peers;
    u8 pad188[0x14];
    u16 count;
    u8 pad19E[4];
    u16 target, selected;
    u8 pad1A6[0x2A];
    u32 option1, option2;
    u8 pad1D8[8];
    u16 maxOrder;
    u8 pad1E2[2];
    s32 flag;
} Conn;

typedef struct {
    NetAddressWords first __attribute__((packed));
    NetAddressWords second __attribute__((packed));
    s32 firstId, secondId;
    u16 token;
} Entry;

/* A token as a number or as the bytes that are sent. */
typedef union {
    u16 number;
    u8 bytes[2];
} Token;

typedef struct {
    NetAddressWords address;
    s32 id, index;
    u16 key;
    u32 option1, option2;
    void (*onFirst)(void *, void *, u32, s32, void **);
    void (*onSecond)(s32, s32, u8 *, s32, s32, s32, s32 *);
    Conn *owner;
} Request;

extern void func_01EB9880(void *, s32 *, u16 *);
extern void func_01EBE608(s32 *, s32);
extern void func_01EB8EF8(void *, void *, u32, s32, void **);
extern void func_01EB9000(s32, s32, u8 *, s32, s32, s32, s32 *);
extern s32 func_01EBB980(Conn *, Request *, PalNetTransportPeer **);
extern s32 func_01EBF0A0(s32, s32 *);
extern s32 func_01EBF148(void *, Request *, PalNetTransportPeer **);

extern s32 func_01EB9720(void *, void *, u16 *);
extern s32 func_01EB9918(Conn *);
extern s32 func_01EA8BD0(NetAddressWords, NetAddressWords);
extern void func_01EA8B78(void *);
extern s32 func_01EBCF88(void *, void *);

/* Adds a peer to a session: finds a free slot for it and opens a connection to each of its two addresses. */
s32 func_01EB7868(Conn *c, Entry *entry)
{
    Request req;
    u16 index;
    s32 status;
    Slot *slot;
    s32 error;
    s32 next;

    status = 0;
    index = 0xFFFE;
    if (c == NULL)
        return 2;
    if (func_01EA8BA0(entry->first))
        return 2;
    if (func_01EA8BA0(entry->second))
        return 2;
    func_01EB9880(c, &status, &index);
    if (status == 9) {
    index = -2;
    error = func_01EB9720(c, entry, &index);
    if (error)
        return error;
    if (index == 0xFFFE) {
    next = func_01EB9918(c);
    index = next;
    if (next == 0xFFFE)
        return 0xD4E8;
    req.index = index;
    slot = &c->peers[index];
    slot->order = 0;
    if (func_01EA8BD0(entry->first, entry->second) && entry->firstId == entry->secondId) {
        func_01EA8B78(entry);
        entry->firstId = 0;
    }
    req.index = index;
    req.key = ((Token *)&entry->token)->number;
    req.onSecond = func_01EB9000;
    req.onFirst = func_01EB8EF8;
    req.option1 = c->option1;
    req.option2 = c->option2;
    req.owner = c;
    if (!func_01EA8BA0(entry->first) && entry->firstId) {
        req.address = entry->first;
        req.id = entry->firstId;
        error = func_01EBB980(c, &req, &slot->first);
        if (error)
            return error;
        if (slot->first) {
            func_01EBE608((s32 *)slot->first, index);
            func_01EBF0A0((s32)c->transport, (s32 *)slot->first);
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->first);
        } else {
            error = func_01EBF148(c->transport, &req, &slot->first);
            if (error)
                return error;
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->first);
        }
    }
    if (!func_01EA8BA0(entry->second) && entry->secondId) {
        req.address = entry->second;
        req.id = entry->secondId;
        error = func_01EBB980(c, &req, &slot->second);
        if (error)
            return error;
        if (slot->second) {
            func_01EBE608((s32 *)slot->second, index);
            func_01EBF0A0((s32)c->transport, (s32 *)slot->second);
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->second);
        } else {
            error = func_01EBF148(c->transport, &req, &slot->second);
            if (error)
                return error;
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->second);
        }
    }
    } else {
        return 0xD4E7;
    }
    }
    return 0;
}
