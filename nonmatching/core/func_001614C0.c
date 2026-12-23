/* Not matching yet: BYTES 0/104, kept out of src/ by the build rules (a private header) (tools/try_func.py func_001614C0 --diff). Not part of the build. */
s32 D_0021E020 = 0;
s32 D_0021E024 = 0;
extern s32 func_001528A0(s32);

/* Start the microphone capture if a headset is open and it is not running yet. Set ready to 1
 * only on a new start. Return 0 when it runs and 1 when there is no headset or it fails. */
s32 func_001614C0(s32 *ready) {
    *ready = 0;
    if (D_0021E020 == -1) {
        return 1;
    }
    if (D_0021E024 == 1) {
        if (D_0021E020 || ready) {
            return 0;
        } else {
            return 0;
        }
    }
    if (func_001528A0(D_0021E020) == 0) {
        *ready = 1;
        D_0021E024 = 1;
        return 0;
    }
    return 1;
}
