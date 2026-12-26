#include "common.h"
#include "names/levels.h"

// Clear the bytes +0x11C..+0x121, +0x154 and +0x174..+0x176.

typedef struct MpSessionService {
    char _p0[0x11C];
    u8 use_default_key;
    u8 connect_pending;
    u8 connected;
    u8 server_connect_pending;
    u8 server_connected;
    u8 query_pending;
    char _p122[0x154 - 0x122];
    u8 close_pending;
    char _p155[0x174 - 0x155];
    u8 join_pending;
    u8 f175;
    u8 list_pending;
} MpSessionService;

/* Clears the connection and request flags of the session service and returns it. */
MpSessionService *mp_session_initialize(MpSessionService *session) {
    session->use_default_key = 0;
    session->connect_pending = 0;
    session->connected = 0;
    session->server_connect_pending = 0;
    session->server_connected = 0;
    session->query_pending = 0;
    session->close_pending = 0;
    session->join_pending = 0;
    session->f175 = 0;
    session->list_pending = 0;
    return session;
}
