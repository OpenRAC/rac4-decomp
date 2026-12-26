/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B9720 (src/levels/39_multiplayer_menu/L39_004B9160.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern s64 net_socket_receive_call_mp(s32, void *, s32, s32);
extern s32 *net_errno_ptr_forward(void);
extern s32 dnas_socket_error(s32);
extern void libc_strncpy(void *, void *, s32);
extern s32 dnas_random_menu(void);
extern u8 libc_ctype_table[];

/* Read the HTTP status and consume headers through the blank line on
 * fd. Return the status code or a negative error. */
s32 dnas_read_http_status(s32 fd) {
    char status_line[5];
    char current;
    char previous;
    char *byte;
    s32 ret;
    s32 i;

    ret = 0;
    byte = &current;
    DNAS_BEGIN(func_L00_004F5520, 0, func_L00_004F9150);
    libc_strncpy(status_line, DNAS_STRING("HTTP/"), 5);
    DNAS_END(func_L00_004F5520, 0, func_L00_004F9150);
    for (i = 0; i < 5 && ret >= 0; i++) {
        if (net_socket_receive_call_mp(fd, byte, 1, 0) < 0) {
            ret = dnas_socket_error(*net_errno_ptr_forward());
        } else if (current != status_line[i]) {
            ret = -0x25A;
        }
    }
    if (ret >= 0) {
        while (!(*(libc_ctype_table + current) & 8) && ret >= 0) {
            if (net_socket_receive_call_mp(fd, byte, 1, 0) < 0) {
                ret = dnas_socket_error(*net_errno_ptr_forward());
            }
        }
        for (i = 0; i < 3 && ret >= 0; i++) {
            if (net_socket_receive_call_mp(fd, byte, 1, 0) < 0) {
                ret = dnas_socket_error(*net_errno_ptr_forward());
            } else if (*(libc_ctype_table + current) & 4) {
                ret = ret * 10 + current - '0';
            } else {
                ret = -0x25A;
            }
        }
        if (ret >= 0) {
            i = 0;
            while (ret > 0) {
                previous = current;
                if (net_socket_receive_call_mp(fd, byte, 1, 0) < 0) {
                    ret = dnas_socket_error(*net_errno_ptr_forward());
                } else {
                    if (current == 0) {
                        ret = -0x25A;
                    }
                    if (current == '\n' && previous == '\r') {
                        i++;
                    } else if (current != '\r') {
                        i = 0;
                    }
                    if (i == 2) {
                        break;
                    }
                }
            }
        }
    }
    {
        u8 *q = (u8 *)&current;
        u32 k;

        for (k = 0; k < sizeof(current); k++) {
            q[k] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)&previous;
        u32 k;

        for (k = 0; k < sizeof(previous); k++) {
            q[k] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)status_line;
        u32 k;

        for (k = 0; k < sizeof(status_line); k++) {
            q[k] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)&byte;
        u32 k;

        for (k = 0; k < sizeof(byte); k++) {
            q[k] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    return ret;
}
