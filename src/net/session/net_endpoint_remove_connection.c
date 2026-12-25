/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
typedef struct Peer Peer;
struct Peer { u8 pad[0x8C]; Peer *f8C; };
typedef struct { u8 pad[0xC]; Peer *head; } Net;

/* Unlinks a connection from the endpoint's list. */
void net_endpoint_remove_connection(Net *endpoint, Peer *connection)
{
    Peer *other;
    if (endpoint->head == connection) {
        endpoint->head = connection->f8C;
        return;
    }
    for (other = endpoint->head; other; other = other->f8C) {
        if (connection == other->f8C) {
            other->f8C = connection->f8C;
            break;
        }
    }
}
