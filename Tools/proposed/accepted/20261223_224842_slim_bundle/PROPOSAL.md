# slim_bundle

**What changes.** `build_core.bat` lets a small C program (`bundle.c`, new, compiled in the VM with Visual C++ 6 each round) write
`Results\ALL.txt`. If the program does not compile or fails, the plain bundle is written exactly as before.
It also writes the files that gave no object to `Results\FAILED.txt` and says so in `DONE.txt` (the line still ends with OK).
Compiler, flags, file selection and the separate result files are untouched.

**Why.** ALL.txt reached 406 MB; over 400 MB it cannot be transferred (rounds 928 and 939 could not be scored). Writing and copying it takes about
two minutes of every round, even when one file changed. About 90 % are copies of the same header functions, one per object.
In rounds 922-925 a file did not compile and nobody noticed.

**What is left out.** A function whose name, listing and relocations are identical to one already written for the same game file, and .rel lines no tool
reads (data sections, undefined symbols, readable names). A copy that differs in any byte stays. Section names stay (the anti-cheat checks them).

**Tested** (outside the VM): built as a 32-bit Windows program and run on 34 real objects (19.9 MB -> 3.1 MB). The anti-cheat's checks and re-verification gave the
same 1,797 rows from both bundles; scoreall.py gave the same report, attempts.csv, tracker and COMPILER_LIMITED.md. 407 MB took 8 seconds.
NOT tested: compiling bundle.c with Visual C++ 6 on Windows XP. The fallback covers that case.

**Expected trial result.** NEUTRAL (no Python tool changes; build scripts are not run by the trial). Review the batch diff, accept, then run the anti-cheat with --rebuild:
the verified total must not drop.
