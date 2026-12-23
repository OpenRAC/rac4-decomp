/* Not matching yet: BYTES 0/56, kept out of src/ by the build rules (volatile 1) (tools/try_func.py func_00159570 --diff). Not part of the build. */
/* The reply block of the sound driver's remote calls. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Request;

s32 D_0021DCB4 = 0;
extern volatile Request D_001C1F80[];
extern s32 func_00137FB0(void);

/* Return the last value the sound driver sent back, or the CD status when the driver is not
 * loaded. */
s32 func_00159570(void) {
    if (D_0021DCB4 == 0) {
        return func_00137FB0();
    }
    return D_001C1F80[0].f10;
}
