/* Not matching yet: SIZE ours 88 / disc 72 (tools/try_func.py func_0013B320 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G8 */
typedef struct PadSifCommandPacket {
    u8 pad0[0xC];
    s32 arg;
} PadSifCommandPacket;
extern s32 D_00167C20;
extern void *D_001AF280;

void func_0013B320(PadSifCommandPacket *packet) {
    void (*callback)(s32) = (void (*)(s32))D_00167C20;

    if (callback != 0) {
        void *saved_gp = CpuLoadGp(&D_001AF280);
        callback(packet->arg);
        CpuSetGp(saved_gp);
    }
    CpuSync();
    CpuEnableInt();
}
