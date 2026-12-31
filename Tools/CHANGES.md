# Tool changes

Newest last. Protected tools change only through `anticheat.py trial/accept`; free tools are logged here by hand.

- 2026-10-28 **scoreall.py** (protected, reviewed by the user): also finds Original\SimJP.exe, so Src\SimJP builds can be scored.
- 2026-10-30 **setup**: tools split into free and protected (Tools\TOOLS.md, CLAUDE.md "Improving the setup"); protected
  tools now change through Tools\proposed\<name>\ + anticheat.py trial/accept.
- 2026-11-10 **notes_index.py** (free, new): index of MATCHING_NOTES.md with --show / --find.
- 2026-11-10 **localai\watch_ai.py** (free, new): local model reads long files and reports a short answer (Tools\queue\ask_*.json).
- 2026-11-10 **anti-cheat** (the user's): PC calibration of the readability checks, probe-session detection, README status block, `public repository`.
- 2026-11-11 **permuter\permute.py** (free, new): background permuter, scratch builds in Src\zzperm, report in Notes\permuter. Tested against a stand-in build machine only; the first run in the real VM is its real test.
- 2026-11-11 **fields.py** (free, new): class fields recovered from the methods' use of `this`. Checked against TViewport's known layout (JPOG) and UIControl (Zoo).
- 2026-11-11 **regress.py** (free, new): shared-header guard (`--who`, and regressions against Notes\verified_functions.csv).
- 2026-11-11 **hostbuild\hostbuild.py** (free, new) and `permute.py --host`: builds on the PC into Results_host\. Tested with a stand-in compiler only; `--check` is the real test on the PC.
- 2026-11-11 **neighbours.py** (free, new): nearest matched neighbours of a function, by its original code (masked registers/numbers, 3-gram prefilter + sequence ratio).
- 2026-11-11 **batch.py** (free, new): one table of verdicts for every function of the given source files (quick look, not the verdict).
- 2026-11-11 **permuter\permute.py**: `--list` now ranks the last build's near misses by bytes that differ (via batch.py); warns at the start when the target is not a near miss. First real run (JPOG TGFXFileInstanceObject::Render, 204 bytes off) found nothing in 2,117 variants - as expected for a big difference.
- 2026-11-11 **anti-cheat** (the user's): checker self-test [4b] - every run, up to 20 matched functions are compared with one byte of the original changed and at a wrong address; any acceptance is a FAIL.
- 2026-11-11 **localai\watch_ai.py**: works with llama.cpp's llama-server as well as Ollama (finds either, waits while the model loads, thinking off, uses the server's context); new `start_local_ai.bat` starts model + watcher.
- 2026-11-11 **next.py** (free, new): ranks unwritten functions by estimated cost, so sessions start from a list.
- 2026-11-11 **localai\preread.py** (free, new): local-model digests of next.py's top targets before a session (PREREAD.md); start_local_ai.bat runs it, watch_ai.py keeps PREREAD.md current.
- 2026-11-11 **permuter\permute.py**: `--auto N` overnight mode over the closest near misses, with a summary report.
- 2026-11-11 **mapsuggest.py** (free, new): map entries for unverified references, written only when two or more matched functions agree.
- 2026-11-11 **hostbuild\hostbuild.py**: `--check all`; JPOG reads Results\ALL.txt directly; folders without .cpp (headers only) are skipped.
- 2026-11-11 **anti-cheat** (the user's): session ledger [5b] - one row per run in Notes\SESSIONS.csv (kept out of the public repository).
- 2026-11-12 **localai\watch_ai.py**: answers cite the file in each labelled section (they had copied the example's MATCHING_NOTES.md); runs `Tools\queue\preread_<id>.txt` requests from sessions.
- 2026-11-12 **localai\preread.py**: `--va` (digests of chosen functions) and `--evidence` (naming evidence for placeholders: callers' use, strings, candidates with their lines).
- 2026-11-12 **permuter\permute.py**: `--auto` runs Notes\PERMUTER_TARGETS.txt (written by sessions) first, then moves it to Notes\permuter\.
- 2026-11-12 **next.py**: Zoo map names shown as Class::method.
- 2026-11-12 **CLAUDE.md**: local model used every session (concrete jobs, queue-then-build), documentation rounds, attempts.csv after every scored round, PERMUTER_TARGETS.txt.
- 2026-11-12 **localai\watch_ai.py**: when the model server dies mid-answer (crash, window closed) the question stays queued and the watcher waits for the server, instead of saving the error as an answer; a request that kills the server three times is set aside as out\<id>.failed.txt. preread.py re-asks questions whose saved answer was such an error.
- 2026-11-12 **inlinecheck.py** (free, new): JPOG's call-site evidence method for missing inlines, automated for both projects. **Notes\FROM_ZOO.md**: leads from the Zoo Tycoon project.
- 2026-11-13 **permuter\permute.py**: `--auto` runs PERMUTER_TARGETS.txt closest first, skips targets more than 24 bytes off (JPOG) without a build, and keeps targets it did not reach queued (it used to retire the whole file after one run).
- 2026-11-13 **localai\watch_ai.py**: every build request (Tools\queue\request*.txt) makes the watcher pre-read that folder's next 12 unwritten functions (at most once per folder per 15 minutes). **CLAUDE.md**: the check-before-you-read rule for inputs over 8 KB. **start_local_ai.bat**: OFFLOAD= setting (card placement) for larger models.
- 2026-11-13 **Notes\FOR_OPUS.md** + CLAUDE.md "Hand-off to Opus": Sonnet sessions hand hard functions (over 400 bytes, x87/STL-heavy, open-wall families, judgement leads) to Opus sessions without spending budget; separate Opus prompt.
- 2026-11-13 **show.py**: accepts Class::method (ctors/dtors too), shows up to four matching overloads at once, suggests similar names when nothing matches, and disassembles with capstone when objdump is missing. **CLAUDE.md**: breadth across DLLs (next.py without --folder; structural work goes to FOR_OPUS.md).
- 2026-12-12 **safedisc_iat** (protected, accepted): safedisc_iat: recognise SimJP.exe's own import slots. Files: Tools/symcheck.py. Trial: +34 accepted, -0 rejected, 0 re-tiered.
- 2026-12-12 **mismatch.py** (free, new): mismatch groups, compact diffs and local-model digests for mismatch sessions; **localai\watch_ai.py**: mismatch.py may be run from Tools\queue\run_<id>.txt; **CLAUDE.md** / **WORKFLOW_REFERENCE.md**: mismatch sessions work group by group, digest first.
- 2026-12-13 **safedisc_stub** (protected, accepted): safedisc_stub: calls SafeDisc rewrote are "unverified", not wrong. Files: Tools/symcheck.py. Trial: +28 accepted, -0 rejected, 0 re-tiered.
- 2026-12-14 **mapsuggest.py** (free): JPOG entries write a target at or above the image base as an address, matching how verdict.py, symcheck.py and read_map read the map; **Notes\SimJP.map**: the 165 data RVAs at or above 0x400000 rewritten as addresses (they were read as addresses, so every mapped string and global in SimJP.exe failed with "relocation target differs").
- 2026-12-16 **incremental_build** (protected, accepted): incremental_build: compile only what changed. Files: Tools/build_core.bat. Trial: +0 accepted, -0 rejected, 0 re-tiered.
- 2026-12-16 **incremental_build2** (protected, accepted): incremental_build2: fixes to incremental_build (accepted 2026-12-16). Files: Tools/build_core.bat. Trial: +0 accepted, -0 rejected, 0 re-tiered.
- 2026-12-16 **show.py** (free): `--source <Src folder> [--part N]` prints every source file of a folder under Src\ (read-only), so a session without a shell reads a folder with a few run requests instead of staging hundreds of files.
- 2026-12-16 **incremental_build3** (protected, accepted): incremental_build3: fix the header search that stalled round 826. Files: Tools/build_core.bat. Trial: +0 accepted, -0 rejected, 0 re-tiered.
- 2026-12-16 **variant_size_limit** (protected, accepted): variant_size_limit: refuse variant files over 128 KB. Files: Tools/build_core.bat. Trial: +0 accepted, -0 rejected, 0 re-tiered.
- 2026-12-19 **limited_template_rows** (protected, accepted): verdict.py: let a COMPILER_LIMITED.md row name a template member by its mangled name. Files: Tools/PROPOSAL_limited_template_rows.md, Tools/verdict.py. Trial: +0 accepted, -0 rejected, 0 re-tiered.
- 2026-12-22 **importnames.py** (free, new): names the 23,416 calls and reads through SimJP.exe's original import table in decompiled\SimJP.exe.c (untouched export kept as SimJP.exe.c.raw); **show.py**: the same names in SimJP disassembly; **localai\watch_ai.py**: importnames.py may be run from Tools\queue\run_<id>.txt.
- 2026-12-22 **twins.py** (free, new): replaces trivial.py's clusters.md as the list of repeated code (259 functions with a verified twin, 603 in 266 families).
- 2026-12-22 **count_fix** (anticheat.py, run by the user): Tools\proposed\count_fix\fix_count.py - totals per (file, address); verification unchanged.
- 2026-12-23 **layoutcheck.py** (free, new): class sizes and member offsets checked before a build. Recreating the ACamera mistake of round 917 gives 7 SIZE and 7 OFFSET lines; the current headers give 2 and 1.
- 2026-12-24 **slim_bundle** (protected, PROPOSED): bundle.c (new) writes ALL.txt without repeated copies of header functions; build_core.bat reports files that did not compile in DONE.txt and FAILED.txt.
- 2026-12-23 **slim_bundle** (protected, accepted): slim_bundle. Files: Tools/build_core.bat, Tools/bundle.c. Trial: +0 accepted, -0 rejected, 0 re-tiered.
- 2026-12-25 **mismatch.py** (free): new diagnosis (calls, then structure with registers renamed, registers last), padding ignored, new command `recheck` -> Notes\SECOND_LOOK.md. Statuses, budgets and verdict.py's categories are untouched.
- 2026-12-25 **precheck.py** (free, new): the check before a round, see TOOLS.md. Measured on the 795 source files of 2026-12-13: it
  named 177 of 9,088 verified functions (1.9%, false alarms) and 693 of 1,243 mismatches (56%). Most of those are one family
  (constructor calls that ours inlined); without it about 30% of the mismatches. 21 files did not compile in clang (Windows names it lacks).
- 2026-12-25 **next.py** (free): `--round N` for big rounds over all game files; SimJP functions with signs of `-Op` are left out unless
  `--all` (1,100 now; the same test hits 19 of the 10,664 matched SimJP functions, so it hides few good targets).
- 2026-12-24 **shrinkwrap_label** (protected, accepted): shrinkwrap_label: an ordinary push is no longer labelled "shrink-wrap". Files: Tools/triage_lib.py. Trial: +0 accepted, -0 rejected, 0 re-tiered.
- 2026-12-25 **precheck.py** (free): far fewer false warnings. In rounds 966-973 only 73 of about 269 warnings were real. The first
  measurement (1.9% false) was misleading: it counted all verified functions, mostly tiny ones. Now helpers are followed on both sides,
  memory and string housekeeping is ignored, offsets are compared only in functions of up to 40 instructions, GLOBALS is gone and
  compiler-limited functions are skipped. Same source, PGUICore and TGuiInterface: of 82 new functions that matched it wrongly named 20
  before and 0 now; of 50 new ones that did not match it named 24 before and 7 now. Source of 2026-12-13: 38 of 9,088 verified functions named (0.4%).
- 2026-12-25 **precheck.py** (free): more Windows and Direct3D names in its stub headers. Still missing: the OSVERSIONINFO names (TKernelInterfaceInfo.cpp).
- 2026-12-25 **precheck.py** (free): the three false patterns of rounds 977-982 are fixed (jump tables read as slots, one-sided slots, calls inside
  a callee we cannot resolve). Re-measured: 0 of 82 new matches named wrongly, 30 of 9,144 old ones (0.3%). If fewer than half of its
  warnings are real in the next session as well, keep only the compile check.
- 2026-12-25 **next.py** (free): the 10-byte float spill (`fstp xword [esp+n]`) also counts as a sign of `-Op`; 20 of 10,898 matched functions have any sign.
- 2026-12-25 **precheck.py** (free, session of rounds 983-988): calls through the SafeDisc stub are no longer reported, and a helper without a name that
  both sides call is not opened up. Stub headers: strrchr, GlobalAlloc, GlobalFree. Still missing: wide-character functions, LARGE_INTEGER::LowPart.
- 2026-12-26 **precheck.py** (free): only the compile check by default; the comparison of calls, slots and offsets is behind `--calls`. In rounds
  983-988 only 6 of its 16 warnings were real (38%, as in rounds 977-982).
- 2026-12-26 **next.py** (free): `jcc L; jmp L2; L:` and `fchs; fadd` count as signs of `-Op`. With all signs: 23 of 10,974 matched SimJP functions
  have one, 1,244 of 1,552 unwritten ones. The 16 new SimJP functions of round 989 that all missed had these two.
- 2026-12-26 **srcsum.py** (free, new): sha1 and size of every file under Src\, so a session can see which files differ from its copy.
- 2026-12-29 **collect_delete.py / .bat** (free, new, asked for by the user): moves the files named in `_delete\LIST.txt` out of the project into
  `_delete\`. It is the one free tool that takes files out of Src\; it never writes or changes any there.
- 2026-12-29 **icc6test.py** (free, new): the ICC 6.0 test. Tested with a stand-in compiler only (5 planted fixes and 7 planted breaks all found, no
  others); not run with ICC 6.0 yet: it needs Intel's unmodified icl.exe and a licence file, and stops when icl.exe differs from icl.exe.bak.
- 2026-12-30 **precheck.py** (free): the stub of stdio.h knows fopen, fread and fclose.
- 2026-12-30 **lostdefs.py** (free, new): matched functions without a definition in the build. Tested on round 1019 (15 rows) and 1020 (7 more, all from one
  overwritten file).
- 2026-12-31 **next.py** (free): the signs of -Op follow the comparison with all matched SimJP functions: fnstcw / fldcw with `fistp qword` no longer counts (an
  ordinary conversion to unsigned int); new are `fdiv` by a constant, a store-and-reload or `fchs` + `fadd` with a few instructions in between, and
  `jcc L; jmp X` with alignment padding between the jmp and L.
- 2026-12-31 **shapecmp.py** (free, new): compares the test shapes of a Var file with the original. It gives no verdicts.
