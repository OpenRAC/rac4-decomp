/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad[0x468];
    s32 f468;
} Type1;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(Type1 *);
    u8 pad1C[4];
    s32 (*f20)(Type1 *, u16);
    u8 pad24[4];
    s32 (*f28)(Type1 *);
    u8 pad2C[0x38];
    s32 (*f64)(Type1 *, u16);
} Type2;

extern void func_01EA21A0(Type1 *, s32, s32, s32, s32);
extern Type2 *D_00167F30;

/* Callback for the end of a peer connection: on success it installs the local client, otherwise
   it fails the connect. For server-type connections the result goes to the session hook. */
void dme_on_peer_ready(u16 client, s32 client_count, s32 error, Type1 *connection) {
    if (connection == NULL) {
        return;
    }
    if (connection->f468 == 2) {
        if (error == 0 && client != 0xFFFE) {
            func_01EA21A0(connection, client, 1, client_count, 0);
            if (D_00167F30 != NULL && D_00167F30->f18(connection) != 0) {
                D_00167F30->f20(connection, client);
            }
        } else {
            func_01EA21A0(connection, 0x100, 0, 0, 1);
        }
    } else {
        if (D_00167F30 != NULL && D_00167F30->f18(connection) != 0) {
            if (error == 0 && client != 0xFFFE) {
                D_00167F30->f20(connection, client);
            } else {
                D_00167F30->f28(connection);
                D_00167F30->f64(connection, 0xFFFE);
            }
        }
    }
}
