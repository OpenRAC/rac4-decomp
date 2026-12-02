/* PAL SCES_532.85 near miss.
 * SIZE 272/292. The candidate folds reloads of the spawned object between the initialization stores.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004951B8 nonmatching/pal/l01_dreadzone_station/func_L01_004951B8.c --diff
 */
typedef int u128 __attribute__((mode(TI)));

extern u8 *func_0046C1F0(s32 classId, s32 privateSize);
extern void func_0046C6B0(u8 *object);
extern void func_L01_00495340(u8 *object, s32 mode);
extern void func_0046CAB8(u8 *object, u8 *out, u8 *out2);
extern void func_004746B8(u8 *spawn);
extern void func_00470FD0(u8 *spawn);

/* Spawn class 0x24AE on this object, or run func_0046C6B0 when the spawn fails. */
void func_L01_004951B8(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    u8 stack[8];
    u8 *spawn = func_0046C1F0(0x24AE, 0x80);
    u16 bits;
    u8 *link;

    *(u8 **)(state + 0x60) = spawn;
    if (spawn == NULL) {
        func_0046C6B0(object);
        return;
    }
    *(s32 *)(state + 0x64) = 0;
    func_L01_00495340(object, 1);
    *(s32 *)(object + 0x98) = 0;
    object[0x31] = 1;
    *(u16 *)(object + 0x34) &= 0xFFFE;
    func_0046CAB8(object, stack, stack + 4);
    bits = *(u16 *)stack;
    *(u16 *)(object + 0x74) = bits;
    *(u16 *)(spawn + 0x74) = bits;
    func_004746B8(*(u8 **)(state + 0x60));
    func_00470FD0(*(u8 **)(state + 0x60));
    spawn = *(u8 **)(state + 0x60);
    *(u16 *)(spawn + 0x34) |= 1;
    spawn[0x31] = 0;
    link = *(u8 **)(spawn + 0x24);
    *(s32 *)(spawn + 0x98) = *(s32 *)(link + 0x10);
    spawn[0x20] = 5;
    spawn[0x30] = 0x40;
    *(u16 *)(spawn + 0x32) = 0x40;
    *(u128 *)(spawn + 0xF0) = *(u128 *)(object + 0xF0);
    *(s32 *)(state + 0x58) = 1;
    *(f32 *)(state + 0x54) = 4.0f;
    *(u16 *)(object + 0x36) |= 0x10;
}
