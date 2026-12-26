/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void dnas_transport_ssl_init(void);
extern void dnas_connect_server(void);
extern void dnas_transport_send(void);
extern void dnas_transport_read(void);
extern void dnas_transport_close(void);
extern void dnas_transport_cleanup(void);
extern void dnas_transport_interrupt(void);
extern void dnas_set_endpoint(void);
extern void dnas_set_ssl_enabled(void);

/* fills a table of callbacks */
s32 dnas_init_transport_ops(void **arg0) {
    arg0[0] = dnas_transport_ssl_init;
    arg0[1] = dnas_connect_server;
    arg0[2] = dnas_transport_send;
    arg0[3] = dnas_transport_read;
    arg0[4] = dnas_transport_close;
    arg0[5] = dnas_transport_cleanup;
    arg0[6] = dnas_transport_interrupt;
    arg0[7] = dnas_set_endpoint;
    arg0[8] = dnas_set_ssl_enabled;
    return 0;
}
