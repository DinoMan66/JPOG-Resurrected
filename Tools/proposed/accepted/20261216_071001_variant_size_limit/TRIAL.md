# Trial of tool proposal 'variant_size_limit' - JPOGDecompiled

Run 2026-12-16 07:09 by AntiCheat/anticheat.py. Proposal hash `19b365f78236a4d1`.

**Result: NEUTRAL - no function changes verdict**

- functions verified: 0 rows with the current tools (0 MATCH), 0 with the proposed tools (0 MATCH)
- newly accepted (MISMATCH -> MATCH): **0**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 0
- not tested here (build scripts): build_core.bat

## Diff

```diff
--- Tools/build_core.bat (current)
+++ Tools/build_core.bat (proposed)
@@ -222,4 +222,15 @@
 :one
 set N1=%~1.%~n2
+rem a variant file over 128 KB is refused: it costs minutes per round to compile, dump and bundle
+set "NM=%~n2"
+set SZ=0
+for %%s in ("%~2") do set SZ=%%~zs
+if /i "%NM:~0,3%"=="Var" if %SZ% GTR 131072 (
+  del /q "%RES%\%N1%.txt" "%RES%\%N1%.rel" "%OUT%\%N1%.txt" "%OUT%\%N1%.rel" >nul 2>&1
+  > "%RES%\%N1%.compile.txt" echo REFUSED: %~2 is %SZ% bytes - variant files must stay under 128 KB ^(CLAUDE.md^)
+  copy /y "%RES%\%N1%.compile.txt" "%OUT%\" >nul
+  echo   REFUSED: %~1\%~2 ^(%SZ% bytes^)
+  goto :eof
+)
 rem extra compiler flags: Src\<Dll>\flags.txt (whole folder) and <file>.cpp.flags (one file)
 set XF=
```

