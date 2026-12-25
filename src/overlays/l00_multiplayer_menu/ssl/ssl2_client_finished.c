/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C0E50 (src/levels/39_multiplayer_menu/L39_004C0E50.c, GPL-3.0), the same code in both games. */

typedef struct C_004C0E50 {
    s32 length;
    u8 *data;
} C_004C0E50;
typedef struct E_004C0E50 {
    u8 _00[0x90];
    s32 conn_id_length;
    u8 conn_id[16];
} E_004C0E50;
typedef struct Type1 {
    u8 _00[0x30];
    s32 state;
    u8 _34[0x3C - 0x34];
    C_004C0E50 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 _48[0x50 - 0x48];
    E_004C0E50 *s2;
} Type1;
extern void *libc_memcpy(void *, const void *, unsigned int);
extern s32 ssl2_do_write(Type1 *);
/* Builds the SSLv2 client finished message from the connection id and writes it. */
s32 ssl2_client_finished(Type1 *ssl) {
    u8 *body;
    if (ssl->state == 0x1040) {
        body = ssl->init_buf->data;
        *(body++) = 3;
        libc_memcpy(body, ssl->s2->conn_id, (unsigned int)ssl->s2->conn_id_length);
        ssl->state = 0x1041;
        ssl->init_num = ssl->s2->conn_id_length + 1;
        ssl->init_off = 0;
    }
    return ssl2_do_write(ssl);
}
