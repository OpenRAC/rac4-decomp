/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SslLink SslLink;
struct SslLink {
    char _p0[0x34];
    NetControlNode *server_certificate;
    char _p38[0x3E4];
    void *receive_buffer;
    void *app_data_buffer;
};

void cert_destroy(s32);
extern s32 ssl_link_count;
extern void (*ssl_free_callback)(void *);

/* Frees a secure link, its buffers and the server certificate. Returns 0. */
s32 ssl_link_destroy(SslLink *link) {
    NetControlNode *node;

    if (link != NULL) {
        node = link->server_certificate;
        if (node != 0) {
            cert_list_remove(node);
            cert_destroy((s32)link->server_certificate);
        }
        ssl_free_callback(link->app_data_buffer);
        ssl_free_callback(link->receive_buffer);
        ssl_free_callback(link);
        ssl_link_count -= 1;
    }
    return 0;
}
