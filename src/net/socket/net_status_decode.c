/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s8 *libc_strchr(void *, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_strlen(u8 *);
extern s32 libc_strncmp(char *, char *, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 net_status_string_table[];
extern s32 str_abort_2[];
extern s32 str_busy[];
extern s32 str_line_in_use[];
extern s32 str_no_dialtone[];
extern s32 str_no_answer[];
extern s32 str_no_carrier[];
extern s32 str_auth_failed[];
extern s32 str_phase[];
extern s32 str_disconnect[];
extern s32 str_timeout[];

/* Splits the control service payload into the details record according to the status source
   kind, then derives an error code in the status record from the message prefix or a string
   table. */
void net_status_decode(u8 *payload, u8 *status, u8 *details)
{
    void *message;
    s32 *table_entry;
    s32 space;
    s32 v;
    u8 *s0;

    libc_memset(details, 0, 0x1FC);
    if (libc_strlen(payload) != 0) {
        space = (s32)libc_strchr(payload, 0x20);
        message = (space != 0) ? (void *)(space + 1) : NULL;
        if (*(s32 *)(status + 0x28) == 3) {
            libc_strncpy((char *)(details + 0x10C), (char *)payload, 0x50);
            s0 = payload + 0x50;
            libc_strncpy((char *)(details + 0xC), (char *)s0, 0x20);
            libc_strncpy((char *)(details + 0x15C), (char *)s0, 0x20);
            libc_strncpy((char *)(details + 0x17C), (char *)(payload + 0x80), 0x80);
        } else if (*(s32 *)(status + 0x28) == 4) {
            libc_strncpy((char *)(details + 0x8), (char *)(payload + 0x80), 0x80);
        }
        if (libc_strncmp((char *)payload, (char *)str_abort_2, 5) == 0) {
            if (libc_strcmp(message, (const u8 *)str_busy) == 0) {
                *(s32 *)(status + 0x2C) = -0x194;
            } else if (libc_strcmp(message, (const u8 *)str_line_in_use) == 0) {
                *(s32 *)(status + 0x2C) = -0x191;
            } else if (libc_strcmp(message, (const u8 *)str_no_dialtone) == 0) {
                *(s32 *)(status + 0x2C) = -0x191;
            } else if (libc_strcmp(message, (const u8 *)str_no_answer) == 0) {
                *(s32 *)(status + 0x2C) = -0x191;
            } else if (libc_strcmp(message, (const u8 *)str_no_carrier) == 0) {
                *(s32 *)(status + 0x2C) = -0x192;
            } else {
                *(s32 *)(status + 0x2C) = -0x1F3;
            }
            *(s32 *)details = 0x12D;
        } else {
            if (libc_strcmp(payload, (const u8 *)str_auth_failed) == 0) {
                *(s32 *)(status + 0x2C) = -0x12E;
                return;
            }
            table_entry = net_status_string_table;
            if (table_entry[0] != 0) {
                do {
                    if (libc_strcmp(message, (const u8 *)table_entry[0]) == 0) {
                        if (libc_strncmp((char *)payload, (char *)str_phase, 5) == 0) {
                            if (*(s32 *)(status + 0x28) == 3) {
                                v = table_entry[1];
                                *(s32 *)details = v;
                            } else {
                                v = table_entry[1];
                                *(s32 *)details = v;
                            }
                            *(s32 *)(details + 4) = v;
                        } else if (libc_strncmp((char *)payload, (char *)str_disconnect, 0xA) == 0 || libc_strncmp((char *)payload, (char *)str_timeout, 7) == 0) {
                            *(s32 *)(status + 0x2C) = table_entry[2];
                        }
                        return;
                    }
                    table_entry += 3;
                } while (table_entry[0] != 0);
            }
        }
    }
}
