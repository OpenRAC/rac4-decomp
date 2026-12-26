#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct InboxRowList {
    u8 pad00[4];
    s32 f4;
    u32 row_count;
} InboxRowList;

typedef struct InboxCommand {
    u8 pad00;
    u8 f1;
    u8 pad02[2];
    u32 state;
    InboxRowList *rows;
    u32 result;
} InboxCommand;

extern char str_msgs_u[];
extern char str_msgs_u_inbox_idx[];

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 net_file_upload(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_L00_0076CDB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0076CE28(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 func_L00_0076CED0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void mp_mail_entry_begin_save(s32 *arg0);
extern s32 mp_mail_entry_start_transfer(u8 *request);
extern void mp_mail_pool_reset(InboxRowList *arg0);
extern void *mp_mail_pool_get(InboxRowList *arg0, u32 arg1);
extern void mp_mail_inbox_index_loaded(s32 a0, s32 a1, s32 arg2, InboxCommand *arg3);
extern s32 mp_mail_inbox_index_deleted(s32 a1, s32 a2, s32 a3, char *a4);
extern void mp_mail_inbox_save_done_ntsc(s32 unused0, s32 unused1, s32 flag, InboxCommand *ctx);
extern s32 mp_mail_inbox_index_listed(s32 unused0, void *result, s32 unused2, InboxCommand *context);
extern void mp_mail_inbox_message_listed();

/* Steps the inbox command state machine: builds the message paths and queues each request. */
void mp_mail_inbox_step(InboxCommand *cmd)
{
    s32 *user = *(s32 **)((u8 *)mp_session_pal + 0x34);
    s32 service = *(s32 *)((u8 *)mp_session_pal + 0x40);
    s32 id = *user;
    s8 path[0x80];

    switch (cmd->state) {
    case 0:
        libc_sprintf(path, str_msgs_u_inbox_idx, id);
        cmd->f1 = 0;
        cmd->result = func_L00_0076CED0(service, (s32)path, (s32)mp_mail_inbox_index_listed, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 7;
        }
        break;
    case 1:
        mp_mail_pool_reset(cmd->rows);
        cmd->state = 4;
        break;
    case 2:
        libc_sprintf(path, str_msgs_u_inbox_idx, id);
        cmd->result = func_L00_0076CDB0(service, (s32)path, (s32)mp_mail_inbox_index_deleted, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 8;
        }
        break;
    case 3: {
        s32 count = cmd->rows->f4;

        libc_sprintf(path, str_msgs_u_inbox_idx, *user);
        cmd->result = func_L00_0076CE28(service, (s32)path, id, (s32)cmd->rows, count,
                                        (s32)mp_mail_inbox_index_loaded, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 9;
        }
        break;
    }
    case 4:
        libc_sprintf(path, str_msgs_u, *user);
        cmd->result = func_L00_0076CED0(service, (s32)path, (s32)mp_mail_inbox_message_listed, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 10;
        }
        break;
    case 6: {
        u32 i = 0;

        if (cmd->rows->row_count != 0) {
            do {
                if (mp_mail_entry_start_transfer(mp_mail_pool_get(cmd->rows, i))) {
                    cmd->state = 2;
                }
                i += 1;
            } while (i < cmd->rows->row_count);
        }
        break;
    }
    case 5:
        libc_sprintf(path, str_msgs_u_inbox_idx, *user);
        cmd->result = net_file_upload(service, (s32)path, (s32)cmd->rows, cmd->rows->f4,
                                        (s32)mp_mail_inbox_save_done_ntsc, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            u32 i = 0;
            s32 *row;

            if (cmd->rows->row_count != 0) {
                do {
                    row = mp_mail_pool_get(cmd->rows, i);
                    if (*row & 2) {
                        mp_mail_entry_begin_save(row);
                    }
                    i += 1;
                } while (i < cmd->rows->row_count);
            }
            cmd->state = 11;
        }
        break;
    }
}
