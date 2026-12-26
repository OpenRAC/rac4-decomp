/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
typedef struct NetConnection NetConnection;
struct NetConnection { u8 pad[0x8C]; NetConnection *next; };
typedef struct { u8 pad[0xC]; NetConnection *head; } Net;

/* Unlinks a connection from the endpoint's list. */
void net_endpoint_remove_connection(Net *endpoint, NetConnection *connection)
{
    NetConnection *other;
    if (endpoint->head == connection) {
        endpoint->head = connection->next;
        return;
    }
    for (other = endpoint->head; other; other = other->next) {
        if (connection == other->next) {
            other->next = connection->next;
            break;
        }
    }
}
