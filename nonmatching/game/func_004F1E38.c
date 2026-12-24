/* Not matching yet: BYTES 25/100 (tools/try_func.py func_004F1E38 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G8 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; u8 p18[0x2C]; s32 f44; u8 p48[8]; s32 f50; s32 f54; s32 f58; s32 f5C; } ViBufResetView;
extern s32 func_004F0D68(ViBufResetView *vi_buf);
extern s32 func_004F1CA8(void *video_dec, s32 state);
extern void func_004F22C8();
extern s32 D_00221EA8;
extern s32 *D_0022000C[];
extern s32 func_004F1EA0();

void func_004F1E38(s32 video_dec) {
    volatile s32 *vo_buf;
    s32 frames_left;
    func_004F0D68(video_dec + 0x48);
    func_004F22C8(D_00221EA8);
    func_004F1EA0(video_dec);
    vo_buf = (volatile s32 *)D_0022000C[0];
    do { frames_left = vo_buf[3]; } while (frames_left != 0);
    func_004F1CA8(video_dec, 3);
}
