/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct DmeConnection DmeConnection;
typedef struct { DmeConnection *obj; s32 state; s32 reason; s32 error_code; s32 user_data; } DmeDisconnectEvent;
typedef struct { s32 f0; u32 n; void *ids; } DmeIdTable;
struct DmeConnection {
    char _p0[0x40C];
    DmeIdTable *id_table;
    char _p410[0x20];
    void (*disconnect_callback)(DmeDisconnectEvent *);
    s32 disconnect_user_data;
    char _p438[0x1C];
    s32 link_state;
    char _p458[0x34];
    u8 close_pending;
    char _p48D[3];
    u8 close_time[0x10];
    s32 use_id_table;
};

extern void *libc_memset(void *, s32, s32);
extern s32 dme_connection_at(u32 index);
extern s32 dme_close_connection(DmeConnection *o);
extern s32 net_clock_elapsed_ms(void *arg0, u32 *arg1);
extern void net_id_table_remove_id(u32 id, DmeIdTable *t);

/* For each of the four connections that has a delayed close pending, fires the close event once
   half a second has passed and closes the connection. */
s32 dme_finish_delayed_close(void) {
    DmeDisconnectEvent event;
    DmeConnection *connection;
    u32 i;
    u32 elapsed_ms;

    i = 0;
    do {
        connection = (DmeConnection *)dme_connection_at(i);
        if (connection != NULL && connection->close_pending != 0) {
            net_clock_elapsed_ms(connection->close_time, &elapsed_ms);
            if (elapsed_ms >= 0x1F5) {
                libc_memset(&event, 0, 0x14);
                connection->link_state = 0;
                event.user_data = connection->disconnect_user_data;
                event.obj = connection;
                event.state = 0;
                event.reason = 0;
                event.error_code = 0;
                connection->disconnect_callback(&event);
                connection->close_pending = 0;
                if (connection->use_id_table != 0) {
                    net_id_table_remove_id(i, connection->id_table);
                }
                dme_close_connection(connection);
            }
        }
        i++;
    } while (i < 4);
    return 0;
}
