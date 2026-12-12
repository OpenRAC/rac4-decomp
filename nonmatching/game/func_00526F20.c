/* Not matching yet: BYTES 8/180 (tools/try_func.py func_00526F20 --diff). Not part of the build. */
extern void func_00526E80(u8 *object, s32 bit);
extern u8 D_00171D3D[];
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_0021DDB8;
extern s32 D_003D3E48[];
extern s32 D_23F280[];
extern s16 D_23F2AC[];

/* When enabled and idle, loads the two table words for the bit into the shared record and sets the bit's flag. */
void func_00526F20(u8 *object, s32 bit) {
    if (D_0021EDD4 == 0 && D_0021EDD8 == 0) {
        return;
    }
    if (D_00171D3D[0] == 0) {
        return;
    }
    if (object[0x266D] == 0) {
        return;
    }
    if (D_0021DDB8 < 10) {
        return;
    }
    if (D_23F280[0] == 1) {
        return;
    }
    if (D_23F2AC[0] > 0) {
        return;
    }
    D_23F280[5] = D_003D3E48[bit * 2 + 1];
    D_23F280[2] = D_003D3E48[bit * 2];
    func_00526E80(object, bit);
}
