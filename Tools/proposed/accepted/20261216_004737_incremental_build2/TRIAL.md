# Trial of tool proposal 'incremental_build2' - JPOGDecompiled

Run 2026-12-16 00:47 by AntiCheat/anticheat.py. Proposal hash `50f7885a7c76b8b5`.

**Result: NEUTRAL - no function changes verdict**

- functions verified: 12717 rows with the current tools (11519 MATCH), 12717 with the proposed tools (11519 MATCH)
- newly accepted (MISMATCH -> MATCH): **0**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 0
- not tested here (build scripts): build_core.bat

## Diff

```diff
--- Tools/build_core.bat (current)
+++ Tools/build_core.bat (proposed)
@@ -19,4 +19,6 @@
 set MIRROR=%TEMP%\jpogmirror
 set T=%TEMP%\jpogbuild
+rem RES = a local copy of every result file: the ALL.txt bundle is built from it on the VM's own disk
+set RES=%TEMP%\jpogres
 
 set VCVARS=C:\Program Files\Microsoft Visual Studio\VC98\Bin\VCVARS32.BAT
@@ -32,4 +34,5 @@
 if not exist "%OUT%" mkdir "%OUT%"
 if not exist "%T%" mkdir "%T%"
+if not exist "%RES%" mkdir "%RES%"
 
 if not defined ICCDIR (
@@ -53,4 +56,7 @@
 if not exist "%WORK%\include" set FULL=first build
 if not exist "%OUT%\ALL.txt" set FULL=no previous results
+if not exist "%RES%\*.compile.txt" set FULL=first build
+rem the anti-cheat's --rebuild must always check a complete fresh build
+for /f "tokens=1" %%a in ("%REQ%") do echo %%a| findstr /b /i "anticheat" >nul && set FULL=anti-cheat check
 
 rem optional diagnostic commands from Claude (Tools\queue\cmd.bat), output to Results\cmd.txt
@@ -66,11 +72,19 @@
 del /q /s "%ROOT%\Src\Var*.cpp" >nul 2>&1
 del /q /s "%ROOT%\Src\Var*.flags" >nul 2>&1
-rem one bundle with everything, so a single file can be fetched (never the old bundle or status files)
-if exist "%OUT%\ALL.tmp" del /q "%OUT%\ALL.tmp" >nul 2>&1
-del /q "%OUT%\ALL.txt" "%OUT%\DONE.txt" >nul 2>&1
-for %%f in ("%OUT%\*.txt") do call :bundle "%%f"
-copy /y "%OUT%\ALL.tmp" "%OUT%\ALL.txt" >nul
-del /q "%OUT%\ALL.tmp" >nul 2>&1
-> "%OUT%\DONE.txt" echo %REQ% OK %MODE%
+rem one bundle with everything, so a single file can be fetched: built on the VM's own disk from the local copies
+rem (reading 1,300+ files across the shared folder one by one took minutes), then copied once
+if exist "%T%\ALL.tmp" del /q "%T%\ALL.tmp" >nul 2>&1
+pushd "%RES%"
+(for %%f in (*.txt) do (
+  echo ##FILE %%f
+  type "%%f"
+  if exist "%%~nf.rel" echo ##FILE %%~nf.rel
+  if exist "%%~nf.rel" type "%%~nf.rel"
+)) > "%T%\ALL.tmp"
+popd
+copy /y "%T%\ALL.tmp" "%OUT%\ALL.txt" >nul
+del /q "%T%\ALL.tmp" >nul 2>&1
+rem the line must END with OK (the anti-cheat checks it)
+> "%OUT%\DONE.txt" echo %REQ% [%MODE%] OK
 goto :eof
 
@@ -83,4 +97,6 @@
 del /q "%OUT%\*.obj" >nul 2>&1
 del /q "%OUT%\*.rel" >nul 2>&1
+if exist "%RES%" rd /s /q "%RES%"
+mkdir "%RES%"
 if exist "%WORK%" rd /s /q "%WORK%"
 mkdir "%WORK%"
@@ -114,5 +130,5 @@
 del /q "%T%\*.txt" >nul 2>&1
 rem 1. results of sources that no longer exist (deleted files, last round's Var experiments)
-for %%r in ("%OUT%\*.compile.txt") do call :stale "%%~nxr"
+for %%r in ("%RES%\*.compile.txt") do call :stale "%%~nxr"
 rem 2. what changed since it was last compiled: xcopy /D /L lists files newer than (or missing from) the mirror
 xcopy "%ROOT%\Src" "%MIRROR%" /D /E /L /Y /I 2>nul | findstr /v /c:"File(s)" > "%T%\changed.txt"
@@ -191,4 +207,5 @@
 for /f "tokens=1,2 delims=." %%a in ("%~1") do if not exist "%ROOT%\Src\%%a\%%b.cpp" (
   del /q "%OUT%\%%a.%%b.txt" "%OUT%\%%a.%%b.rel" "%OUT%\%%a.%%b.compile.txt" >nul 2>&1
+  del /q "%RES%\%%a.%%b.txt" "%RES%\%%a.%%b.rel" "%RES%\%%a.%%b.compile.txt" >nul 2>&1
   if exist "%MIRROR%\%%a\%%b.cpp" del /q "%MIRROR%\%%a\%%b.cpp" >nul 2>&1
 )
@@ -206,10 +223,13 @@
 echo   compiling %~1\%~2 %XF% %XF2%
 rem no stale output may survive a failed compile
-del /q "%~n2.obj" "%OUT%\%N1%.txt" "%OUT%\%N1%.rel" >nul 2>&1
-> "%OUT%\%N1%.compile.txt" echo extra flags: [%XF% %XF2%]
-icl %FLAGS% %XF% %XF2% -I "%WORK%\include" -c "%~2" >> "%OUT%\%N1%.compile.txt" 2>&1
-if exist "%~n2.obj" dumpbin /disasm "%~n2.obj" > "%OUT%\%N1%.txt"
-if exist "%~n2.obj" dumpbin /relocations /symbols "%~n2.obj" > "%OUT%\%N1%.rel"
+del /q "%~n2.obj" "%OUT%\%N1%.txt" "%OUT%\%N1%.rel" "%RES%\%N1%.txt" "%RES%\%N1%.rel" >nul 2>&1
+> "%RES%\%N1%.compile.txt" echo extra flags: [%XF% %XF2%]
+icl %FLAGS% %XF% %XF2% -I "%WORK%\include" -c "%~2" >> "%RES%\%N1%.compile.txt" 2>&1
+if exist "%~n2.obj" dumpbin /disasm "%~n2.obj" > "%RES%\%N1%.txt"
+if exist "%~n2.obj" dumpbin /relocations /symbols "%~n2.obj" > "%RES%\%N1%.rel"
 if not exist "%~n2.obj" echo   FAILED: %~1\%~2
+copy /y "%RES%\%N1%.compile.txt" "%OUT%\" >nul
+if exist "%RES%\%N1%.txt" copy /y "%RES%\%N1%.txt" "%OUT%\" >nul
+if exist "%RES%\%N1%.rel" copy /y "%RES%\%N1%.rel" "%OUT%\" >nul
 goto :eof
 
@@ -224,9 +244,2 @@
 del /q "%~1" >nul 2>&1
 goto :eof
-
-:bundle
->> "%OUT%\ALL.tmp" echo ##FILE %~nx1
-type %1 >> "%OUT%\ALL.tmp"
-if exist "%OUT%\%~n1.rel" >> "%OUT%\ALL.tmp" echo ##FILE %~n1.rel
-if exist "%OUT%\%~n1.rel" type "%OUT%\%~n1.rel" >> "%OUT%\ALL.tmp"
-goto :eof
```

