/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 *data;
    s32 length;
} Piece;

typedef struct {
    Piece piece[8];
    s32 total;
    s32 count;
} Gather;

typedef struct {
    u32 type;
    u8 *data;
    char _p8[4];
    u32 length;
    s8 link;
} Message;

typedef struct {
    char _p0[0x78];
    u8 id;
    char _p79[7];
    u8 lock[0x1C];
    void *stream;
} Room;

typedef struct {
    char _p0[0x474];
    s32 connection;
} Session;

typedef struct {
    char _p0[0x78];
    s32 (*send)(s32, u8, s32, u16, u8, Gather *);
} Api;

extern Api *D_00167F3C;
static __inline__ void gather_put(Gather *g, u8 *data, s32 length) {
    g->piece[g->count].length = length;
    g->total += length;
    g->count++;
    g->piece[g->count - 1].data = data;
}


extern u8 D_001B73E0[];
extern Room *func_01ED2458(Session *);
extern s32 func_01EA4F08(s8, u16 *);
extern s32 func_01EA42D8(s32);
extern s32 func_01EAB270(void *);
extern s32 func_01ED3310(void *);
extern void func_01ED3278(void *);
extern void *func_01ED3000(u32, s32);
extern s32 func_01ED32B8(void *);
extern s32 func_01ED3318(void *);
extern s32 func_01ED3320(void *, const u8 *, s32, u8 *, s32);

/* Sends a message over the session room: plain types in pieces of at most 248 bytes, the others
   through the room's compressing stream. */
s32 func_01ED09B0(Session *session, Message *message) {
    Gather gather;
    u16 sequence = 0;
    Room *room;
    s32 error;

    room = func_01ED2458(session);
    if (room == NULL) {
        return 0x17;
    }
    if (message->type < 2) {
        u8 *data = message->data;
        u32 chunk;

        while (message->length != 0) {
            s32 *length;
            chunk = message->length;
            if (chunk > 0xF8) {
                chunk = 0xF8;
            }

            gather.count = 0;
            gather.total = 0;
            length = &gather.piece[0].length;
            *length = chunk;
            gather.total += chunk;
            gather.piece[0].data = data;
            gather.count++;
            data += chunk;
            func_01EA4F08(message->link, &sequence);
            error = func_01EA42D8(D_00167F3C->send(session->connection, room->id, 0, sequence, message->type, &gather));
            if (error != 0) {
                return error;
            }
            message->length -= chunk;
        }
        /* FAKEMATCH: a dead store, deleted by the flow pass. It makes the last use of chunk the later one in the second cse pass, which then
         * compares chunk and not the loaded length (canon_reg keeps the register that lives longest). */
        chunk = 0;
    } else {
        s32 capacity;

        if (room->stream != NULL) {
            if (message->type != func_01ED3310(room->stream)) {
                func_01ED3278(room->stream);
                room->stream = NULL;
                room->stream = func_01ED3000(message->type, 1);
                func_01ED32B8(room->stream);
            }
        } else {
            room->stream = func_01ED3000(message->type, 1);
            func_01ED32B8(room->stream);
        }
        if (room->stream == NULL) {
            return 0x16;
        }
        capacity = func_01ED3318(room->stream) * 4;
        {
        u8 *output = D_001B73E0;
        {
        s32 size;
        do {
            size = func_01ED3320(room->stream, message->data, message->length, output, capacity);
            message->length = 0;
            if (size != 0) {
                gather.count = 0;
                gather.total = 0;
                gather_put(&gather, output, size);
                error = func_01EA42D8(D_00167F3C->send(session->connection, room->id, 0, 0, message->type, &gather));
                if (error != 0) {
                    return error;
                }
            }
        } while (size != 0);
        }
        }
    }
    func_01EAB270(room->lock);
    return 0;
}
