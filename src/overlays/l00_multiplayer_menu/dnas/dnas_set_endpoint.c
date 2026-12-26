/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_strcpy(void *, void *);
extern s32 dnas_server_host[];
extern u16 dnas_server_port[];
extern s32 dnas_endpoint_is_set[];

/* Remembers the server name and port for the next connection and returns 0. */
s32 dnas_set_endpoint(void *host, s32 port) {
    u16 port_number = port;
    dnas_endpoint_is_set[0] = 1;
    libc_strcpy(dnas_server_host, host);
    dnas_server_port[0] = port_number;
    return 0;
}
