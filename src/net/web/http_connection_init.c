/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HttpConnection HttpConnection;
struct HttpConnection {
    void *methods;
    s32 state;
    char _p8[0x10];
    s32 is_socket_open;
    s32 host_address;
    s32 socket;
    char _p24[0x114];
    s32 heap;
    char _p13C[0x8974];
    s32 has_long_redirect;
    s32 redirect_has_fields;
    char _p8AB8[0x4];
    s32 listener;
    s32 listener_context;
};

void http_connection_reset(void *, s32);
void http_connection_set_heap(void *, s32);
void timer_construct(void *, s32);
void string_pair_list_init(void *);
void http_connection_base_construct();
extern s32 http_connection_vtable[];

/* Constructs an HTTP connection: sets up its method table and sub-objects, records the heap and
   calls the initializer with `arg2`. */
void http_connection_init(HttpConnection *connection, s32 heap, s32 arg2) {
    http_connection_base_construct();
    connection->methods = http_connection_vtable;
    string_pair_list_init((void *)((u8 *)connection + 0x13C));
    timer_construct((void *)((u8 *)connection + 0x540), 0);
    string_pair_list_init((void *)((u8 *)connection + 0x86AC));
    connection->state = 0;
    http_connection_set_heap(connection, 0);
    connection->has_long_redirect = 0;
    connection->heap = heap;
    connection->redirect_has_fields = 0;
    connection->listener = 0;
    connection->listener_context = 0;
    connection->is_socket_open = 0;
    connection->host_address = 0;
    connection->socket = 0;
    http_connection_reset(connection, arg2);
}
