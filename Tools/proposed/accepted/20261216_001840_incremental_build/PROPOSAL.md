# incremental_build: compile only what changed

**What:** build_core.bat compiles only the .cpp files that changed since they were last compiled, plus every .cpp that
includes a changed header, directly or through other headers (up to 6 levels). The results of all other files stay
in Results\ from earlier rounds, and ALL.txt is still rebuilt from all of them.

**Why:** every round deleted all of Results\, copied the whole of Src\ and recompiled and dumped all ~600+ files in
the VM, even when a round changed 10 of them. Round time grows with the project. On 2026-12-16 a session managed only 23
rounds in 3 hours.

**How it decides:**
- A mirror of Src\ (%TEMP%\jpogmirror in the VM) records each file as it was when last compiled. `xcopy /D /L` lists
  the files that are newer than their mirror copy, or not in it yet.
- A changed header pulls in every header that names it, and then every .cpp that names any of those
  (findstr on the file name). This over-includes, which only costs a little compile time; it never misses a direct
  `#include "X.h"`.
- A changed flags.txt rebuilds its whole folder; a changed X.cpp.flags rebuilds X.cpp.
- A source that no longer exists (a deleted file, last round's Var* experiments) has its results removed.
- Before compiling, a file's old .obj and results are deleted, so a failed compile can never leave stale output.
- Changed files are copied into the mirror BEFORE compiling, so a file edited during the build is newer than its
  mirror copy and is compiled next round.

**A FULL rebuild (the old behaviour) still happens when:**
- Tools\queue\full_rebuild.txt exists (it is deleted after use);
- the request names another compiler (a request that names one folder compiles only that folder's changed files);
- there is no mirror yet (the first round after installing this);
- Results\ALL.txt is missing;
- more than 400 files are affected.

DONE.txt says which: `round-NNN ... OK incremental, 12 file(s)` or `OK full (reason)`.

**Safety:** nothing is scored differently, and the compiler and flags are unchanged. The anti-cheat's own --rebuild
still verifies a full fresh build. The trial cannot run build scripts; check the first two rounds after accepting:
1. The first round is FULL and creates the mirror.
2. The next round says "incremental" and lists only the files you changed.
