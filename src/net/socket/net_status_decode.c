/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern s8 *func_0011A700(void *, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_strlen(u8 *);
extern s32 libc_strncmp(char *, char *, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 D_001946B0[];
extern s32 D_00194780[];
extern s32 D_00194788[];
extern s32 D_00194790[];
extern s32 D_001947A0[];
extern s32 D_001947B0[];
extern s32 D_001947C0[];
extern s32 D_001947D0[];
extern s32 D_001947E0[];
extern s32 D_001947E8[];
extern s32 D_001947F8[];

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
        space = (s32)func_0011A700(payload, 0x20);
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
        if (libc_strncmp((char *)payload, (char *)D_00194780, 5) == 0) {
            if (libc_strcmp(message, (const u8 *)D_00194788) == 0) {
                *(s32 *)(status + 0x2C) = -0x194;
            } else if (libc_strcmp(message, (const u8 *)D_00194790) == 0) {
                *(s32 *)(status + 0x2C) = -0x191;
            } else if (libc_strcmp(message, (const u8 *)D_001947A0) == 0) {
                *(s32 *)(status + 0x2C) = -0x191;
            } else if (libc_strcmp(message, (const u8 *)D_001947B0) == 0) {
                *(s32 *)(status + 0x2C) = -0x191;
            } else if (libc_strcmp(message, (const u8 *)D_001947C0) == 0) {
                *(s32 *)(status + 0x2C) = -0x192;
            } else {
                *(s32 *)(status + 0x2C) = -0x1F3;
            }
            *(s32 *)details = 0x12D;
        } else {
            if (libc_strcmp(payload, (const u8 *)D_001947D0) == 0) {
                *(s32 *)(status + 0x2C) = -0x12E;
                return;
            }
            table_entry = D_001946B0;
            if (table_entry[0] != 0) {
                do {
                    if (libc_strcmp(message, (const u8 *)table_entry[0]) == 0) {
                        if (libc_strncmp((char *)payload, (char *)D_001947E0, 5) == 0) {
                            if (*(s32 *)(status + 0x28) == 3) {
                                v = table_entry[1];
                                *(s32 *)details = v;
                            } else {
                                v = table_entry[1];
                                *(s32 *)details = v;
                            }
                            *(s32 *)(details + 4) = v;
                        } else if (libc_strncmp((char *)payload, (char *)D_001947E8, 0xA) == 0 || libc_strncmp((char *)payload, (char *)D_001947F8, 7) == 0) {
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
