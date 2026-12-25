/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct { Obj *obj; s32 f4; s32 f8; s32 fC; s32 f10; } Msg;
typedef struct { s32 f0; u32 n; void *ids; } Tbl_c;
struct Obj {
    char _p0[0x40C];
    Tbl_c *f40C;
    char _p410[0x20];
    void (*f430)(Msg *);
    s32 f434;
    char _p438[0x1C];
    s32 f454;
    char _p458[0x34];
    u8 f48C;
    char _p48D[3];
    u8 f490[0x10];
    s32 f4A0;
};

extern void *libc_memset(void *, s32, s32);
extern s32 dme_connection_at(u32 index);
extern s32 dme_close_connection(Obj *o);
extern s32 net_clock_elapsed_ms(void *arg0, u32 *arg1);
extern void net_id_table_remove_id(u32 id, Tbl_c *t);

/* For each of the four connections that has a delayed close pending, fires the close event once
   half a second has passed and closes the connection. */
s32 dme_finish_delayed_close(void) {
    Msg event;
    Obj *connection;
    u32 i;
    u32 elapsed_ms;

    i = 0;
    do {
        connection = (Obj *)dme_connection_at(i);
        if (connection != NULL && connection->f48C != 0) {
            net_clock_elapsed_ms(connection->f490, &elapsed_ms);
            if (elapsed_ms >= 0x1F5) {
                libc_memset(&event, 0, 0x14);
                connection->f454 = 0;
                event.f10 = connection->f434;
                event.obj = connection;
                event.f4 = 0;
                event.f8 = 0;
                event.fC = 0;
                connection->f430(&event);
                connection->f48C = 0;
                if (connection->f4A0 != 0) {
                    net_id_table_remove_id(i, connection->f40C);
                }
                dme_close_connection(connection);
            }
        }
        i++;
    } while (i < 4);
    return 0;
}
