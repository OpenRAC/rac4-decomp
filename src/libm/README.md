# libm

Retail links the math library (`libm`) into `core_text`. These functions were
not written for the game: they are the sources of newlib's libm (fdlibm), built
by Sony's toolchain, so they are rebuilt from those sources unchanged.

- **Sources:** newlib, snapshot 2000-02-17 (`newlib/libm/math` and
  `newlib/libm/common`), copyright Sun Microsystems and others, under the
  permissive notices in each file's header (see `THIRD_PARTY_NOTICES.md`).
  Only the members that match retail are kept here (27 of 40 in the range);
  the rest are left out until they match.
- **Compiler:** Sony's `2.9-ee-991111` through its driver, `-O2 -G2`, one object
  per source file (`tools/build_libm.sh`; headers from the same snapshot via
  `tools/get_newlib.sh`). `-O3` and `-G0` give the same result, `-G8`, `-O1` and
  `-fno-strict-aliasing` are worse.
- **Mapping:** `config/libm.tsv` pairs each function with its retail address
  (`tools/map_archive.py`, from the library archive in the toolchain mirror);
  `tools/audit_matches.py` checks the bytes.
- **The other 13 members** (`e_fmod`, `e_pow`, `e_sqrt`, `s_rint`, `ef_asin`,
  `ef_exp`, `ef_log`, `ef_log10`, `ef_pow`, `ef_rem_pio2`, `ef_sqrt`, `sf_scalbn`,
  `wf_acos`) match as single files in `src/core/`, not through
  `tools/build_libm.sh`: the driver used there does not place retail's nops
  before `div.s` and after FP compares. Most use `@ee29-01` with `-O2 -G2
  -fno-builtin -Wa,-G0`; each file's `cflags` line has its exact options.
- **Likely original build:** the `2.9-ee-991111-01` compiler with the assembler of
  its own package (`ee/bin/as`, 2.9-ee-991111) and `-O2 -G2 -fno-builtin` gives
  the retail code of all 40 members from this snapshot, with `INT_MAX` defined
  and `s_rint`'s `w` kept in a register. The repository's tools do not run that
  assembler.
