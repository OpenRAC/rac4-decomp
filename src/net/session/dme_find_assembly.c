/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *arg0);
extern void *dme_assemblies_short[];

typedef struct {
    s32 in_use;
    s32 piece_count;
    s32 f8;
    s32 total_size;
    s32 bytes_received;
    s32 pieces_received;
    s32 connection;
    s32 client;
    s32 sender;
    s32 f24;
    s32 f28;
    u8 f2C;
    u8 f2D;
    u8 f2E[2];
    s32 buffer;
} MessageAssembly;

typedef struct {
    u8 f0;
    u8 f1;
    u8 piece_size[2];
    u16 piece_count;
    u8 f6[2];
    u8 f8;
    u8 f9[3];
    s32 total_size;
} MessagePieceHeader;

/* Finds the table entry matching the key, or claims a free one and fills it in. */
MessageAssembly *dme_find_assembly(s32 connection, s32 client, s32 sender, MessagePieceHeader *fragment) {
    s32 *table = (s32 *)dme_assemblies_short;
    MessageAssembly *entry = 0;
    u32 free_slot = -1;
    MessageAssembly *e;
    s32 *p;
    u32 i;

    if (table[0] == 0 && (dme_heap_calloc(table, 0x3400) != 0 || table[0] == 0)) {
        return 0;
    }
    i = 0;
    do {
        e = (MessageAssembly *)dme_assemblies_short[0] + i;
        if (e->in_use != 0) {
            if (e->connection == connection && e->client == client && e->sender == sender && e->f8 == fragment->f8 && e->piece_count == fragment->piece_count && e->total_size == fragment->total_size) {
                if (e->f2C == fragment->f0) {
                    if (e->f2D == fragment->f1) {
                        entry = e;
                        break;
                    }
                }
            }
        } else if (free_slot == -1) {
            free_slot = i;
        }
        i++;
    } while (i < 256);
    if (entry == 0) {
        if (free_slot != -1) {
            entry = (MessageAssembly *)dme_assemblies_short[0] + free_slot;
            p = &entry->buffer;
            libc_memset(entry, 0, 0x34);
            entry->in_use = 1;
            entry->connection = connection;
            entry->client = client;
            entry->sender = sender;
            entry->f2C = fragment->f0;
            entry->f2D = fragment->f1;
            entry->piece_count = fragment->piece_count;
            entry->f8 = fragment->f8;
            entry->total_size = fragment->total_size;
            dme_heap_calloc(p, (u32)entry->total_size);
            if (*p == 0) {
                dme_heap_free(p);
                entry->in_use = 0;
                entry = 0;
            }
        }
    }
    return entry;
}
