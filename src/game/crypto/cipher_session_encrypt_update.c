/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void mem_copy_checked(s32 arg0, s32 arg1, u32 arg2);
extern s32 alg_cipher_slot_update(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

/* Encrypts input into output, holding a partial block in the session buffer, and stores the
   bytes written in *arg2. Padding mode 2 passes the data straight to the cipher; returns 0x218
   when the output is too small, else 0 or an error. */
s32 cipher_session_encrypt_update(u8 *session, s32 output, u32 *output_length, u32 output_size, u32 input, u32 input_length, s32 arg6, s32 arg7) {
    u32 sp0;
    u32 *sp4;
    s32 sp8;
    u32 temp_s7;
    u32 temp_fp;
    u32 temp_s1;
    u32 temp_s2;
    u32 temp_s3;
    u32 temp_s5;
    u32 temp_s6;
    s32 var_s4;
    s32 var_v0;
    u32 var_v1;

    temp_s7 = input;
    temp_fp = input_length;
    sp4 = output_length;
    *output_length = 0;
    sp0 = 0;
    sp8 = arg7;
    temp_s2 = *(u32 *)(session + 0x6C);
    temp_s1 = *(u32 *)(session + 0x74);
    if (*(s32 *)(session + 0x64) == 2) {
        var_v0 = 0x218;
        if (output_size < temp_fp) {
            return var_v0;
        }
        return alg_cipher_slot_update(session + 0x10, *(s32 *)(session + 0x48), *(s32 *)(session + 0x58), output, (s32)sp4, (s32)temp_s7, (s32)temp_fp, arg7);
    }
    temp_s6 = temp_s2 + temp_fp;
    if (temp_s6 < temp_s1) {
        mem_copy_checked(*(s32 *)(session + 0x70) + temp_s2, temp_s7, temp_fp);
        *(u32 *)(session + 0x6C) = *(u32 *)(session + 0x6C) + temp_fp;
        return 0;
    }
    temp_s5 = (temp_s6 / temp_s1) * temp_s1;
    var_v0 = 0x218;
    if (output_size < temp_s5) {
        return var_v0;
    }
    var_s4 = output;
    sp0 = 0;
    temp_s3 = temp_s7;
    if (temp_s2 != 0) {
        temp_s3 = *(u32 *)(session + 0x70);
        mem_copy_checked(temp_s3 + temp_s2, temp_s7, temp_s1 - temp_s2);
        var_v0 = alg_cipher_slot_update(session + 0x10, *(s32 *)(session + 0x48), *(s32 *)(session + 0x58), var_s4, (s32)&sp0, (s32)temp_s3, (s32)temp_s1, sp8);
        if (var_v0 != 0) {
            return var_v0;
        }
        var_v1 = sp0;
        var_s4 += var_v1;
        *sp4 = var_v1;
        temp_s3 = temp_s7 + temp_s1 - temp_s2;
    } else {
        var_v1 = 0;
    }
    if (var_v1 < temp_s5) {
        var_v0 = alg_cipher_slot_update(session + 0x10, *(s32 *)(session + 0x48), *(s32 *)(session + 0x58), var_s4, (s32)&sp0, (s32)temp_s3, (s32)(temp_s5 - var_v1), sp8);
        if (var_v0 != 0) {
            return var_v0;
        }
        *sp4 = *sp4 + sp0;
    }
    if (temp_s5 < temp_s6) {
        temp_s2 = temp_s6 - temp_s5;
        mem_copy_checked(*(s32 *)(session + 0x70), temp_s7 + temp_fp - temp_s2, temp_s2);
        *(u32 *)(session + 0x6C) = temp_s2;
    } else {
        *(u32 *)(session + 0x6C) = 0;
    }
    return 0;
}
