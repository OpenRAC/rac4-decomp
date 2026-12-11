/* Included inside an entry that selects its register and index tables. */
    u64 gs[12];
    s32 *countp;
    u64 *out;
    s32 tbp;
    s32 *bundle;
    s32 cbp;
    s32 *offp;
    s32 i;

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
    func_004E8758(1);
    func_0048A6E0(1);
    func_00163550(1);
    func_001638B0(0, (u32)bundle, D_001C20C0.list[id].headOff + D_001C20C0.x9AC, D_001C20C0.list[id].headSize,
                  0, 0, 0);
    offp = bundle;
    *countp = *offp++;
    for (i = 0; i < *countp;) {
        TexImage *img = (TexImage *)((u8 *)bundle + *offp);
        u8 *clut = img->clut;
        s32 cbp8 = cbp >> 8;
        s32 tbp8;
        s32 tbw;
        s32 lw;
        u64 tex0;

        func_00138E08(gs, cbp8, 1, 0, 0, 0, 16, 16);
        func_00126E20(0);
        tbp8 = tbp >> 8;
        func_00139130(gs, (u64 *)clut);
        cbp += 0x400;
        offp++;
        func_00131A08(0, 0);
        tbw = img->width >> 6;
        lw = 30 - plzcw_asm(img->width);
        if (tbw <= 0) {
            tbw = 1;
        }
        func_00138E08(gs, tbp8, tbw, 0x1B, 0, 0, img->width, img->height);
        func_00126E20(0);
        func_00139130(gs, (u64 *)img->pixels);
        func_00131A08(0, 0);
        tex0 = (u64)tbp8 | ((u64)tbw << 14) | ((u64)0x1B << 20) | ((u64)lw << 26) | ((u64)lw << 30)
             | ((u64)1 << 34) | ((u64)cbp8 << 37) | ((u64)4 << 61);
        out[i] = tex0;
        ((Regs *)PAL_TEXTURE_REGISTERS)[i].tex0 = tex0;
        PAL_TEXTURE_REGISTERS[i * 3 + 1] = 0xFFA0000000E0;
        PAL_TEXTURE_REGISTERS[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    func_00163550(1);
    func_001638B0(0, (u32)bundle, D_001C20C0.list[id].off + D_001C20C0.x9AC, D_001C20C0.list[id].size, 0, 0, 0);
    func_004636C0(bundle, 0, PAL_TEXTURE_INDICES, -1);
