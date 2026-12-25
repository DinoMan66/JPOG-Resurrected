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

## B. The compiler option `-Op` for SimJP.exe (53 functions)

Status: DEFERRED. This is not assembly and not a source trick. It is a documented option of the original compiler ("maintain floating-point
precision", `-mp` on Linux), and the question is only whether the project should use it.
- For: SimJP.exe has 769 `fistp dword` conversions and 2,359 `fstp [esp+n]; fld [esp+n]` pairs; the 18 DLLs have none of either. In round 827 the same
  expressions were compiled with each option and only `-Op` gave all four original shapes. It applied to the whole program, not to chosen
  functions. 53 functions matched with it and stopped matching without it.
- Against / open: `x * 2.0f` still differs with it (original `fmul`, ours `fadd`). The anti-cheat's list does not contain it, although CLAUDE.md
  rule 2 reads `/O..`; whoever decides should make the two agree.
- The 53 functions are listed in NOT_MATCHING.md ("Depends on -Op").

## What other projects do (web search, 2026-12-16)

They agree that inline assembly must not be used to *get* a match. They differ on functions that were assembly in the *original*:
- zeldaret/botw (AGENTS.md): no inline assembly for matching; keep the function non-matching. https://github.com/zeldaret/botw/blob/master/AGENTS.md
- lemiur/shsm-decomp: written as assembly, listed apart, counted neither as matched nor as open; evidence required. https://github.com/lemiur/shsm-decomp
- anpage/demech2 (MechWarrior 2, Windows, the closest case): original assembly is reproduced as assembly, each function on an allow list with what
  shows it was hand-written. https://github.com/anpage/demech2
- mitsevox/n100f: hand-written assembly needs provenance from the original library; another decompilation is not proof. https://github.com/mitsevox/n100f/pull/28
- khasinski/rage-racer-decomp: failing to find matching C does not prove hand-written origin. https://github.com/khasinski/rage-racer-decomp
(shsm-decomp, demech2, n100f and rage-racer-decomp were read as search excerpts only, not in full.)

Options for A: (1) leave them non-matching for good; (2) keep C++ versions in Src\, and list the functions in a separate "original assembly" tier that
is never added to the matched numbers; (3) reproduce the assembly, with an allow list in the anti-cheat and the same separate tier.

## Question to post

> I'm working on a matching decompilation of a 2003 Windows game (Intel C++ 5.0.1, x86). My rules forbid inline assembly. 13 functions in one DLL look
> like they were assembly in the original. Two of them (float truncate and floor) are the same instructions, in the same order, as the routines in
> section 27.5 of Agner Fog's 2000 Pentium optimisation manual. Eight others save the x87 control word, set it to 0x27F and restore it around a CRT
> math call, which no other code in the game does. 1) Is this enough evidence to call them original assembly? 2) Would you leave them as
> non-matching C++, or write them as assembly and count them separately? 3) Separately: the main exe shows strong signs of being built with
> the compiler's floating-point precision switch (/Op) while the DLLs do not. Do you treat a whole-program flag recovered this way as legitimate?

Places to ask: the maintainers of the projects above (lemiur's and anpage's are the nearest cases), and AdventureT/OpenJPOG, who work on the same engine.

## Decision
(none yet - write the date, who advised, and the choice for A1, A2, A3 and B here)
