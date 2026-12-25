# incremental_build2: fixes to incremental_build (accepted 2026-12-16)

1. **DONE.txt now ends with OK** (`round-NNN <time> [incremental, 12 file(s)] OK`). The anti-cheat's --rebuild accepts a
   build only when the line ends with OK, so `... OK incremental, 0 file(s)` was read as a failed build.
2. **The anti-cheat's --rebuild is always a FULL build** (its request id starts with "anticheat"). Its check must cover a
   complete fresh build, not only what changed. Normal rounds stay incremental.
3. **Faster ALL.txt bundle.** The bundle was built by appending 1,300+ files one at a time across the shared folder:
   about 3.5 minutes even when nothing was compiled (2026-12-16 16:xx: 220 s for 0 files), and over 10 minutes after a
   full build. Each result file is now also kept on the VM's own disk (%TEMP%\jpogres), and the bundle is built there
   in one pass and copied to Results\ once. The bundle's contents and format are unchanged.

The first round after accepting is a full rebuild, because the local copy (%TEMP%\jpogres) is created then. Rounds after
that are incremental.
