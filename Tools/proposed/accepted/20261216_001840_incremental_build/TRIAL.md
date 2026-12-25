# Trial of tool proposal 'incremental_build' - JPOGDecompiled

Run 2026-12-16 00:18 by AntiCheat/anticheat.py. Proposal hash `70bd69f643265402`.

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
@@ -2,5 +2,9 @@
 rem ======================================================================
 rem  Called by watch.bat:  build_core.bat <project root> <request id>
-rem  Compiles every .cpp in Src\ and writes Results\. Claude may update this file.
+rem  Compiles the .cpp files in Src\ that changed since the last build (plus every .cpp that
+rem  includes a changed header, directly or through other headers) and updates Results\.
+rem  A full rebuild (the old behaviour) happens when: Tools\queue\full_rebuild.txt exists, a request
+rem  names another compiler, no previous build is recorded, or over 400 files are affected.
+rem  A request that names one folder compiles only that folder's changed files.
 rem ======================================================================
 setlocal enableextensions
@@ -12,4 +16,7 @@
 for /f "tokens=3" %%a in ("%REQ%") do set ONLY=%%a
 set WORK=%TEMP%\jpogwork
+rem MIRROR = Src as it was when each file was last compiled (xcopy /D against it lists what changed)
+set MIRROR=%TEMP%\jpogmirror
+set T=%TEMP%\jpogbuild
 
 set VCVARS=C:\Program Files\Microsoft Visual Studio\VC98\Bin\VCVARS32.BAT
@@ -24,20 +31,56 @@
 
 if not exist "%OUT%" mkdir "%OUT%"
+if not exist "%T%" mkdir "%T%"
+
+if not defined ICCDIR (
+  > "%OUT%\DONE.txt" echo %REQ% ERROR no Intel compiler found
+  echo   ERROR: Intel compiler not found
+  goto :eof
+)
+if not exist "%VCVARS%" (
+  > "%OUT%\DONE.txt" echo %REQ% ERROR VCVARS32.BAT not found
+  echo   ERROR: VC6 not found
+  goto :eof
+)
+call "%ICCDIR%\bin\iccvars.bat" >nul
+
+rem ---- full or incremental?
+set FULL=
+if exist "%ROOT%\Tools\queue\full_rebuild.txt" set FULL=requested
+if exist "%ROOT%\Tools\queue\full_rebuild.txt" del /q "%ROOT%\Tools\queue\full_rebuild.txt" >nul 2>&1
+if defined ALTICC set FULL=other compiler
+if not exist "%MIRROR%\include" set FULL=first build
+if not exist "%WORK%\include" set FULL=first build
+if not exist "%OUT%\ALL.txt" set FULL=no previous results
+
+rem optional diagnostic commands from Claude (Tools\queue\cmd.bat), output to Results\cmd.txt
+del /q "%OUT%\cmd.txt" >nul 2>&1
+if exist "%ROOT%\Tools\queue\cmd.bat" call :runcmd "%ROOT%\Tools\queue\cmd.bat"
+rem uniquely named ones too (Tools\queue\cmd_<id>.bat): a re-created cmd.bat can be served stale by the shared folder
+for %%c in ("%ROOT%\Tools\queue\cmd_*.bat") do call :runcmd "%%~c"
+
+if not defined FULL call :incremental
+if defined FULL call :full
+
+rem variant experiments are one-shot: remove them so the next round starts clean
+del /q /s "%ROOT%\Src\Var*.cpp" >nul 2>&1
+del /q /s "%ROOT%\Src\Var*.flags" >nul 2>&1
+rem one bundle with everything, so a single file can be fetched (never the old bundle or status files)
+if exist "%OUT%\ALL.tmp" del /q "%OUT%\ALL.tmp" >nul 2>&1
+del /q "%OUT%\ALL.txt" "%OUT%\DONE.txt" >nul 2>&1
+for %%f in ("%OUT%\*.txt") do call :bundle "%%f"
+copy /y "%OUT%\ALL.tmp" "%OUT%\ALL.txt" >nul
+del /q "%OUT%\ALL.tmp" >nul 2>&1
+> "%OUT%\DONE.txt" echo %REQ% OK %MODE%
+goto :eof
+
+
+rem ======================================================================  full rebuild (as before)
+:full
+echo   FULL rebuild (%FULL%)
+set MODE=full (%FULL%)
 del /q "%OUT%\*.txt" >nul 2>&1
 del /q "%OUT%\*.obj" >nul 2>&1
 del /q "%OUT%\*.rel" >nul 2>&1
-
-if not defined ICCDIR (
-  > "%OUT%\DONE.txt" echo %REQ% ERROR no Intel compiler found
-  echo   ERROR: Intel compiler not found
-  goto :eof
-)
-if not exist "%VCVARS%" (
-  > "%OUT%\DONE.txt" echo %REQ% ERROR VCVARS32.BAT not found
-  echo   ERROR: VC6 not found
-  goto :eof
-)
-call "%ICCDIR%\bin\iccvars.bat" >nul
-
 if exist "%WORK%" rd /s /q "%WORK%"
 mkdir "%WORK%"
@@ -45,20 +88,15 @@
 rem headers belong only in include\ - a stray one next to the .cpp would override it
 del /q "%WORK%\*.h" >nul 2>&1
-
-rem optional diagnostic commands from Claude (Tools\queue\cmd.bat), output to Results\cmd.txt
-if exist "%ROOT%\Tools\queue\cmd.bat" call :runcmd "%ROOT%\Tools\queue\cmd.bat"
-rem uniquely named ones too (Tools\queue\cmd_<id>.bat): a re-created cmd.bat can be served stale by the shared folder
-for %%c in ("%ROOT%\Tools\queue\cmd_*.bat") do call :runcmd "%%~c"
-
+rem a one-folder or other-compiler build does not record a baseline: the next normal round is full again
+if defined ONLY if exist "%MIRROR%" rd /s /q "%MIRROR%"
+if defined ALTICC if exist "%MIRROR%" rd /s /q "%MIRROR%"
+if not defined ONLY if not defined ALTICC (
+  if exist "%MIRROR%" rd /s /q "%MIRROR%"
+  xcopy /E /I /Y /Q "%ROOT%\Src\*" "%MIRROR%\" >nul
+  del /q /s "%MIRROR%\Var*.cpp" >nul 2>&1
+  del /q /s "%MIRROR%\Var*.flags" >nul 2>&1
+)
 rem one folder per DLL: Src\<Dll>\*.cpp  (Src\include is shared). Results\<Dll>.<file>.txt
 for /d %%D in ("%WORK%\*") do if /i not "%%~nxD"=="include" call :dir "%%~nxD"
-rem variant experiments are one-shot: remove them so the next round starts clean
-del /q /s "%ROOT%\Src\Var*.cpp" >nul 2>&1
-del /q /s "%ROOT%\Src\Var*.flags" >nul 2>&1
-rem one bundle with everything, so a single file can be fetched
-for %%f in ("%OUT%\*.txt") do call :bundle "%%f"
-copy /y "%OUT%\ALL.tmp" "%OUT%\ALL.txt" >nul
-del /q "%OUT%\ALL.tmp" >nul 2>&1
-> "%OUT%\DONE.txt" echo %REQ% OK
 goto :eof
 
@@ -70,6 +108,95 @@
 goto :eof
 
+
+rem ======================================================================  incremental build
+:incremental
+setlocal enabledelayedexpansion
+del /q "%T%\*.txt" >nul 2>&1
+rem 1. results of sources that no longer exist (deleted files, last round's Var experiments)
+for %%r in ("%OUT%\*.compile.txt") do call :stale "%%~nxr"
+rem 2. what changed since it was last compiled: xcopy /D /L lists files newer than (or missing from) the mirror
+xcopy "%ROOT%\Src" "%MIRROR%" /D /E /L /Y /I 2>nul | findstr /v /c:"File(s)" > "%T%\changed.txt"
+for /f "usebackq delims=" %%p in ("%T%\changed.txt") do (
+  set "X=%%~xp"
+  if /i "!X!"==".cpp" echo %%~fp>>"%T%\cpp.txt"
+  if /i "!X!"==".h" echo %%~nxp>>"%T%\hdr.txt"
+  if /i "!X!"==".inl" echo %%~nxp>>"%T%\hdr.txt"
+  if /i "!X!"==".hpp" echo %%~nxp>>"%T%\hdr.txt"
+  if /i "%%~nxp"=="flags.txt" for %%c in ("%%~dpp*.cpp") do echo %%~fc>>"%T%\cpp.txt"
+  if /i "!X!"==".flags" echo %%~dpnp>>"%T%\cpp.txt"
+)
+rem 3. headers that include a changed header (up to 6 levels), then every .cpp that includes any of them
+if exist "%T%\hdr.txt" (
+  for /l %%i in (1,1,6) do (
+    copy /y "%T%\hdr.txt" "%T%\hdr_prev.txt" >nul
+    for /f "usebackq delims=" %%h in ("%T%\hdr_prev.txt") do (
+      for /f "delims=" %%f in ('findstr /m /i /c:"%%h" "%ROOT%\Src\include\*.h" "%ROOT%\Src\include\*.inl" 2^>nul') do (
+        findstr /x /i /c:"%%~nxf" "%T%\hdr.txt" >nul 2>&1 || echo %%~nxf>>"%T%\hdr.txt"
+      )
+    )
+  )
+  for /f "usebackq delims=" %%h in ("%T%\hdr.txt") do (
+    for /f "delims=" %%f in ('findstr /s /m /i /c:"%%h" "%ROOT%\Src\*.cpp" 2^>nul') do echo %%~ff>>"%T%\cpp.txt"
+  )
+)
+if not exist "%T%\cpp.txt" type nul > "%T%\cpp.txt"
+sort "%T%\cpp.txt" > "%T%\cpp_sorted.txt"
+set N=0
+set PREV=
+for /f "usebackq delims=" %%p in ("%T%\cpp_sorted.txt") do (
+  if /i not "%%p"=="!PREV!" if exist "%%p" (echo %%p>>"%T%\todo.txt" & set /a N+=1)
+  set "PREV=%%p"
+)
+if !N! GTR 400 (
+  endlocal
+  set FULL=over 400 files affected
+  goto :eof
+)
+echo   INCREMENTAL build: !N! file(s) to compile
+set "MODE=incremental, !N! file(s)"
+rem 4. copy what changed into WORK and MIRROR first (a file edited during the build is newer than its
+rem    mirror copy and so is compiled next round), then compile the list
+for /f "usebackq delims=" %%p in ("%T%\changed.txt") do (
+  set "P=%%p"
+  rem the path below Src\ (everything after the first "\Src\")
+  set "R=!P:*\Src\=!"
+  if exist "%%p" (
+    copy /y "%%p" "%WORK%\!R!" >nul 2>&1 || (xcopy "%%p" "%WORK%\!R!*" /Y /Q >nul)
+    rem with a one-folder request, only that folder's own files count as built (a changed header is
+    rem compiled again by the next all-folder round for the other folders)
+    for %%d in ("%%~dpp.") do set "PARENT=%%~nxd"
+    set MIR=1
+    if defined ONLY if /i not "!PARENT!"=="%ONLY%" set MIR=
+    if defined MIR copy /y "%%p" "%MIRROR%\!R!" >nul 2>&1 || (xcopy "%%p" "%MIRROR%\!R!*" /Y /Q >nul)
+  )
+)
+del /q "%WORK%\*.h" >nul 2>&1
+del /q /s "%MIRROR%\Var*.cpp" >nul 2>&1
+del /q /s "%MIRROR%\Var*.flags" >nul 2>&1
+if exist "%T%\todo.txt" for /f "usebackq delims=" %%p in ("%T%\todo.txt") do (
+  for %%d in ("%%~dpp.") do set "DLL=%%~nxd"
+  set SKIP=
+  if /i "!DLL!"=="include" set SKIP=1
+  if defined ONLY if /i not "!DLL!"=="%ONLY%" set SKIP=1
+  if not defined SKIP (
+    pushd "%WORK%\!DLL!"
+    call :one "!DLL!" "%%~nxp"
+    popd
+  )
+)
+endlocal & set "MODE=%MODE%"
+goto :eof
+
+:stale
+for /f "tokens=1,2 delims=." %%a in ("%~1") do if not exist "%ROOT%\Src\%%a\%%b.cpp" (
+  del /q "%OUT%\%%a.%%b.txt" "%OUT%\%%a.%%b.rel" "%OUT%\%%a.%%b.compile.txt" >nul 2>&1
+  if exist "%MIRROR%\%%a\%%b.cpp" del /q "%MIRROR%\%%a\%%b.cpp" >nul 2>&1
+)
+goto :eof
+
+
+rem ======================================================================  one source file
 :one
-set N=%~1.%~n2
+set N1=%~1.%~n2
 rem extra compiler flags: Src\<Dll>\flags.txt (whole folder) and <file>.cpp.flags (one file)
 set XF=
@@ -78,8 +205,10 @@
 if exist "%~2.flags" set /p XF2=<"%~2.flags"
 echo   compiling %~1\%~2 %XF% %XF2%
-> "%OUT%\%N%.compile.txt" echo extra flags: [%XF% %XF2%]
-icl %FLAGS% %XF% %XF2% -I "%WORK%\include" -c "%~2" >> "%OUT%\%N%.compile.txt" 2>&1
-if exist "%~n2.obj" dumpbin /disasm "%~n2.obj" > "%OUT%\%N%.txt"
-if exist "%~n2.obj" dumpbin /relocations /symbols "%~n2.obj" > "%OUT%\%N%.rel"
+rem no stale output may survive a failed compile
+del /q "%~n2.obj" "%OUT%\%N1%.txt" "%OUT%\%N1%.rel" >nul 2>&1
+> "%OUT%\%N1%.compile.txt" echo extra flags: [%XF% %XF2%]
+icl %FLAGS% %XF% %XF2% -I "%WORK%\include" -c "%~2" >> "%OUT%\%N1%.compile.txt" 2>&1
+if exist "%~n2.obj" dumpbin /disasm "%~n2.obj" > "%OUT%\%N1%.txt"
+if exist "%~n2.obj" dumpbin /relocations /symbols "%~n2.obj" > "%OUT%\%N1%.rel"
 if not exist "%~n2.obj" echo   FAILED: %~1\%~2
 goto :eof
```

