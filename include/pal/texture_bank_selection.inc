    if (which == 0) {
        u8 *t = D_001DFCE0;
        s32 *p = D_001DFD70;

        bundle = *(s32 **)(t + 4);
        out = (u64 *)(t + 0x10);
        countp = (s32 *)(t + 8);
        tbp = p[12];
        cbp = p[6];
        *(s32 *)t = id;
    } else {
        u8 *t = D_001DFCE0;
        s32 *p = D_001DFD70;

        bundle = *(s32 **)(t + 0x24);
        out = (u64 *)(t + 0x30);
        countp = (s32 *)(t + 0x28);
        tbp = p[13];
        *(s32 *)(t + 0x20) = id;
        cbp = p[7];
    }
