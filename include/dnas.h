#ifndef DNAS_H
#define DNAS_H

/* The stubs around the encrypted blocks of Sony's DNAS client library (the resident menu and the
 * multiplayer menu, level 00). The library's matched C may have this assembly and no other, only
 * around the blocks the discs store encrypted (CONTRIBUTING.md, "Build fidelity";
 * docs/build/dnas.md).
 *
 * 183 runs of the library's code are stored encrypted in `.text`. Each sits inside a function,
 * between a stub that decrypts it and, for most, one that encrypts it again:
 *
 *     DNAS_BEGIN(func_L00_004F0420, 0, func_L00_004F9150);
 *     D_00489F20 = *a0;
 *     DNAS_END(func_L00_004F0420, 0, func_L00_004F9150);
 *
 * The arguments name the block: the function it is in, its number there (in address order, from
 * 0) and the driver the stub calls (`driver(block, k1, k2, k3)`). The fifteen random words each
 * block has on a disc (two of the record's and twelve filler words) are not written here: the
 * macros leave them zero, and the build fills them in from the disc's table and encrypts the
 * block (tools/dnas.py).
 *
 * The macros are rac3-decomp's (include/dnas.h there): Up Your Arsenal links the same library,
 * and its two discs show that the functions were C, that the stub's test, argument loads and call
 * were the compiler's, and that the two address loads, the `b` over the data, the filler and the
 * record were not. What Deadlocked's discs add:
 * - all 183 blocks of both discs decrypt to code of ee-gcc 2.96 `-O2 -G0`, with the same cipher and
 *   the same stubs (tools/dnas_blocks.py --check);
 * - rac3-decomp's C for 116 functions, written with these macros, builds to Deadlocked's stored bytes on
 *   both discs.
 * No register is pinned and nothing is scheduled by hand. Use them only where the disc has the
 * stub, with the function's own name and the block's number (tools/dnas_blocks.py --show prints a
 * function with its blocks decrypted and numbered). */

/* The stub in front of block `n` of function `fn`: when the record's flag is clear, decrypt the
 * block; then the `b` over the six filler words and the record {flag, k2, k3, k1, 0}. The build
 * writes the filler, k2 and k3; k1 is k2 ^ the block's length, which the record holds here. */
#define DNAS_BEGIN(fn, n, crypt) \
    { \
        unsigned int *dnas_r; \
        __asm__ __volatile__ ("la\t%0,dnas_rec_" #fn "_" #n : "=r" (dnas_r)); \
        if (dnas_r[0] == 0) { \
            int dnas_b; \
            __asm__ __volatile__ ("la\t%0,dnas_blk_" #fn "_" #n : "=r" (dnas_b)); \
            crypt(dnas_b, dnas_r[3], dnas_r[1], dnas_r[2]); \
        } \
        __asm__ __volatile__ ( \
            "b\tdnas_blk_" #fn "_" #n "\n" \
            "\t.word\t0,0,0,0,0,0\n" \
            "dnas_rec_" #fn "_" #n ":\n" \
            "\t.word\t0,0,0,dnas_end_" #fn "_" #n "-dnas_blk_" #fn "_" #n ",0\n" \
            "dnas_blk_" #fn "_" #n ":"); \
    }

/* What follows a block: the `b` over six filler words and the second record {k2e, k3e, k1e, 0}.
 * The allocator's blocks have only this: they are decrypted once and stay so. */
#define DNAS_END_ONCE(fn, n) \
    __asm__ __volatile__ ( \
        "dnas_end_" #fn "_" #n ":\n" \
        "\tb\tdnas_aft_" #fn "_" #n "\n" \
        "\t.word\t0,0,0,0,0,0\n" \
        "dnas_rec2_" #fn "_" #n ":\n" \
        "\t.word\t0,1,dnas_end_" #fn "_" #n "-dnas_blk_" #fn "_" #n ",0\n" \
        "dnas_aft_" #fn "_" #n ":")

/* The end of block `n` of function `fn`, and the call that encrypts it again. */
#define DNAS_END(fn, n, crypt) \
    { \
        unsigned int *dnas_r; \
        int dnas_e; \
        DNAS_END_ONCE(fn, n); \
        __asm__ __volatile__ ("la\t%0,dnas_rec2_" #fn "_" #n : "=r" (dnas_r)); \
        __asm__ __volatile__ ("la\t%0,dnas_end_" #fn "_" #n : "=r" (dnas_e)); \
        crypt(dnas_e, dnas_r[2], dnas_r[0], dnas_r[1]); \
    }

/* Text inside a block, stored where the code uses it so that it is encrypted with the code: a `b`
 * over it with a `nop` in its delay slot, two zero words, the text and its NUL, zero bytes up to
 * the next 8-byte boundary, a `nop` (the `b`'s target), then an adjacent `lui`/`addiu` of the text's
 * address. The value is that address; the compiler picks the register.
 *
 * No C form puts data inline in a function behind a branch: a literal or an array is the file's
 * data, outside the block, which is then shorter than the disc's. `volatile` because the asm puts
 * a branch and data into the instruction stream, `.set noreorder` because Sony's assembler would
 * otherwise fill its delay slots; it acts only on the asm's own instructions. rac3-decomp's
 * docs/build/dnas.md has the count of the sites and the forms that do not match.
 *
 * Use it only between a block's DNAS_BEGIN and its end, only where the decrypted block has this
 * sequence, with exactly one string literal that is the text stored there: no concatenated
 * literals (each part would get its own NUL), no macro name (it is stringized, not expanded), no
 * `%` (a format character in an asm with operands). */
#define DNAS_STRING(text) \
    ({ \
        char *dnas_s; \
        __asm__ __volatile__ ( \
            ".set\tpush\n" \
            "\t.set\tnoreorder\n" \
            "\tb\t9f\n" \
            "\tnop\n" \
            "\t.word\t0,0\n" \
            "8:\t.asciz\t" #text "\n" \
            "\t.align\t3\n" \
            "9:\tnop\n" \
            "\tla\t%0,8b\n" \
            "\t.set\tpop" : "=r" (dnas_s)); \
        dnas_s; \
    })

/* A binary table inside a block: DNAS_STRING's sequence around bytes instead of text, its address
 * loaded into `var` (one variable for all the tables of a function, as the discs have it). The two
 * certificate functions keep the DER objects they hand to OpenSSL's decoders this way.
 *
 *     DNAS_BYTES(t, 0x30, 0x4C, 0x31, 0x0B, ...);
 *
 * The bytes are integer constants from 0 to 0xFF: exactly the object stored there, not its
 * padding. Same limits as DNAS_STRING; text is DNAS_STRING's, never DNAS_BYTES's. */
#define DNAS_BYTES(var, ...) \
    __asm__ __volatile__ ( \
        ".set\tpush\n" \
        "\t.set\tnoreorder\n" \
        "\tb\t9f\n" \
        "\tnop\n" \
        "\t.word\t0,0\n" \
        "8:\t.byte\t" #__VA_ARGS__ "\n" \
        "\t.align\t3\n" \
        "9:\tnop\n" \
        "\tla\t%0,8b\n" \
        "\t.set\tpop" : "=r" (var))

#endif
