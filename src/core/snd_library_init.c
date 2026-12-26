#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x24];
    s32 ready;
} Channel;

typedef struct {
    s32 f0;
    u8 pad[0xC];
    s32 f10;
} Request;

extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern s32 libc_printf(const char *, ...);
extern s32 snd_send_sync_command(s32 cmd, s32 len, void *data);
extern char str_error_sce_sif_bind_rpc_in[], str_x_usr_local_989snd_ee_989snd[];
extern Channel snd_rpc_client, snd_load_rpc_client;
extern Request snd_cd_status;
extern s32 snd_command_buffer_primary[], snd_command_buffer_secondary[];
extern u8 D_001BF700[], D_001C0700[], snd_command_reply_buffer_primary[], snd_command_reply_buffer_secondary[];
extern u64 snd_bank_load_callback_arg;
extern u32 snd_bank_load_result;
s32 *snd_command_buffers[2] = { snd_command_buffer_primary, snd_command_buffer_secondary };
u8 *snd_command_reply_buffers[2] = { snd_command_reply_buffer_primary, snd_command_reply_buffer_secondary };
u8 *snd_command_callback_tables[2] = { D_001BF700, D_001C0700 };
s32 snd_error_messages_muted = 0;
s32 snd_bank_load_pending = 0;
s32 snd_bank_load_callback = 0;
s32 snd_command_buffer_free_bytes[2] = { 0xFFC, 0xFFC };

/* Sets up the two halves of the message buffers, connects to both services on the other processor, trying again until
 * each is there, and sends the first message. Bit 1 of flags keeps the messages about waiting quiet. */
void snd_library_init(s32 flags) {
    struct {
        Request *request;
        s32 flags;
    } msg;
    s32 i;

    snd_command_buffers[0] = snd_command_buffer_primary;
    snd_command_buffers[1] = snd_command_buffer_secondary;
    snd_command_reply_buffers[0] = snd_command_reply_buffer_primary;
    snd_command_reply_buffers[1] = snd_command_reply_buffer_secondary;
    snd_command_callback_tables[0] = D_001BF700;
    snd_command_callback_tables[1] = D_001C0700;
    if (flags & 2) {
        snd_error_messages_muted = 1;
    } else {
        snd_error_messages_muted = 0;
    }

    sif_rpc_init(0);
    do {
        if (sif_rpc_bind(&snd_rpc_client, 0x123456, 0) < 0) {
            libc_printf(str_error_sce_sif_bind_rpc_in, str_x_usr_local_989snd_ee_989snd, 0xB5);
            for (;;) {
            }
        }
        for (i = 9999; i != -1; i--) {
        }
    } while (snd_rpc_client.ready == 0);

    snd_bank_load_pending = 0;
    snd_bank_load_callback = 0;
    snd_bank_load_callback_arg = 0;
    snd_bank_load_result = 0;
    do {
        if (sif_rpc_bind(&snd_load_rpc_client, 0x123457, 0) < 0) {
            libc_printf(str_error_sce_sif_bind_rpc_in, str_x_usr_local_989snd_ee_989snd, 0xCA);
            for (;;) {
            }
        }
        for (i = 9999; i != -1; i--) {
        }
    } while (snd_load_rpc_client.ready == 0);

    snd_cd_status.f0 = 0;
    snd_cd_status.f10 = 0;
    snd_command_buffer_primary[0] = 0;
    snd_command_buffer_secondary[0] = 0;
    snd_command_buffer_free_bytes[0] = 0xFFC;
    snd_command_buffer_free_bytes[1] = 0xFFC;
    msg.flags = flags;
    msg.request = &snd_cd_status;
    snd_send_sync_command(0, 8, &msg);
}
