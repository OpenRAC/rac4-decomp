# Third-party notices

## US clock-conversion compiler reference

The compiler revision used for `src/core/kernel/timer_usec_to_bus_clock.c` was identified with help
from the OpenRAC RAC3 contributors' GPL-3.0 compiler study,
[`docs/us/compiler_matrix_i5bootn.md`](https://github.com/OpenRAC/rac3-decomp/blob/403f30a9561324342c87802960eefbaaae13b372/docs/us/compiler_matrix_i5bootn.md).
The reference identifies the original EE-GCC `2.9-ee-991111-01` family.
The C implementation was reconstructed independently from RAC4 NTSC-U;
the corresponding RAC3 routine remains assembly-backed. No donor C,
generated assembly or proprietary SDK source was imported.

## PAL video-stream control-flow adaptations

The following PAL implementations adapt C control-flow structure from the
OpenRAC RAC3 decompilation contributors' work in the unified
[OpenRAC repository](https://github.com/OpenRAC/OpenRAC), pinned to commit
`73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde`:

| RAC4 source | Donor function | Donor lines |
| --- | --- | --- |
| `src/pal/game/movie/movie_file_read.c` | `func_003ABE98` | 171–210 |
| `src/pal/game/004F2078.c` | `func_003AC3F8` | 371–423 |

Both donors are in
[`games/rac3/ntsc/src/frontbin/3ABA48.c`](https://github.com/OpenRAC/OpenRAC/blob/73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde/games/rac3/ntsc/src/frontbin/3ABA48.c)
under GNU GPL version 3, as recorded in that tree's
[`games/rac3/ntsc/LICENSE`](https://github.com/OpenRAC/OpenRAC/blob/73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde/games/rac3/ntsc/LICENSE).
See also this repository's `LICENSE`. This notice concerns these pinned unified
repository sources, separately from the other RAC3 source scope described below.

The adaptations retain the polling/submission and ring-refill control flow.
RAC4 PAL addresses, physical argument contracts, data layouts, MMIO accesses
and defined wrapping arithmetic were checked against RAC4 retail separately.
Donor assembly, compiler workarounds and proprietary SDK implementation sources
were not copied.

## GCC runtime library (`src/libgcc/`)

`libgcc2.c`, `gbl-ctors.h`, `longlong.h` (GCC trunk, 1999-09-09) and
`fp-bit.c` (GCC 2.95.3): Copyright Free Software Foundation, Inc. Licensed
under the GNU General Public License version 2 or later with the libgcc
linking exception, as stated in each file's header. They are built unchanged
(except two edits marked in place in `fp-bit.c`) to reproduce the library
that Sony's toolchain linked into the game.

The selection and build recipe come from
[rac1-decomp](https://github.com/OpenRAC/rac1-decomp) (GPL-3.0).

## Math library (`src/libm/`)

Sources from newlib (snapshot 2000-02-17), derived from Sun Microsystems' fdlibm:
"Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved. Developed at
SunSoft, a Sun Microsystems, Inc. business. Permission to use, copy, modify, and
distribute this software is freely granted, provided that this notice is
preserved." Other files carry the notices of their respective authors in their
headers. They are built unchanged to reproduce the library that Sony's
toolchain linked into the game.

## MD5 (`src/net/web/md5_process.c`, `src/net/web/md5_update.c`, `src/net/web/md5_finish.c`)

The network code links Christophe Devine's `md5.c` (RFC 1321 MD5, "Copyright (C) 2001-2003
Christophe Devine", GNU General Public License version 2 or, at your option, any later version).
Its `md5_process`, `md5_update` and `md5_finish` are written here in that file's form (its
`GET_UINT32`/`PUT_UINT32` and `P` macros, with `uint32` as `unsigned long`, 64 bits on the EE) and
checked against this game's code; each file says so in its comment. Code under GPL-2.0-or-later is
used here under this repository's GPL-3.0.

## Other public decompilations (`src/core/`, `src/net/`, `src/game/`)

The C of 183 functions started from the matching C of the equivalent functions in
[rac3-decomp](https://github.com/OpenRAC/rac3-decomp) (*Ratchet & Clank: Up Your Arsenal*, commit
`403f30a9561324342c87802960eefbaaae13b372`), found by comparing the opcode sequences of the two games'
retail code: Sony's library code and the engine's own helpers are the same in both games. That project's
`LEGAL.md` keeps its decompiled `src/` outside its GPL-3.0 licence (its contributors claim no copyright
over it and grant no licence); it is credited here as the "other public decompilations" that
`LEGAL.md` and `CONTRIBUTING.md` allow, not taken under a licence. Its own `CREDITS.md` traces that C to
rac3-uya-decomp (vetusmagnus and contributors) and to its maintainers and contributors.

Each such file says so in a comment on its first lines (`C adapted from rac3-decomp func_XXXXXXXX`); the
exact donor file, function and commit of every one are recorded in the maintainers' review notes. The text
was then given this game's names and checked against this game's code.

The PAL bit writer `src/pal/overlays/shared/bits_write.c` also used matching
C from rac3-decomp as a reference. Its counterpart is
[`func_L39_0066EC58`](https://github.com/OpenRAC/rac3-decomp/blob/d66fd79203489f73636921ae12aec3fbad935f1d/src/levels/shared/L39_0066EC58.c#L3-L48).
The RAC4 implementation was checked against all 47 PAL level program images.

The C of 3 functions started from the matching C of equivalent functions in
[rac2-decomp](https://github.com/OpenRAC/rac2-decomp) (*Ratchet & Clank: Going Commando*, GPL-3.0, commit
`1243c8ea`): `src/core/kernel/dma_wait_channel.c`, `src/core/kernel/dma_memclr.c`, `src/core/kernel/sce_dma_reset.c`. They were found the same way (opcode sequences), renamed and checked against this game's code;
each file says so in its first-line comment (`C adapted from rac2-decomp func_XXXXXXXX`).

The C of 5 functions (`src/core/system/scf_sub_day.c`, `src/game/ui/hud/hud_moby_set_window.c`, `src/game/ui/hud/ui_rect_anim_get_rect.c`, `src/game/weapons/recent_weapons_clear.c`,
`src/game/ui/menus/pause_menu_add_item.c`) started from the SCES_532.85 reconstruction of the same routines in OpenRAC/rac4-decomp pull
request #43 (Shaar-games), and was then checked against this game's SCUS_974.65 bytes. Each file says so in its first-line
comment.

Additional NTSC-U matches cite their donor function and file in the source.
They use public [rac3-decomp](https://github.com/OpenRAC/rac3-decomp/tree/5ba01ef347dc45bc973e5e06170416cf52729c35)
sources as references. Their compiled instructions and relocation targets were
checked against the RAC4 NTSC-U retail program.

## PAL engine-family reference reconstructions

The PAL functions listed in [`config/pal/crossgame_sources.tsv`](config/pal/crossgame_sources.tsv)
were independently reconstructed against RAC4 retail after comparing public
engine-family function catalogues and C implementations. The table records an
immutable repository commit, file and reference function for each reconstruction;
the C files also carry a reference comment.

References include RAC1 and RAC2 (GPL-3.0 project code), RAC3, and the unified
[OpenRAC repository](https://github.com/OpenRAC/OpenRAC). RAC3's decompiled game
sources have the separate scope described in its `LEGAL.md`, as noted above.
These credits do not apply one blanket licence to all reference material.
The original authors and contributors remain credited by those projects.

Addresses, field layouts, argument types and control flow were checked against
RAC4 PAL rather than inferred from a fingerprint alone. No proprietary SDK source,
samples or headers were used.

The C of the 110 rows at rac3-decomp commit `bda452666ccf4dfe21b3a75c4ca2966a9e67129a` was not reconstructed
independently: it started from the matching C of those functions in
[rac3-decomp](https://github.com/OpenRAC/rac3-decomp/tree/bda452666ccf4dfe21b3a75c4ca2966a9e67129a), most of them
in its level 39 (the multiplayer menu), which links the same network, SSL and DNAS libraries. It was then given
this game's names and checked against SCES_532.85; each file says so in its first-line comment.

Part of those libraries derives from SSLeay and OpenSSL 0.9.x (for example the DES key schedule and block function
in `src/pal/game/crypto/des_set_key_schedule.c` and `src/pal/game/crypto/des_crypt_block.c`). This product includes software developed by the
OpenSSL Project for use in the OpenSSL Toolkit (https://www.openssl.org/). This product includes cryptographic
software written by Eric Young (eay@cryptsoft.com). See
[the OpenSSL and original SSLeay licenses](docs/licenses/openssl-0.9.6.txt).

## Standard C library algorithm references (`src/core/`)

The matching reconstructions in this contribution were written against the retail
code, with public newlib algorithms as references. They are not unchanged vendor
files. The following original notices are preserved for the relevant mprec,
Berkeley stdio/stdlib, malloc and fdlibm algorithm families. The reference snapshot
is newlib commit `8a0efa53e44919bcf5ccb1d3353618a82afdf8bc` (2000-02-17).
These notices do not license all decompiled game/SDK code as newlib or GPL.

### David M. Gay / AT&T `mprec.c`

```
The author of this software is David M. Gay.

Copyright (c) 1991 by AT&T.

Permission to use, copy, modify, and distribute this software for any
purpose without fee is hereby granted, provided that this entire notice
is included in all copies of any software which is or includes a copy
or modification of this software and in all copies of the supporting
documentation for such software.

THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
```

### Berkeley stdio sources (`fgets`, `fread`, `fwrite`, `fseek`, `puts`, `vsprintf`)

```
Copyright (c) 1990 The Regents of the University of California.
All rights reserved.

Redistribution and use in source and binary forms are permitted
provided that the above copyright notice and this paragraph are
duplicated in all such forms and that any documentation,
advertising materials, and other materials related to such
distribution and use acknowledge that the software was developed
by the University of California, Berkeley.  The name of the
University may not be used to endorse or promote products derived
from this software without specific prior written permission.
THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
```

### Berkeley `getenv_r.c` (1987 notice)

```
Copyright (c) 1987 Regents of the University of California.
All rights reserved.

Redistribution and use in source and binary forms are permitted
provided that: (1) source distributions retain this entire copyright
notice and comment, and (2) distributions including binaries display
the following acknowledgement:  ``This product includes software
developed by the University of California, Berkeley and its contributors''
in the documentation or other materials provided with the distribution
and in all advertising materials mentioning features or use of this
software. Neither the name of the University nor the names of its
contributors may be used to endorse or promote products derived
from this software without specific prior written permission.
THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
```

### Berkeley `strtol.c` / `strtoul.c` (1990 four-clause notice)

Both files carry this four-clause form; the exact copyright line varies (`1990 The Regents...` in `strtol.c`; `1990 Regents...` in `strtoul.c`). Preserve the applicable exact copyright line when source mapping is confirmed:

```
Copyright (c) 1990 The Regents of the University of California.
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. All advertising materials mentioning features or use of this software
   must display the following acknowledgement:
   This product includes software developed by the University of
   California, Berkeley and its contributors.
4. Neither the name of the University nor the names of its contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.
```

### Berkeley `qsort.c` (1992-1993 four-clause notice)

```
Copyright (c) 1992, 1993
The Regents of the University of California. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. All advertising materials mentioning features or use of this software
   must display the following acknowledgement:
   This product includes software developed by the University of
   California, Berkeley and its contributors.
4. Neither the name of the University nor the names of its contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.
```

### Doug Lea malloc 2.6.4 public-domain statement

From `newlib/libc/stdlib/mallocr.c`:

```
A version of malloc/free/realloc written by Doug Lea and released to the
public domain.
VERSION 2.6.4  Thu Nov 28 07:54:55 1996  Doug Lea  (dl at gee)
```

This is the source's attribution/public-domain statement; it is not a BSD or GPL notice.

### Sun fdlibm (`s_floor.c`, `e_fmod.c`, `e_sqrt.c`, `ef_log.c`)

The PAL square root and logarithm reconstructions in `src/pal/core/math/math_sqrt_double.c`
and `src/pal/core/math/ieee754_logf.c` use the word-access patterns from `fdlibm.h`.
The PAL sources `00132EB0.c`, `00133960.c` and `001341F0.c` adapt newlib's
`ef_asin.c`, `ef_pow.c` and `ef_rem_pio2.c` respectively. Ian Lance Taylor
(Cygnus Support) converted these routines to single precision. Their shared
word accessors in `include/pal/fdlibm_word.h` come from `src/libm/fdlibm.h`.
The original notices are preserved in the files.

```
Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.

Developed at SunPro, a Sun Microsystems, Inc. business.
Permission to use, copy, modify, and distribute this
software is freely granted, provided that this notice
is preserved.
```

### Public-decompilation source references

All entries below refer to OpenRAC/rac3-decomp commit `403f30a9561324342c87802960eefbaaae13b372`. PAL and US symbols identify the same donor C; target names and layouts are independently checked against RAC4.

| RAC4 source | Donor source | PAL / US donor |
| --- | --- | --- |
| `src/core/kernel/top_thread.c` | `src/boot_elf/core/11FA10.c` | `func_0011FA10` / `func_0011FA10` |
| `src/core/kernel/top_thread_init.c` | `src/boot_elf/core/11FA10.c` | `func_0011FAE8` / `func_0011FAE8` |
| `src/core/kernel/sce_tty_read.c` | `src/boot_elf/core/1200E0.c` | `func_001203F0` / `func_001203F0` |
| `src/core/kernel/deci2_putchar.c` | `src/boot_elf/core/1205B8.c` | `func_001205B8` / `func_001205B8` |
| `src/core/kernel/serial_putchar.c` | `src/boot_elf/core/120668.c` | `func_00120668` / `func_00120668` |
| `src/core/libc/kprintf_string_putc.c` | `src/boot_elf/core/121620.c` | `func_00121620` / `func_00121620` |
| `src/core/libc/ksnprintf.c` | `src/boot_elf/core/121718.c` | `func_00121718` / `func_00121718` |
| `src/core/libc/kprintf.c` | `src/boot_elf/core/121718.c` | `func_00121760` / `func_00121760` |
| `src/core/libc/boot_serial_printf.c` | `src/boot_elf/core/121718.c` | `func_00121760` / `func_00121760` |
| `src/core/sif/sif_cmd_init.c` | `src/boot_elf/core/1218B8.c` | `func_001218B8` / `func_001218B8` |
| `src/core/sif/sif_send_cmd_common.c` | `src/boot_elf/core/121C38.c` | `func_00121C38` / `func_00121C38` |
| `src/core/sif/sif_rpc_request_call.c` | `src/boot_elf/core/122780.c` | `func_00122780` / `func_00122780` |
| `src/core/sif/sce_sif_check_stat_rpc.c` | `src/boot_elf/core/122A10.c` | `func_00122A10` / `func_00122A10` |
| `src/core/sif/fs_init_semaphores.c` | `src/boot_elf/core/122A68.c` | `func_00122A68` / `func_00122A68` |
| `src/core/sif/fs_new_iob.c` | `src/boot_elf/core/122AE0.c` | `func_00122AE0` / `func_00122AE0` |
| `src/core/sif/fs_call_sema_init.c` | `src/boot_elf/core/123080.c` | `func_00123080` / `func_00123080` |
| `src/core/sif/fs_version_mismatch.c` | `src/boot_elf/core/123368.c` | `func_00123368` / `func_00123368` |
| `src/core/sif/sce_sif_alloc_sys_memory.c` | `src/boot_elf/core/123B98.c` | `func_00123B98` / `func_00123B98` |
| `src/core/sif/sif_query_total_free_memory_size.c` | `src/boot_elf/core/123B98.c` | `func_00123C90` / `func_00123C90` |
| `src/core/sif/lf_bind.c` | `src/boot_elf/core/123B98.c` | `func_00123D10` / `func_00123D10` |
| `src/core/sif/lf_version_mismatch.c` | `src/boot_elf/core/123368.c` | `func_00123368` / `func_00123368` |
| `src/core/sif/sif_request_iop_reset.c` | `src/boot_elf/core/124138.c` | `func_00124138` / `func_00124138` |
| `src/core/kernel/tlb_kcopy_words.c` | `src/boot_elf/core/124430.c` | `func_00124430` / `func_00124430` |
| `src/core/kernel/init_tlbfunctions.c` | `src/boot_elf/core/124488.c` | `func_00124488` / `func_00124488` |
| `src/core/kernel/create_system_semaphores.c` | `src/boot_elf/core/124988.c` | `func_00124988` / `func_00124988` |
| `src/core/kernel/k_find_address.c` | `src/boot_elf/core/124988.c` | `func_00124A28` / `func_00124A28` |
| `src/core/kernel/init_system_call_table_address.c` | `src/boot_elf/core/124A80.c` | `func_00124A80` / `func_00124A80` |
| `src/core/kernel/exec_ps2_kcopy_words.c` | `src/boot_elf/core/124430.c` | `func_00124430` / `func_00124430` |
| `src/core/kernel/patch_is_needed.c` | `src/boot_elf/core/124C50.c` | `func_00124C50` / `func_00124C50` |
| `src/core/kernel/init_exec_ps2.c` | `src/boot_elf/core/124CB8.c` | `func_00124CB8` / `func_00124CB8` |
| `src/core/kernel/exit_k_copy.c` | `src/boot_elf/core/124D78.c` | `func_00124D78` / `func_00124D78` |
| `src/core/kernel/copy_exec_args_to_kernel.c` | `src/boot_elf/core/124DB8.c` | `func_00124DB8` / `func_00124DB8` |
| `src/core/kernel/load_exec_ps2.c` | `src/boot_elf/core/124ED8.c` | `func_00124ED8` / `func_00124ED8` |
| `src/core/kernel/alarm_kcopy_words.c` | `src/boot_elf/core/124430.c` | `func_00124430` / `func_00124430` |
| `src/core/kernel/init_alarm.c` | `src/boot_elf/core/124FB8.c` | `func_00124FB8` / `func_00124FB8` |
| `src/core/kernel/init_timer_system.c` | `src/boot_elf/core/125130.c` | `func_00125130` / `func_00125130` |
| `src/core/kernel/start_timer_system.c` | `src/boot_elf/core/125290.c` | `func_00125290` / `func_00125290` |
| `src/core/kernel/insert_timer_alarm.c` | `src/boot_elf/core/1254B8.c` | `func_001254B8` / `func_001254B8` |
| `src/core/kernel/remove_timer_alarm.c` | `src/boot_elf/core/125540.c` | `func_00125540` / `func_00125540` |
| `src/core/kernel/alloc_counter.c` | `src/boot_elf/core/1258E8.c` | `func_001258E8` / `func_001258E8` |
| `src/core/kernel/timer_release.c` | `src/boot_elf/core/1258E8.c` | `func_001259F0` / `func_001259F0` |
| `src/core/kernel/start_counter.c` | `src/boot_elf/core/1258E8.c` | `func_001259F0` / `func_001259F0` |
| `src/core/kernel/set_counter_handler.c` | `src/boot_elf/core/125B68.c` | `func_00125B68` / `func_00125B68` |
| `src/core/kernel/set_alarm.c` | `src/boot_elf/core/125D18.c` | `func_00125D18` / `func_00125D18` |
| `src/core/kernel/i_set_alarm.c` | `src/boot_elf/core/125D18.c` | `func_00125E48` / `func_00125E48` |
| `src/core/cdvd/cd_ncmd_callback.c` | `src/boot_elf/core/12AA78.c` | `func_0012AAE0` / `func_0012AAE0` |
| `src/core/cdvd/cd_create_semaphores.c` | `src/boot_elf/core/12AC40.c` | `func_0012AC40` / `func_0012AC40` |
| `src/core/cdvd/cd_install_poweroff_handler.c` | `src/boot_elf/core/12AE20.c` | `func_0012AE20` / `func_0012AE20` |
| `src/core/cdvd/cd_ncmd_precheck.c` | `src/boot_elf/core/12AE20.c` | `func_0012AEA8` / `func_0012AEA8` |
| `src/core/cdvd/sce_cd_sync_s.c` | `src/boot_elf/core/12B098.c` | `func_0012B098` / `func_0012B098` |
| `src/core/cdvd/cd_scmd_sync.c` | `src/boot_elf/core/12B138.c` | `func_0012B138` / `func_0012B138` |
| `src/core/cdvd/sce_cd_disk_ready.c` | `src/boot_elf/core/12B5E8.c` | `func_0012B5E8` / `func_0012B5E8` |
| `src/core/cdvd/cd_disk_ready_with_fallback.c` | `src/boot_elf/core/12B5E8.c` | `func_0012B800` / `func_0012B800` |
| `src/core/gs/check_model_version.c` | `src/boot_elf/core/12C088.c` | `func_0012C088` / `func_0012C088` |
| `src/core/gs/sce_gszbufaddr.c` | `src/boot_elf/core/12C4B0.c` | `func_0012C570` / `func_0012C570` |
| `src/core/gs/sce_gs_sync_v.c` | `src/boot_elf/core/12C4B0.c` | `func_0012C908` / `func_0012C908` |
| `src/core/gs/sce_gs_exec_load_image.c` | `src/boot_elf/core/12CCC8.c` | `func_0012CCC8` / `func_0012CCC8` |
| `src/core/gs/sce_gs_sync_vcallback.c` | `src/boot_elf/core/12CCC8.c` | `func_0012D4D8` / `func_0012D4D8` |
| `src/core/save/mc_open.c` | `src/boot_elf/core/12DCA0.c` | `func_0012DCA0` / `func_0012DCA0` |
| `src/core/save/mc_mkdir.c` | `src/boot_elf/core/12DDC8.c` | `func_0012DDC8` / `func_0012DDC8` |
| `src/core/save/mc_get_info_complete.c` | `src/boot_elf/core/12E3A8.c` | `func_0012E3A8` / `func_0012E3A8` |
| `src/core/save/mc_get_info.c` | `src/boot_elf/core/12E400.c` | `func_0012E400` / `func_0012E400` |
| `src/core/save/mc_delete.c` | `src/boot_elf/core/12E6D8.c` | `func_0012E7A8` / `func_0012E7A8` |
| `src/core/pad/mtap_set_buffer.c` | `src/boot_elf/core/12E9B0.c` | `func_0012E9D8` / `func_0012E9D8` |
| `src/core/pad/mtap_port_open.c` | `src/boot_elf/core/12EB40.c` | `func_0012EB40` / `func_0012EB40` |
| `src/core/pad/mtap_get_module_version.c` | `src/boot_elf/core/12EB40.c` | `func_0012EC28` / `func_0012EC28` |
| `src/core/pad/pad_get_dma_data.c` | `src/boot_elf/core/12F2A0.c` | `func_0012F2A0` / `func_0012F2A0` |
| `src/core/pad/pad_set_main_mode.c` | `src/boot_elf/core/12F728.c` | `func_0012F860` / `func_0012F860` |
| `src/core/pad/pad_set_actuators.c` | `src/boot_elf/core/12F728.c` | `func_0012F918` / `func_0012F918` |
| `src/core/pad/pad_set_actuator_align.c` | `src/boot_elf/core/12F728.c` | `func_0012F9E0` / `func_0012F9E0` |
| `src/core/pad/pad_set_button_mask.c` | `src/boot_elf/core/12F728.c` | `func_0012FB68` / `func_0012FB68` |
| `src/core/pad/pad_get_module_version.c` | `src/boot_elf/core/12FCE8.c` | `func_0012FCE8` / `func_0012FCE8` |
| `src/core/mpeg/mpeg_dual_prime_vector.c` | `src/boot_elf/core/130210.c` | `func_00130210` / `func_00130210` |
| `src/core/mpeg/mpeg_motion_comp_start.c` | `src/boot_elf/core/130AA0.c` | `func_00130AA0` / `func_00130AA0` |
| `src/core/mpeg/mpeg_decode_picture_slices.c` | `src/boot_elf/core/131178.c` | `func_00131398` / `func_00131398` |
| `src/core/mpeg/mpeg_decode_motion_vector.c` | `src/boot_elf/core/131178.c` | `func_00131908` / `func_00131908` |
| `src/core/mpeg/mpeg_read_motion_vectors.c` | `src/boot_elf/core/131178.c` | `func_00131D30` / `func_00131D30` |
| `src/core/mpeg/mpeg_decode_macroblock.c` | `src/boot_elf/core/131178.c` | `func_00131ED0` / `func_00131ED0` |
| `src/core/mpeg/mpeg_read_mb_address_increment.c` | `src/boot_elf/core/131178.c` | `func_00132428` / `func_00132428` |
| `src/core/mpeg/mpeg_ipu_wait_idle.c` | `src/boot_elf/core/131178.c` | `func_001325A0` / `func_001325A0` |
| `src/core/mpeg/mpeg_ipu_wait_result.c` | `src/boot_elf/core/131178.c` | `func_00132708` / `func_00132708` |
| `src/core/mpeg/mpeg_skip_macroblock.c` | `src/boot_elf/core/132AD8.c` | `func_00132AD8` / `func_00132AD8` |
| `src/core/mpeg/mpeg_start_ipu_output_dma.c` | `src/boot_elf/core/133BB8.c` | `func_00133BB8` / `func_00133BB8` |
| `src/core/mpeg/mpeg_read_slice_header.c` | `src/boot_elf/core/133BB8.c` | `func_00133C58` / `func_00133C58` |
| `src/core/mpeg/mpeg_init_frame_buffers.c` | `src/boot_elf/core/133BB8.c` | `func_00133DF8` / `func_00133DF8` |
| `src/core/mpeg/mpeg_group_of_pictures_header.c` | `src/boot_elf/core/1343C0.c` | `func_001343C0` / `func_001343C0` |
| `src/core/mpeg/mpeg_picture_header.c` | `src/boot_elf/core/1343C0.c` | `func_00134460` / `func_00134460` |
| `src/core/mpeg/mpeg_sequence_extension.c` | `src/boot_elf/core/1343C0.c` | `func_001345A8` / `func_001345A8` |
| `src/core/mpeg/mpeg_quant_matrix_extension.c` | `src/boot_elf/core/1343C0.c` | `func_001346E8` / `func_001346E8` |
| `src/core/mpeg/mpeg_extension_and_user_data.c` | `src/boot_elf/core/1349F8.c` | `func_001349F8` / `func_001349F8` |
| `src/core/mpeg/mpeg_read_headers_until_picture.c` | `src/boot_elf/core/134C08.c` | `func_00134C08` / `func_00134C08` |
| `src/core/mpeg/mpeg_sequence_display_extension.c` | `src/boot_elf/core/134D68.c` | `func_00134DB8` / `func_00134DB8` |
| `src/core/mpeg/mpeg_copyright_extension.c` | `src/boot_elf/core/134D68.c` | `func_00134E48` / `func_00134E48` |
| `src/core/mpeg/mpeg_picture_display_extension.c` | `src/boot_elf/core/134D68.c` | `func_00134EE0` / `func_00134EE0` |
| `src/core/mpeg/mpeg_reset.c` | `src/boot_elf/core/135C60.c` | `func_00135C60` / `func_00135C60` |
| `src/core/mpeg/mpeg_decode_or_skip.c` | `src/boot_elf/core/135CE0.c` | `func_00135E40` / `func_00135E40` |
| `src/core/mpeg/mpeg_dec_picture.c` | `src/boot_elf/core/135F08.c` | `func_00135F08` / `func_00135F08` |
| `src/core/mpeg/mpeg_copy_picture.c` | `src/boot_elf/core/1360D0.c` | `func_001360D0` / `func_001360D0` |
| `src/core/mpeg/mpeg_output_field_pair.c` | `src/boot_elf/core/136620.c` | `func_00136620` / `func_00136620` |
| `src/core/mpeg/mpeg_skip_system_header.c` | `src/boot_elf/core/137450.c` | `func_00137450` / `func_00137450` |
| `src/core/mpeg/mpeg_parse_pack_header.c` | `src/boot_elf/core/137450.c` | `func_00137620` / `func_00137620` |
| `src/core/mpeg/mpeg_abort_ipu_dma.c` | `src/boot_elf/core/139F90.c` | `func_00139F90` / `func_00139F90` |
| `src/core/mpeg/mpeg_error.c` | `src/boot_elf/core/13A030.c` | `func_0013A0F8` / `func_0013A0F8` |
| `src/core/mpeg/mpeg_error_format.c` | `src/boot_elf/core/13A150.c` | `func_0013A150` / `func_0013A150` |
| `src/core/mpeg/set_ipu_from_dma_chcr.c` | `src/boot_elf/core/13A150.c` | `func_0013A190` / `func_0013A190` |
| `src/core/mpeg/sce_ipu_stop_dma.c` | `src/boot_elf/core/13A150.c` | `func_0013A280` / `func_0013A280` |
| `src/core/mpeg/sce_ipu_restart_dma.c` | `src/boot_elf/core/13A150.c` | `func_0013A368` / `func_0013A368` |
| `src/core/mpeg/sce_ipu_init.c` | `src/boot_elf/core/13A520.c` | `func_0013A598` / `func_0013A598` |
| `src/core/system/get_rom_version.c` | `src/boot_elf/core/13A520.c` | `func_0013A7D0` / `func_0013A7D0` |
| `src/core/system/scf_is_t10k.c` | `src/boot_elf/core/13A520.c` | `func_0013A840` / `func_0013A840` |
| `src/core/system/scf_get_language.c` | `src/boot_elf/core/13A880.c` | `func_0013A880` / `func_0013A880` |
| `src/core/system/scf_get_time_zone.c` | `src/boot_elf/core/13A880.c` | `func_0013A930` / `func_0013A930` |
| `src/core/system/scf_get_summer_time.c` | `src/boot_elf/core/13A880.c` | `func_0013A988` / `func_0013A988` |
| `src/core/system/scf_bcd_to_bin.c` | `src/boot_elf/core/13A880.c` | `func_0013AA20` / `func_0013AA20` |
| `src/core/system/decode_bcd_time_fields.c` | `src/boot_elf/core/13AA40.c` | `func_0013AA40` / `func_0013AA40` |
| `src/core/system/encode_bcd_time_fields.c` | `src/boot_elf/core/13AA40.c` | `func_0013AA40` / `func_0013AA40` |
| `src/core/system/scf_add_day.c` | `src/boot_elf/core/13AA40.c` | `func_0013AB10` / `func_0013AB10` |
| `src/core/audio/snd_queue_command_10.c` | `src/boot_elf/core/13C8D0.c` | `func_0013CFF8` / `func_0013CFF8` |
| `src/core/audio/snd_send_sync_command_3e.c` | `src/boot_elf/core/13C8D0.c` | `func_0013D120` / `func_0013D120` |
| `src/core/cdvd/disc_read_callback_install.c` | `src/boot_elf/text/3A1558.c` | `func_003A1730` / `func_003A15F0` |
| `src/game/render/moby_patch_gifs.c` | `src/boot_elf/text/3C3398.c` | `func_003C3568` / `func_003C3450` |
| `src/game/moby/0046D5C0.c` | `src/boot_elf/text/3C3B38.c` | `func_003C3C98` / `func_003C3B80` |
| `src/game/audio/stream_poll_callback.c` | `src/boot_elf/text/3A1558.c` | `func_003A2E90` / `func_003A2D50` |
| `src/game/audio/music_remaining_time_callback.c` | `src/boot_elf/text/3A1558.c` | `func_003A2EE8` / `func_003A2DA8` |
| `src/game/system/pad_reset_input.c` | `src/boot_elf/text/3A2FC0.c` | `func_003A30D8` / `func_003A2F98` |
| `src/game/ui/hud/gui_sources_update.c` | `src/boot_elf/text/3B3408.c` | `func_003B3408` / `func_003B3268` |
| `src/game/ui/hud/gui_run_deferred_calls.c` | `src/boot_elf/text/3B3408.c` | `func_003B3408` / `func_003B3268` |
| `src/game/ui/hud/gui_run_deferred_calls_after_draw.c` | `src/boot_elf/text/3B3408.c` | `func_003B3408` / `func_003B3268` |
| `src/game/ui/hud/weapon_menu_slot_get_weapon.c` | `src/boot_elf/core/121860.c` | `func_00121890` / `func_00121890` |
| `src/game/ui/hud/image_unpacker_update.c` | `src/boot_elf/text/3B3B08.c` | `func_003B4A40` / `func_003B4890` |
| `src/game/ui/menus/tip_get_title_text_id.c` | `src/boot_elf/core/121860.c` | `func_00121890` / `func_00121890` |
| `src/game/ui/menus/tip_get_popup_id.c` | `src/boot_elf/core/121860.c` | `func_00121890` / `func_00121890` |
| `src/game/ui/menus/picture_list_get_title_text_id.c` | `src/boot_elf/core/121860.c` | `func_00121890` / `func_00121890` |
| `src/game/ui/menus/picture_list_get_text_id.c` | `src/boot_elf/core/121860.c` | `func_00121890` / `func_00121890` |
| `src/game/ui/menus/picture_list_get_picture_index.c` | `src/boot_elf/core/121860.c` | `func_00121890` / `func_00121890` |
| `src/game/render/gfx_install_dma_handlers.c` | `src/boot_elf/text/3A9408.c` | `func_003A9DF8` / `func_003A9CB0` |
| `src/game/render/dma_add_irq_tag.c` | `src/boot_elf/text/3AA028.c` | `func_003AA028` / `func_003A9EE0` |
| `src/game/animation/004EE6E8.c` | `src/boot_elf/text/3AACC8.c` | `func_003AACC8` / `func_003AAB70` |
| `src/game/math/hermite_interpolate.c` | `src/boot_elf/text/3AF658.c` | `func_003AF658` / `func_003AF4B8` |
| `src/game/movie/audio_decoder_start.c` | `src/boot_elf/text/3B0400.c` | `func_003B04E8` / `func_003B0348` |
| `src/game/movie/audio_decoder_end_put.c` | `src/boot_elf/text/3B0400.c` | `func_003B06A0` / `func_003B0500` |
| `src/game/movie/audio_decoder_send.c` | `src/boot_elf/text/3B0400.c` | `func_003B07C0` / `func_003B0620` |
| `src/game/movie/audio_decoder_send_block.c` | `src/boot_elf/text/3B0400.c` | `func_003B0AE0` / `func_003B0940` |
| `src/game/movie/audio_decoder_send_pcm.c` | `src/boot_elf/text/3B0400.c` | `func_003B0B80` / `func_003B09E0` |
| `src/game/movie/movie_audio_callback.c` | `src/boot_elf/text/3B13A8.c` | `func_003B14C0` / `func_003B1320` |
| `src/game/movie/copy_two_spans.c` | `src/boot_elf/text/3B1590.c` | `func_003B1590` / `func_003B13F0` |
| `src/game/movie/read_buffer_init.c` | `src/boot_elf/text/3B1590.c` | `func_003B16C0` / `func_003B1520` |
| `src/game/movie/read_buffer_begin_put.c` | `src/boot_elf/text/3B1590.c` | `func_003B16E0` / `func_003B1540` |
| `src/game/movie/read_buf_begin_get.c` | `src/boot_elf/text/3B1590.c` | `func_003B1750` / `func_003B15B0` |
| `src/game/movie/read_buf_end_get.c` | `src/boot_elf/text/3B1590.c` | `func_003B1790` / `func_003B15F0` |
| `src/game/movie/dma_ipu_from_set_chcr.c` | `src/boot_elf/text/3B1590.c` | `func_003B1930` / `func_003B1790` |
| `src/game/movie/vi_buf_create.c` | `src/boot_elf/text/3B1590.c` | `func_003B1A38` / `func_003B1898` |
| `src/game/movie/vi_buf_reset.c` | `src/boot_elf/text/3B1590.c` | `func_003B1AB0` / `func_003B1910` |
| `src/game/movie/vi_buf_begin_put.c` | `src/boot_elf/text/3B1590.c` | `func_003B1C10` / `func_003B1A70` |
| `src/game/movie/vi_buf_end_put.c` | `src/boot_elf/text/3B1590.c` | `func_003B1D00` / `func_003B1B60` |
| `src/game/movie/vi_buf_delete.c` | `src/boot_elf/text/3B1590.c` | `func_003B2360` / `func_003B21C0` |
| `src/game/movie/vi_buf_count.c` | `src/boot_elf/text/3B1590.c` | `func_003B23B8` / `func_003B2218` |
| `src/game/movie/vi_buf_flush.c` | `src/boot_elf/text/3B1590.c` | `func_003B2408` / `func_003B2268` |
| `src/game/movie/vi_buf_put_time_stamp.c` | `src/boot_elf/text/3B1590.c` | `func_003B2590` / `func_003B23F0` |
| `src/game/movie/vi_buf_get_time_stamp.c` | `src/boot_elf/text/3B1590.c` | `func_003B2698` / `func_003B24F8` |
| `src/game/movie/copy_two_spans_game.c` | `src/boot_elf/text/3B1590.c` | `func_003B1590` / `func_003B13F0` |
| `src/game/movie/vo_buf_inc_count.c` | `src/boot_elf/text/3B2DB8.c` | `func_003B3038` / `func_003B2E98` |
| `src/game/movie/vo_buf_get_tag.c` | `src/boot_elf/text/3B2DB8.c` | `func_003B30F8` / `func_003B2F58` |
| `src/game/render/vram_reserve.c` | `src/boot_elf/text/3D6DD8.c` | `func_003D6DD8` / `func_003D6C70` |
| `src/game/ui/gui/gui_element_table_clear.c` | `src/boot_elf/text/3E5C60.c` | `func_003E69F0` / `func_003E68A8` |
| `src/game/ui/gui/gui_manager_draw.c` | `src/boot_elf/text/3E6A58.c` | `func_003E6F70` / `func_003E6E28` |
| `src/game/ui/gui/gui_manager_select_page.c` | `src/boot_elf/text/3E6A58.c` | `func_003E71C8` / `func_003E7080` |
| `src/game/ui/gui/gui_sweep_step.c` | `src/boot_elf/text/3E6A58.c` | `func_003E72D0` / `func_003E7188` |
| `src/game/ui/gui/gui_screen_init.c` | `src/boot_elf/text/3E6A58.c` | `func_003E7358` / `func_003E7210` |
| `src/game/ui/gui/gui_context_select.c` | `src/boot_elf/text/3E7758.c` | `func_003E86B0` / `func_003E8550` |
| `src/game/ui/gui/gui_text_create.c` | `src/boot_elf/text/3E7758.c` | `func_003E93A0` / `func_003E9240` |
| `src/game/ui/gui/gui_text_box_create.c` | `src/boot_elf/text/3E7758.c` | `func_003E9710` / `func_003E95B0` |
| `src/game/math/clamp_f32_in_place.c` | `src/boot_elf/text/3E5C60.c` | `func_003E5C78` / `func_003E5B30` |
| `src/game/hero/hero_get_by_index.c` | `src/boot_elf/core/121860.c` | `func_00121890` / `func_00121890` |
| `src/core/sif/sif_query_max_free_memory_size.c` | `src/boot_elf/core/123B98.c` | `func_00123C90` / `func_00123C90` |
| `src/core/sif/lf_stop_module.c` | `src/boot_elf/core/123ED8.c` | `func_00123ED8` / `func_00123ED8` |
| `src/core/cdvd/cd_scmd_precheck.c` | `src/boot_elf/core/12AE20.c` | `func_0012AEA8` / `func_0012AEA8` |
| `src/core/mpeg/set_ipu_to_dma_chcr.c` | `src/boot_elf/core/13A150.c` | `func_0013A190` / `func_0013A190` |
| `src/core/mpeg/ipu_init_set_to_dma_chcr.c` | `src/boot_elf/core/13A150.c` | `func_0013A190` / `func_0013A190` |
| `src/game/movie/video_dec_create.c` | `src/frontbin/3AF2A0.c` | `func_003B2478` / `func_003ACED0` |
| `src/game/ui/gui/gui_manager_run_deferred_calls.c` | `src/boot_elf/text/3B3408.c` | `func_003E6E50` / `func_003E6D08` |
| `src/game/ui/gui/gui_manager_run_deferred_calls_2.c` | `src/boot_elf/text/3B3408.c` | `func_003E6E50` / `func_003E6D08` |

## Lombyte I/O reference

`src/core/kernel/libc_glue_write.c` and `src/core/kernel/libc_glue_read.c` use the public
[Lombyte decompilation](https://github.com/lombyte-project/Lombyte) as a reference:
`src/sdk/library/write.c` and `read.c` at commit
`0cf08ef39c8a2e37f122a5fdf5393856d7aefb09`. Call targets and shared state
were retargeted against Deadlocked's retail program; pointer parameters agree
with the TTY implementation in the public UYA decompilation. The source's
newlib attribution comments are retained.

### Additional PAL public-decompilation references

These PAL reconstructions also use the public RAC3 sources pinned below; each target was independently checked against RAC4.

| RAC4 source | RAC3 source | Donor function | Commit |
| --- | --- | --- | --- |
| `src/pal/overlays/l41_battledome_tower/L41_00449C20.c` | `src/levels/shared/L01_00515DE0.c` | `func_L01_00515DE0` | `cd0e7c20fd8a93116566ba2e024fa2f3536bd30c` |
| `src/pal/core/audio/snd_send_sync_command_3b.c` | `src/boot_elf/core/13C8D0.c` | `func_0013D080` | `cd0e7c20fd8a93116566ba2e024fa2f3536bd30c` |
| `src/pal/overlays/l00_multiplayer_menu/L00_007148A0.c` | `src/levels/39_multiplayer_menu/L39_0067F8A8.c` | `func_L39_0067F8B0` | `cd0e7c20fd8a93116566ba2e024fa2f3536bd30c` |
| `src/pal/overlays/shared/L00_006F2370.c` | `src/levels/shared/L39_00662678.c` | `func_L39_00665CC0` | `cd0e7c20fd8a93116566ba2e024fa2f3536bd30c` |
| `src/pal/overlays/l41_battledome_tower/L41_00411F80.c` | `src/levels/shared/L40_00420998.c` | `func_L40_004224F8` | `cd0e7c20fd8a93116566ba2e024fa2f3536bd30c` |
| `src/pal/overlays/l41_battledome_tower/L41_00621CE8.c` | `src/levels/shared/L40_005416F0.c` | `func_L40_005416F0` | `cd0e7c20fd8a93116566ba2e024fa2f3536bd30c` |
| `src/pal/game/crypto/entry_list_find.c` | `src/levels/39_multiplayer_menu/L39_004F5F38.c` | `func_L39_004F5F38` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/crypto_error_normalise.c` | `src/levels/39_multiplayer_menu/L39_0050C9E8.c` | `func_L39_0050CA80` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/ber_read_header.c` | `src/levels/39_multiplayer_menu/L39_0050FDC8.c` | `func_L39_0050FDC8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/bn_swap_words.c` | `src/levels/39_multiplayer_menu/L39_00510CA0.c` | `func_L39_00510EB0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/bigint_add_word.c` | `src/levels/39_multiplayer_menu/L39_00511188.c` | `func_L39_00511188` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/0040F138.c` | `src/levels/39_multiplayer_menu/L39_005115B8.c` | `func_L39_005115B8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/animation/anim_track_sample_float4.c` | `src/frontbin/3AA9D8.c` | `func_003AAA00` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl2_grow_read_buffer.c` | `src/levels/39_multiplayer_menu/L39_004C1F40.c` | `func_L39_004C2118` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl3_ctrl.c` | `src/levels/39_multiplayer_menu/L39_004C2588.c` | `func_L39_004C27E0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl_set_cert.c` | `src/levels/39_multiplayer_menu/L39_004C4F48.c` | `func_L39_004C50B8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/evp_decode_block.c` | `src/levels/39_multiplayer_menu/L39_005047E8.c` | `func_L39_005047E8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/L00_00544E40.c` | `src/levels/39_multiplayer_menu/L39_00508B30.c` | `func_L39_00508B30` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/alg_vtc_call_checked_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_0050C4B0.c` | `func_L39_0050C6D8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ecb_encrypt_blocks_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004F5880.c` | `func_L39_004F58D0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ecb_decrypt_blocks.c` | `src/levels/39_multiplayer_menu/L39_004F5880.c` | `func_L39_004F5A78` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/cbc_decrypt_blocks.c` | `src/levels/39_multiplayer_menu/L39_004F5100.c` | `func_L39_004F5320` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/name_table_lookup.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7320` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_ssl_read.c` | `src/levels/39_multiplayer_menu/L39_004B9160.c` | `func_L39_004B9160` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/lobby/mp_lobby_relationship.c` | `src/levels/39_multiplayer_menu/L39_006DC228.c` | `func_L39_006DE548` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/math/angle_wrap_pi.c` | `src/levels/shared/L02_0030FA80.c` | `func_L02_0030FB58` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l41_battledome_tower/hero_get_player_slot.c` | `src/levels/shared/L39_0061BED0.c` | `func_L39_0061BF68` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/montgomery_constant.c` | `src/levels/39_multiplayer_menu/L39_00512EC0.c` | `func_L39_00512EC0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/bigint_mod_exp_small.c` | `src/levels/39_multiplayer_menu/L39_00511A50.c` | `func_L39_00512488`, `func_L39_00512510` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/bignum/bn_add_words.c` | `src/levels/39_multiplayer_menu/L39_004FCE30.c` | `func_L39_004FE020` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/bignum/bn_sub_words.c` | `src/levels/39_multiplayer_menu/L39_004FE100.c` | `func_L39_004FE100` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/bignum/bn_div_words.c` | `src/levels/39_multiplayer_menu/L39_004FF440.c` | `func_L39_004FFEE0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/d2i_public_key.c` | `src/levels/39_multiplayer_menu/L39_005013E0.c` | `func_L39_00501658` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/d2i_asn1_type_bytes.c` | `src/levels/39_multiplayer_menu/L39_00509EA0.c` | `func_L39_00509EA0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/d2i_asn1_integer.c` | `src/levels/39_multiplayer_menu/L39_004F8A78.c` | `func_L39_004F94F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/evp_bytes_to_key.c` | `src/levels/39_multiplayer_menu/L39_00504E00.c` | `func_L39_00504E00` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/bignum/bn_to_montgomery.c` | `src/levels/39_multiplayer_menu/L39_0050B2B8.c` | `func_L39_0050B4C0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/L00_004F8B98.c` | `src/levels/39_multiplayer_menu/L39_004BC4B0.c` | `func_L39_004BC898` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl3_get_cipher_by_char.c` | `src/levels/39_multiplayer_menu/L39_004C2588.c` | `func_L39_004C2C10` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_add_lock.c` | `src/levels/39_multiplayer_menu/L39_004BECF0.c` | `func_L39_004BECF0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_set_mem_functions.c` | `src/levels/39_multiplayer_menu/L39_004BEE70.c` | `func_L39_004BEE70` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl3_get_certificate_request.c` | `src/levels/39_multiplayer_menu/L39_004C7CD0.c` | `func_L39_004C7CD0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_reset_after_abort.c` | `src/levels/39_multiplayer_menu/L39_004D4700.c` | `func_L39_004D5420` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_rpc_bind_menu.c` | `src/levels/39_multiplayer_menu/L39_004D4700.c` | `func_L39_004D51F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/dnas/dnas_rpc_bind.c` | `src/levels/39_multiplayer_menu/L39_004D4700.c` | `func_L39_004D51F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_rpc_bind_mp.c` | `src/levels/39_multiplayer_menu/L39_004D4700.c` | `func_L39_004D51F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/add_hash.c` | `src/levels/39_multiplayer_menu/L39_004DF158.c` | `func_L39_004E0748` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/alg_register_params_32.c` | `src/levels/39_multiplayer_menu/L39_004F4C98.c` | `func_L39_004F4D20` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_encrypt_blocks.c` | `src/levels/39_multiplayer_menu/L39_004D0C78.c` | `func_L39_004D13F8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_decrypt_blocks_menu.c` | `src/levels/39_multiplayer_menu/L39_004D1B30.c` | `func_L39_004D1B30` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_decrypt_blocks_mp.c` | `src/levels/39_multiplayer_menu/L39_004D1B30.c` | `func_L39_004D1B30` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_rc6_encrypt_update_mp.c` | `src/levels/39_multiplayer_menu/L39_004D0C78.c` | `func_L39_004D13F8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/L00_0055C7B0.c` | `src/levels/39_multiplayer_menu/L39_004D1B30.c` | `func_L39_004D1B30` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/alg_record_size_and_convert.c` | `src/levels/39_multiplayer_menu/L39_005075D0.c` | `func_L39_005075D0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rsa_public_method_update.c` | `src/levels/39_multiplayer_menu/L39_00507878.c` | `func_L39_005083E0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_receive_reply.c` | `src/levels/39_multiplayer_menu/L39_004D98F8.c` | `func_L39_004D98F8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/bignum/bn_mul.c` | `src/levels/39_multiplayer_menu/L39_004FCE30.c` | `func_L39_004FCFD0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/rsa_unpad_type_two_sslv23.c` | `src/levels/39_multiplayer_menu/L39_005051E0.c` | `func_L39_00505508` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/script/script_vm_load_program.c` | `src/levels/39_multiplayer_menu/L39_00516238.c` | `func_L39_00516238` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas_memcmp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F77B0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/particles/particle_type_64_spawn.c` | `src/levels/shared/L39_005CE670.c` | `func_L39_005CE670` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/typed_entry_list_append.c` | `src/levels/39_multiplayer_menu/L39_0050CC90.c` | `func_L39_0050CC90` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/ber_indefinite_length_scan.c` | `src/levels/39_multiplayer_menu/L39_0050D3D8.c` | `func_L39_0050D4C0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/ber_decode_bit_string.c` | `src/levels/39_multiplayer_menu/L39_0050DBB0.c` | `func_L39_0050DC08` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/asn1_decode_value_simple.c` | `src/levels/39_multiplayer_menu/L39_0050F538.c` | `func_L39_0050F538` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/game/crypto/asn1_encode_ctx_free.c` | `src/levels/39_multiplayer_menu/L39_00510220.c` | `func_L39_005102E8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_finish_decrypt_forward_mp.c` | `src/levels/39_multiplayer_menu/L39_004D1C00.c` | `func_L39_004D1C00` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rsa_public_op_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_005090B8.c` | `func_L39_005093A8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/L00_00545808.c` | `src/levels/39_multiplayer_menu/L39_005090B8.c` | `func_L39_005094F8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/lobby/L00_00781988.c` | `src/levels/39_multiplayer_menu/L39_006DC228.c` | `func_L39_006DE2D0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC2D0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC3F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC510` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC630` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DBF58` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DBE60` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DBF90` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DBFF0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC028` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC030` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC078` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC080` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC0C8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC0D0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/shared/crypto_null_dh_begin.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC118` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt_init.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC1F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt_init.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC310` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt_init.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC430` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_rsa_public_encrypt_init.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC550` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_create_des_ede3.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC670` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_create_des_ede3.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC790` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_create_des_ede3.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC838` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_create_des_ede3.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC8E0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/crypto_create_des_ede3.c` | `src/levels/39_multiplayer_menu/L39_004DB660.c` | `func_L39_004DC938` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_rsa_decrypt_block_mp.c` | `src/levels/39_multiplayer_menu/L39_004F88C8.c` | `func_L39_004F88C8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl_get_not_after.c` | `src/levels/39_multiplayer_menu/L39_004DB168.c` | `func_L39_004DB408` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl_get_not_after.c` | `src/levels/39_multiplayer_menu/L39_004DB168.c` | `func_L39_004DB470` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl_get_not_after.c` | `src/levels/39_multiplayer_menu/L39_004DB168.c` | `func_L39_004DB4D8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/dh_method_generate.c` | `src/levels/39_multiplayer_menu/L39_004E2440.c` | `func_L39_004E27B8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rc4_transform.c` | `src/levels/39_multiplayer_menu/L39_004E9A68.c` | `func_L39_004E9C10` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rc4_transform.c` | `src/levels/39_multiplayer_menu/L39_004E9A68.c` | `func_L39_004E9CD0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rsa_sign.c` | `src/levels/39_multiplayer_menu/L39_004ECE38.c` | `func_L39_004EEBC0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/x509_object_free.c` | `src/levels/39_multiplayer_menu/L39_004F19E8.c` | `func_L39_004F1A90` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/x509_get_version_field.c` | `src/levels/39_multiplayer_menu/L39_004F1BB8.c` | `func_L39_004F2AD0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/x509_get_version_field.c` | `src/levels/39_multiplayer_menu/L39_004F1BB8.c` | `func_L39_004F2AE8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_block_info_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7968` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/crypto_process_buffer_128_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004F88C8.c` | `func_L39_004F88C8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_block_info_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7968` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto_algorithm_set_create_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004F48B8.c` | `func_L39_004F48B8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BDC08` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BD5B8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BD658` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BD6F8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BD7A8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BD858` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BD930` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BD9F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BDAF0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/x509_digest.c` | `src/levels/39_multiplayer_menu/L39_004F1BB8.c` | `func_L39_004F2178` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/x509_digest.c` | `src/levels/39_multiplayer_menu/L39_004F1BB8.c` | `func_L39_004F21B0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/x509_digest.c` | `src/levels/39_multiplayer_menu/L39_004F1BB8.c` | `func_L39_004F2240` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F8148` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F8690` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F87A0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F8220` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F82C0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F8360` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F8420` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_run_word_chain_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F84E0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_apply_exit_operations_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7A20` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_apply_exit_operations_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7E70` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_apply_exit_operations_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7F30` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_apply_exit_operations_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F8030` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_apply_exit_operations_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7AF8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_apply_exit_operations_mp.c` | `src/levels/39_multiplayer_menu/L39_004F62B0.c` | `func_L39_004F7B98` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl_unpack_name_entry.c` | `src/levels/39_multiplayer_menu/L39_004BBF98.c` | `func_L39_004BBF98` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl3_replace_temp_rsa.c` | `src/levels/39_multiplayer_menu/L39_004C2588.c` | `func_L39_004C2978` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl3_replace_temp_rsa.c` | `src/levels/39_multiplayer_menu/L39_004C2588.c` | `func_L39_004C29F0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/ssl/ssl3_replace_temp_rsa.c` | `src/levels/39_multiplayer_menu/L39_004C2588.c` | `func_L39_004C2D60` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_init_des_cbc_encrypt_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004D0C78.c` | `func_L39_004D0FE8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_init_des_cbc_encrypt_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004D0C78.c` | `func_L39_004D10D8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_init_des_cbc_encrypt_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004D14C8.c` | `func_L39_004D1720` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_init_des_cbc_encrypt_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004D14C8.c` | `func_L39_004D1810` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_init_des_cbc_encrypt_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004D14C8.c` | `func_L39_004D1720` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_init_des_cbc_encrypt_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_004D14C8.c` | `func_L39_004D1810` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/script/script_vm_op_navigate.c` | `src/levels/39_multiplayer_menu/L39_00516660.c` | `func_L39_00516660` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/script/script_vm_op_navigate.c` | `src/levels/39_multiplayer_menu/L39_00516838.c` | `func_L39_00516960` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/script/script_vm_op_navigate.c` | `src/levels/39_multiplayer_menu/L39_00516838.c` | `func_L39_00516BB8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/script/script_vm_op_navigate.c` | `src/levels/39_multiplayer_menu/L39_00516838.c` | `func_L39_00516DC8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_word_xor_rotr13_mp.c` | `src/levels/39_multiplayer_menu/L39_004BD5B8.c` | `func_L39_004BE078` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/ber_write_header.c` | `src/levels/39_multiplayer_menu/L39_00518020.c` | `func_L39_00518020` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/ber_read_header_menu.c` | `src/levels/39_multiplayer_menu/L39_00518468.c` | `func_L39_00518468` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rsa_public_decrypt_by_mode.c` | `src/levels/39_multiplayer_menu/L39_004E3B68.c` | `func_L39_004E3FC0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rsa_public_decrypt_by_mode.c` | `src/levels/39_multiplayer_menu/L39_004E3B68.c` | `func_L39_004E4160` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/rsa_public_decrypt_by_mode.c` | `src/levels/39_multiplayer_menu/L39_004E3B68.c` | `func_L39_004E4218` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/x509_algor_free.c` | `src/levels/39_multiplayer_menu/L39_004F3390.c` | `func_L39_004F40C8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/x509/d2i_x509_name_entry.c` | `src/levels/39_multiplayer_menu/L39_0050A5E8.c` | `func_L39_0050A710` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_login_cancel_requested.c` | `src/levels/39_multiplayer_menu/L39_004D4700.c` | `func_L39_004D5B40` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/alg_vtc_call_checked_b_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_0050C4B0.c` | `func_L39_0050C6D8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/alg_vtc_call_checked_b_mp_menu.c` | `src/levels/39_multiplayer_menu/L39_005075D0.c` | `func_L39_005075D0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/crypto/compare_ptrptr_by_first_string.c` | `src/levels/39_multiplayer_menu/L39_005066C0.c` | `func_L39_005066C0` | `d66fd79203489f73636921ae12aec3fbad935f1d` |
| `src/pal/overlays/l00_multiplayer_menu/dnas/dnas_trace_io_data.c` | `src/levels/39_multiplayer_menu/L39_004B9C88.c` | `func_L39_004BB1E8` | `d66fd79203489f73636921ae12aec3fbad935f1d` |

## Further PAL engine-family references

The additional PAL reconstructions listed in
[`config/pal/crossgame_parallel01.tsv`](config/pal/crossgame_parallel01.tsv)
use public RAC3 decompilations as algorithm and interface references, including
the unified OpenRAC checkout. Each row records the repository, immutable commit,
file and reference function; the C sources also carry their credits.

The RAC3 game-source scope is described in the earlier public-decompilations
notice and the reference project's `LEGAL.md`. Fingerprints identify candidates;
these reconstructions were checked independently against RAC4 PAL instructions,
actual address targets and caller/callee interfaces. No proprietary SDK source,
samples or headers were used.

### PAL video acquisition and tile loop

`src/pal/game/movie/video_dec_decode_stream.c` adapts the acquisition and tile-loop C structure
from the OpenRAC RAC3 decompilation contributors' [`func_003AD288`](https://github.com/OpenRAC/OpenRAC/blob/73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde/games/rac3/ntsc/src/frontbin/3ABA48.c#L697-L732),
in `games/rac3/ntsc/src/frontbin/3ABA48.c` at commit
`73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde`. The donor project uses
[GNU GPL version 3](https://github.com/OpenRAC/OpenRAC/blob/73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde/games/rac3/ntsc/LICENSE),
also included in this repository's `LICENSE`.

The adapted parts include the acquisition-loop assignment test, reuse and
reload of the current video pointer, and direct tile-index products in the
guarded tile loop. RAC4 PAL addresses, call interfaces and data layout were
checked against its retail executable. This attribution is to the project
contributors; no individual authorship of the donor function is asserted.


### PAL angular interpolation references (RAC2)

These PAL functions use the public [OpenRAC RAC2 decompilation](https://github.com/OpenRAC/rac2-decomp)
at commit `99f35ac2c084fc59cdf3d631f8f960a825e7a49c` as a reference.
The immutable revision's `LICENSE` and `LEGAL.md` cover its authored C under GPL-3.0;
RAC4 addresses, operation order, physical interfaces and compiler output were checked independently.

| RAC4 source | RAC2 source | Donor function |
| --- | --- | --- |
| `src/pal/overlays/shared/L01_00596268.c` | `src/levels/shared/L00_00316F60.c` | `func_L00_0031AD40` |
| `src/pal/overlays/shared/L01_00596140.c` | `src/levels/shared/L00_00316F60.c` | `func_L00_0031ABE0` |

The upstream revision also retains this earlier MIT notice in its `THIRD_PARTY_NOTICES.md`:

```
MIT License

Copyright (c) 2026 llesieur99

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Public syscall ABI reference (`src/core/pad/usb_input_rpc_end.c`)

The declaration of `func_00126BD0` was checked against the single-argument
`s32 iSignalSema(s32)` interface and syscall number -0x43 in the open-source
[ps2dev/ps2sdk kernel.h](https://github.com/ps2dev/ps2sdk/blob/master/ee/kernel/include/kernel.h)
and [syscallnr.h](https://github.com/ps2dev/ps2sdk/blob/master/ee/kernel/include/syscallnr.h),
licensed under the [Academic Free License 2.0](https://github.com/ps2dev/ps2sdk/blob/master/LICENSE).
This is an ABI reference only; no implementation or header was imported.
The RAC4 wrapper was reconstructed and verified against the retail program.

The same public references establish the syscall interfaces used by
`src/core/kernel/exit_program.c`: a single signed status argument for exit, and no input
arguments for the memory-size query and TLB initialization. Only interface
facts were used; no implementation or header was imported.
