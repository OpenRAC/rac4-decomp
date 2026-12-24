/* Not matching yet: SIZE ours 112 / disc 104 (tools/try_func.py func_00136DA8 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G8 */
extern s32 func_00137448(s32);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern s32 D_001AD5C0;
extern void *D_001AD5C4;

s32 func_00136DA8(s32 callback) {
    s32 previous;
    s32 interrupts_were_enabled;

    if (func_00137448(1) != 0) {
        return 0;
    }
    interrupts_were_enabled = func_0012D420();
    previous = D_001AD5C0;
    D_001AD5C0 = callback;
    *(void * volatile *)&D_001AD5C4 = CpuGp();
    if (interrupts_were_enabled != 0) {
        func_0012D470();
    }
    return previous;
}
