# Deferred decisions (do not work on these)

Two questions the project owner is deferring until people experienced in matching decompilation have given advice.
**Until this file says DECIDED: no inline assembly in Src\, no `-Op` in any flags.txt, no attempts on the functions below, and do not look
for another way to get the same bytes.** They stay counted as not matching. Opened 2026-12-16.

## A. Functions that look like original assembly (13, all in TKernelInterface.dll)

Status: DEFERRED. What is proven and what is only inferred:

| Group | Functions | Evidence | Confidence |
|---|---|---|---|
| A1 | TMath::TruncToInt 0x19030, FloorToInt 0x19070, CeilToInt 0x19090 | See below: a published assembly routine | Very high for the first two, high for CeilToInt |
| A2 | TMath::Pow 0x1acf0, Log 0x1ad40, Exp 0x1ad90, ATan 0x1ade0, ACos 0x1ae30, ASin 0x1ae80, and Gain075 0x1a890 / Bias 0x1aa30 (not written yet; same code inlined) | The x87 control word is saved, set to 0x27F and restored around the C library call | High that it is in the source; the exact spelling is unknown |
| A3 | TRandom::GetInt(int, int) 0x24a00, GetInt(int) 0x24a40 | ebp frame, every value in a stack slot, `mul [local]`, result taken from edx | Likely, not proven: a C++ version with a 64-bit product exists and does not match |

**A1.** TruncToInt and FloorToInt are, instruction for instruction, the `_truncate` and `_ifloor` procedures of section 27.5 ("Converting from
floating point to integer") in Agner Fog, "How to optimize for the Pentium family of microprocessors" (the copy checked is dated
2000-07-03; a copy is at https://www.codingnow.com/file/pentopt.htm). Same order, same registers, same constant 7FFFFFFFh. The only differences: the argument is a
float (DWORD) instead of a double (QWORD), and `ret 4` instead of `ret` (stdcall). The game shipped in 2003. CeilToInt is the mirrored form with
the `setg` ending that `_truncate` also uses; the manual's own round-up version could not be read, so that one is not checked.
There is no ebp frame, so the original was a naked function or a separate .asm file, not assembly statements inside C++.

**A2.** The constant 0x27F occurs in these eight functions and nowhere else in the 19 binaries (search for `mov eax, 27Fh`). TMath::FMod and
NormaliseAngle in the same DLL call `fmod` without it, and TRenderInterface calls `pow` and `exp` without it, so it does not come from the
compiler's library-call handling. `-Qpc32` and `-Op` were tried on TMath.cpp and do not produce it. The surrounding code is compiled C++.

## B. The compiler option `-Op` for SimJP.exe (53 functions known to need it; 1,561 wait for the decision)

Status: DEFERRED. This is not assembly and not a source trick. It is a documented option of the original compiler ("maintain floating-point
precision", `-mp` on Linux), and the question is only whether the project should use it.
- For: SimJP.exe has 769 `fistp dword` conversions and 2,359 `fstp [esp+n]; fld [esp+n]` pairs; the 18 DLLs have none of either. In round 827 the same
  expressions were compiled with each option and only `-Op` gave all four original shapes. It applied to the whole program, not to chosen
  functions. 53 functions matched with it and stopped matching without it.
- Against / open: `x * 2.0f` still differs with it (original `fmul`, ours `fadd`). The anti-cheat's list does not contain it, although CLAUDE.md
  rule 2 reads `/O..`; whoever decides should make the two agree.
- Scale on 2026-12-26, measured on the instructions of each function itself: 1,235 unwritten, 233 mismatching and 93 compiler-limited SimJP functions show a
  sign of it, together about 744 KB of code. 232 unwritten SimJP functions show none. 2 of about 11,000 matched ones have a sign. How many would match with the option is not known.
- What the test in rounds 828-831 showed: with `-Op` in Src\SimJP\flags.txt no function that had matched before stopped matching (about 7,000 were
  matched then), and 53 matches depended on it when it was taken out in round 832.
- Not proven: that `jcc L; jmp L2; L:` in functions without floating point comes from `-Op`. Measured on 2026-12-31: none of 11,206 matched SimJP
  functions has it, neither with L directly behind the jmp nor with alignment padding in between; 77 have a `jcc; jmp` whose jcc goes elsewhere.
  `fnstcw` with `fistp qword` is no sign.
- Checked again on 2026-12-30, following every function from its entry point: 1,209 of the 1,211 unwritten SimJP functions have a sign that no matched function
  has. The other two (GetFlockImpulses 0x23bfb0, AMiniRgrAttackState::AddUnitToRadar 0x150ce0) and the AMinimap constructor do arithmetic between two literals at run
  time (`1.0f / (1.0f + 4.0f)`, `255.0f * 0.533f`, `0.0f > 0.1f`). Round 1031 showed that our compiler works all of these out itself at -O2, so they wait for -Op too.
- Written functions with a sign: `Notes\OP_MISMATCHES.md`.
- 17 open and 4 limited SimJP functions have the form with padding and probably wait for the option as well: Learn 0xa3530, AddAnimBreakpoint 0x2564b0,
  RemoveOldestItem 0x201e90, GetServiceQuality 0x1000e0, AddBuilding 0xe1c60, Max 0x8fe80, ConsiderBuildingAttraction 0x285c70, Create 0x281dc0,
  StoreInputWeights 0x266aa0, PlayAnims 0x253200, GetEarlyStopRadius 0x245a40, InsertIntoOpenList 0x228360, SerialiseResearchList 0x20a1e0,
  AddEventToFolder 0x205540, RenderTreeList 0x1e1340, GUIPaintHandler 0x1ac080, AddKeyToFront 0x10dde0; limited: NearestTarget 0x147420, Compute 0x2652c0,
  GetRoadPoint 0x21d050, AddUIFootPrint 0x122ec0. No attempts on these in mismatch sessions.
- All 18 DLLs contain their compiler command line (build 020125Z, -O2, no -Op). SimJP.exe contains none, so its options can only be inferred.
- The 53 functions are listed in NOT_MATCHING.md ("Depends on -Op").

## D. TTerrainMaterialHAL::PreRender (TTerrainShaderD3D.dll 0xe450)

Status: DEFERRED by the user on 2026-12-30. The original contains an unused local (0.66) and an unused static vector (0.8). Without them our version cannot
match; with them the anti-cheat may report a fakematch. The version in Src\ has neither and stays counted as a mismatch. No further attempts, also not in
the mismatch sessions, until the user decides.

## E. Functions with an assembly routine inlined in them (5 DLL functions, found 2026-12-30)

Status: DEFERRED together with section A, for the same reason: plain C++ cannot give these instructions, and no inline assembly may be added.
- TMath::RoundToInt (TKernelInterface 0xe850) is `fld; fistp dword; mov eax`: it rounds to the nearest number without changing the x87 control word. Our
  compiler turns `(int)x` in the DLLs into a bit test and shifts, and `(unsigned int)x` into `fistp qword` with a changed control word, never into this. The
  original has the routine inline in: ASimJPHeightFieldGeneration::CreateRivers (SimJPTerrain 0x122f0, four times; our version is in
  Notes\removed\CreateRivers.md), AUnitBalloon::Imp_UpdateAesthetics (Units 0xde60, once), AUnitTornado::CheckForUnitsInRange (Units 0x272f0, twice) and
  TTerrainShaderHAL::LoadVolumeTextures (TTerrainShaderD3D 0x8d30, twice). Everything else in them reads as ordinary C++.
- TSkinShaderHAL::Render (TSkinShaderD3D 0x2570, 8,912 bytes) has `movups / mulps / addps / unpcklps` at 0x429f, the instructions of
  SSETransformAndRotateVector (0x50f0), which is deferred as well.

## What other projects do (web search, 2026-12-16)

They agree that inline assembly must not be used to *get* a match. They differ on functions that were assembly in the *original*:
- zeldaret/botw (AGENTS.md): no inline assembly for matching; keep the function non-matching. https://github.com/zeldaret/botw/blob/master/AGENTS.md
- lemiur/shsm-decomp: written as assembly, listed apart, counted neither as matched nor as open; evidence required. https://github.com/lemiur/shsm-decomp
- anpage/demech2 (MechWarrior 2, Windows, the closest case): original assembly is reproduced as assembly, each function on an allow list with what
  shows it was hand-written. https://github.com/anpage/demech2
- mitsevox/n100f: hand-written assembly needs provenance from the original library; another decompilation is not proof. https://github.com/mitsevox/n100f/pull/28
- khasinski/rage-racer-decomp: failing to find matching C does not prove hand-written origin. https://github.com/khasinski/rage-racer-decomp
- Read in full on 2026-12-26 (files from the user): botw's AGENTS.md also asks contributors to name the AI model used; demech2's asm_allowlist.txt gives every
  assembly function a fingerprint in the original that a tool checks, or a written review where no fingerprint holds. Neither file is about compiler options.
(shsm-decomp, demech2, n100f and rage-racer-decomp were read as search excerpts only, not in full.)

Added 2026-12-29 (web search, read as excerpts only):
- brotchie/daggerfall-decomp (DOS, 1996): the game's own C is 100% matched and the rebuilt FALL.EXE is byte-identical; the original's assembly is kept as src/int.asm.
  https://github.com/brotchie/daggerfall-decomp
- Druthulu/BFM-decomp (PlayStation, 1998): byte-identical; 27 hand-written assembly routines are kept as assembly. https://github.com/Druthulu/BFM-decomp
- Precedent for the trick in A2: ioquake3 code/asm/ftola.c saves the x87 control word, loads another, converts, and restores it.
  https://sources.debian.org/src/ioquake3/1.36%2Bsvn2287-1/code/asm/ftola.c

Compiler: the user looked for build 020125Z for a while without success. He has a working ICC 6.0 now. Use it for comparison only: the DLLs name 5.0.1.

Options for A: (1) leave them non-matching for good; (2) keep C++ versions in Src\, and list the functions in a separate "original assembly" tier that
is never added to the matched numbers; (3) reproduce the assembly, with an allow list in the anti-cheat and the same separate tier.

## Questions to post (three separate ones; say in the post that the code is written with Claude)

> **1. A compiler option recovered from the binary.** I'm working on a matching decompilation of a 2003 Windows game (Intel C++ 5.0.1, x86). Its 18 DLLs still
> contain their compiler command lines (-O2 and so on); the main exe does not. The exe's floating-point code (values stored and loaded back, 80-bit
> spills, fistp conversions) only comes out right with the documented option -Op, and in a test over the whole exe -Op broke no existing match, and 53 functions match only with it.
> Would you accept -Op for the whole exe on that evidence, and what more would you want to see?

> **2. Functions that look like original assembly.** 13 functions in one DLL. Two (float truncate and floor) are the same instructions in the same order as the
> routines in section 27.5 of Agner Fog's Pentium optimisation manual. Eight save the x87 control word, set it to 0x27F and restore it around a C library
> math call, which no other code in the game does. Two are random-number functions with a one-operand mul; there the evidence is weaker. Would you
> leave them non-matching, or write them as assembly on an allow list and count them separately?

> **3. A compiler build.** The game was built with Intel C++ 5.0.1 for Windows, build 020125Z. I only have build 010525Z. Does anyone have 020125Z?

Places to ask: the maintainers of the projects above (lemiur's and anpage's are the nearest cases), and AdventureT/OpenJPOG, who work on the same engine.

## C. The compiler-limited functions (Stage 4, not decided)
1. Hidden compiler options: swept in October, no new match (SWEEP_RESULTS.md). 2. Patching the compiler: advised against (a guess without build 020125Z, and it
proves nothing about the source). 3. Keep the original bytes for the leftovers: taken from the user's own copy at build time, never published, counted
separately, and only after `mismatch.py recheck` has sorted out our own mistakes and ICC 6.0 (build 020321Z, licensed copy, for diagnosis only) was tried.

## Decision
(none yet - write the date, who advised, and the choice for A1, A2, A3 and B here)
