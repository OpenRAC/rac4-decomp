#include "common.h"
#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

typedef struct MpMailOutboxRows {
    u8 pad00[4];
    s32 f4;
    u32 entry_count;
} MpMailOutboxRows;

typedef struct MpMailOutboxCommand {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[3];
    s32 current_file_slot;
    s32 write_file_slot;
    u32 state;
    MpMailOutboxRows *rows;
    u32 result;
    u32 index;
    u8 f2C;
    u8 pad2D[3];
    s32 f30;
} MpMailOutboxCommand;

extern char str_msgs_u_out[];
extern char str_msgs_u_out_idx[];
extern char mp_mail_outbox_list_pattern[];

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 net_file_upload(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_L00_0076CDB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0076CE28(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 func_L00_0076CED0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void mp_mail_entry_begin_save(s32 *arg0);
extern void mp_mail_entry_format_path(s32 *arg0, u8 *arg1);
extern s32 mp_mail_entry_start_transfer(u8 *request);
extern void mp_mail_pool_reset(MpMailOutboxRows *arg0);
extern void *mp_mail_pool_get(MpMailOutboxRows *arg0, u32 arg1);
extern void mp_mail_outbox_index_listed(s32 unused0, u8 *arg1, s32 unused2, u8 *arg3);
extern void mp_mail_outbox_index_loaded(s32 a0, s32 a1, s32 arg2, void *arg3);
extern void mp_mail_outbox_index_deleted(s32 u0, s32 u1, s32 u2, u8 *a3);
extern void mp_mail_outbox_message_listed(s32 unused, void *source, s32 skip, u8 *record);
extern void mp_mail_outbox_save_done(s32 unused0, s32 unused1, s32 flag, void *ctx);

/* Steps the outbox command state machine: builds the message paths and queues each request. */
void mp_mail_outbox_step(MpMailOutboxCommand *cmd)
{
    s32 *user = *(s32 **)((u8 *)mp_session + 0x34);
    s32 service = *(s32 *)((u8 *)mp_session + 0x40);
    s32 id = *user;
    s8 path[0x80];

    switch (cmd->state) {
    case 0:
        libc_sprintf(path, str_msgs_u_out, id);
        cmd->current_file_slot = -1;
        cmd->f10 = 0;
        cmd->f30 = 0;
        cmd->result = func_L00_0076CED0(service, (s32)mp_mail_outbox_list_pattern, (s32)mp_mail_outbox_index_listed, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 7;
        }
        break;
    case 1:
        mp_mail_pool_reset(cmd->rows);
        cmd->write_file_slot = 0;
        cmd->state = 2;
        break;
    case 2:
        libc_sprintf(path, str_msgs_u_out_idx, id, cmd->write_file_slot);
        cmd->result = func_L00_0076CDB0(service, (s32)path, (s32)mp_mail_outbox_index_deleted, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 8;
        }
        break;
    case 3: {
        s32 count = cmd->rows->f4;

        libc_sprintf(path, str_msgs_u_out_idx, id, cmd->current_file_slot);
        cmd->result = func_L00_0076CE28(service, (s32)path, id, (s32)cmd->rows, count,
                                        (s32)mp_mail_outbox_index_loaded, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 9;
        }
        break;
    }
    case 4: {
        s32 *row = 0;
        s32 found = 0;

        if (cmd->index < cmd->rows->entry_count) {
            do {
                row = mp_mail_pool_get(cmd->rows, cmd->index);
                if (*row == 0) {
                    cmd->index++;
                } else {
                    found = 1;
                }
            } while (!found && cmd->index < cmd->rows->entry_count);
        }
        if (found) {
            mp_mail_entry_format_path(row, (u8 *)path);
            cmd->f2C = 0;
            cmd->result = func_L00_0076CED0(service, (s32)path, (s32)mp_mail_outbox_message_listed, (s32)cmd);
            if (cmd->result != 0xFFFFFFFF) {
                cmd->state = 10;
            }
        } else {
            cmd->state = 6;
        }
        break;
    }
    case 6: {
        u32 i = 0;
        s32 *row;

        if (cmd->rows->entry_count != 0) {
            do {
                row = mp_mail_pool_get(cmd->rows, i);
                if (*row != 0 && mp_mail_entry_start_transfer((u8 *)row)) {
                    cmd->state = 2;
                    cmd->write_file_slot = cmd->current_file_slot ^ 1;
                }
                i += 1;
            } while (i < cmd->rows->entry_count);
        }
        break;
    }
    case 5: {
        s32 count = cmd->rows->f4;

        cmd->current_file_slot = cmd->write_file_slot;
        libc_sprintf(path, str_msgs_u_out_idx, *user, cmd->write_file_slot);
        cmd->result = net_file_upload(service, (s32)path, (s32)cmd->rows, count,
                                        (s32)mp_mail_outbox_save_done, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            u32 i = 0;
            s32 *row;

            if (cmd->rows->entry_count != 0) {
                do {
                    row = mp_mail_pool_get(cmd->rows, i);
                    if (*row & 2) {
                        mp_mail_entry_begin_save(row);
                    }
                    i += 1;
                } while (i < cmd->rows->entry_count);
            }
            cmd->state = 11;
        }
        break;
    }
    }
}
