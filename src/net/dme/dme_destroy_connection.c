/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p[0x46C]; s32 f46C; } Obj;
extern s32 dme_connections[];
void func_01EA48A8(Obj *, s32);
void dme_free_slot(s32 *);
/* Frees every client record of a connection and then releases its transport slot. */
void dme_destroy_connection(Obj *connection) {
    s32 i;
    if (connection == 0) {
        return;
    }
    for (i = 0; i < 256; i++) {
        func_01EA48A8(connection, i);
    }
    dme_free_slot(&dme_connections[connection->f46C]);
}
