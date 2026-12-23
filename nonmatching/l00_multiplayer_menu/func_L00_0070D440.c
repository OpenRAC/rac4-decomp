/* Not matching yet: BYTES 27/200 (tools/try_func.py func_L00_0070D440 --diff). Not part of the build. */
typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

extern Slot D_003B1738[];
extern u8 D_003F40B8[];
extern s32 D_003F41B8[];
extern char D_002233B8;
extern void func_L00_00710110(void);

s32 D_00220B04 = 0;
u8 D_00220B0A = 0;
s32 D_00220B0C = 0;
u8 D_00220B14 = 0;
u8 D_00220B15 = 0;
s32 D_00220B18 = 0;
s32 D_00220B1C = 0;
s32 D_00220B20 = 0;
s32 D_00220B24 = 0;
u8 D_00220B28 = 0;

/* Resets the menu's session state and its five player slots, then refreshes. */
void func_L00_0070D440(void) {
    s32 i;

    D_003F40B8[0] = 0;
    D_00220B0A = 0;
    for (i = 0; i < 5; i++) {
        D_003F41B8[i] = -1;
    }
    D_00220B0C = -1;
    D_00220B1C = -1;
    D_00220B20 = -1;
    D_00220B24 = -1;
    D_00220B14 = 0;
    D_00220B15 = 0;
    D_00220B18 = 0;
    D_00220B28 = 0;
    D_002233B8 = 0;
    for (i = 0; i < 5; i++) {
        D_003B1738[i].f0 = -1;
        D_003B1738[i].f4 = 0;
        D_003B1738[i].f8 = 0;
        D_003B1738[i].fC = -1;
        D_003B1738[i].f10 = 0;
        D_003B1738[i].f20 = 0;
        D_003B1738[i].f24 = -1;
        D_003B1738[i].f28 = D_00220B04;
    }
    func_L00_00710110();
}
