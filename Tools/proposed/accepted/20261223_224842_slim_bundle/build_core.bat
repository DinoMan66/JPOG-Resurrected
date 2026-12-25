@echo off
rem ======================================================================
rem  Called by watch.bat:  build_core.bat <project root> <request id>
rem  Compiles the .cpp files in Src\ that changed since the last build (plus every .cpp that
rem  includes a changed header, directly or through other headers) and updates Results\.
rem  A full rebuild (the old behaviour) happens when: Tools\queue\full_rebuild.txt exists, a request
rem  names another compiler, no previous build is recorded, or over 400 files are affected.
rem  A request that names one folder compiles only that folder's changed files.
rem ======================================================================
setlocal enableextensions
set ROOT=%~1
set REQ=%~2
set OUT=%ROOT%\Results
rem optional 3rd word of the request = build only that Src\<Dll> folder
set ONLY=
for /f "tokens=3" %%a in ("%REQ%") do set ONLY=%%a
set WORK=%TEMP%\jpogwork
rem MIRROR = Src as it was when each file was last compiled (xcopy /D against it lists what changed)
set MIRROR=%TEMP%\jpogmirror
set T=%TEMP%\jpogbuild
rem RES = a local copy of every result file: the ALL.txt bundle is built from it on the VM's own disk
set RES=%TEMP%\jpogres

set VCVARS=C:\Program Files\Microsoft Visual Studio\VC98\Bin\VCVARS32.BAT
set ICCDIR=
if exist "C:\ICC501\bin\icl.exe" set ICCDIR=C:\ICC501
if not defined ICCDIR if exist "C:\OpenSourceProjects\ICC501\bin\icl.exe" set ICCDIR=C:\OpenSourceProjects\ICC501
rem optional 4th word of the request = alternative compiler folder (C:\<word>), e.g. ICC60
set ALTICC=
for /f "tokens=4" %%a in ("%REQ%") do set ALTICC=%%a
if defined ALTICC if exist "C:\%ALTICC%\bin\icl.exe" set ICCDIR=C:\%ALTICC%
set FLAGS=-Qvc6 -nologo -Gz -MD -W3 -vmg -vmm -Zi -O2 -D TOSHI_SKU_WINDOWS -D WIN32 -D _WINDOWS -D _UNICODE -D TOSHI_FINAL -D NDEBUG -D USER_JPBUILD

if not exist "%OUT%" mkdir "%OUT%"
if not exist "%T%" mkdir "%T%"
if not exist "%RES%" mkdir "%RES%"

if not defined ICCDIR (
  > "%OUT%\DONE.txt" echo %REQ% ERROR no Intel compiler found
  echo   ERROR: Intel compiler not found
  goto :eof
)
if not exist "%VCVARS%" (
  > "%OUT%\DONE.txt" echo %REQ% ERROR VCVARS32.BAT not found
  echo   ERROR: VC6 not found
  goto :eof
)
call "%ICCDIR%\bin\iccvars.bat" >nul

rem ---- full or incremental?
set FULL=
if exist "%ROOT%\Tools\queue\full_rebuild.txt" set FULL=requested
if exist "%ROOT%\Tools\queue\full_rebuild.txt" del /q "%ROOT%\Tools\queue\full_rebuild.txt" >nul 2>&1
if defined ALTICC set FULL=other compiler
if not exist "%MIRROR%\include" set FULL=first build
if not exist "%WORK%\include" set FULL=first build
if not exist "%OUT%\ALL.txt" set FULL=no previous results
if not exist "%RES%\*.compile.txt" set FULL=first build
rem the anti-cheat's --rebuild must always check a complete fresh build
for /f "tokens=1" %%a in ("%REQ%") do echo %%a| findstr /b /i "anticheat" >nul && set FULL=anti-cheat check

rem optional diagnostic commands from Claude (Tools\queue\cmd.bat), output to Results\cmd.txt
del /q "%OUT%\cmd.txt" >nul 2>&1
if exist "%ROOT%\Tools\queue\cmd.bat" call :runcmd "%ROOT%\Tools\queue\cmd.bat"
rem uniquely named ones too (Tools\queue\cmd_<id>.bat): a re-created cmd.bat can be served stale by the shared folder
for %%c in ("%ROOT%\Tools\queue\cmd_*.bat") do call :runcmd "%%~c"

if not defined FULL call :incremental
if defined FULL call :full

rem variant experiments are one-shot: remove them so the next round starts clean
del /q /s "%ROOT%\Src\Var*.cpp" >nul 2>&1
del /q /s "%ROOT%\Src\Var*.flags" >nul 2>&1
rem one bundle with everything, so a single file can be fetched: built on the VM's own disk from the local copies
rem (reading 1,300+ files across the shared folder one by one took minutes), then copied once
if exist "%T%\ALL.tmp" del /q "%T%\ALL.tmp" >nul 2>&1
rem Tools\bundle.c writes it without the repeated copies of header functions; if that fails, the plain bundle is written
set SLIM=
call :slimbundle
if not defined SLIM call :plainbundle
copy /y "%T%\ALL.tmp" "%OUT%\ALL.txt" >nul
del /q "%T%\ALL.tmp" >nul 2>&1
rem files that did not compile (in this round or an earlier one): their functions are missing from the build
del /q "%OUT%\FAILED.txt" >nul 2>&1
set BADN=0
pushd "%RES%"
for %%r in (*.compile.txt) do call :built "%%~nxr"
popd
if not "%BADN%"=="0" set "MODE=%MODE%; %BADN% FILE(S) DID NOT COMPILE, see Results\FAILED.txt"
rem the line must END with OK (the anti-cheat checks it)
> "%OUT%\DONE.txt" echo %REQ% [%MODE%] OK
goto :eof


rem ======================================================================  did this file give an object?
:built
for /f "tokens=1,2 delims=." %%a in ("%~1") do set "ONE=%%a.%%b"
if exist "%RES%\%ONE%.txt" goto :eof
set /a BADN+=1
>> "%OUT%\FAILED.txt" echo %ONE%
echo   DID NOT COMPILE: %ONE%
goto :eof


rem ======================================================================  the bundle
:slimbundle
if not exist "%ROOT%\Tools\bundle.c" goto :eof
rem compiled every time (under a second), so the program always is the checked source file
del /q "%T%\bundle.exe" "%T%\bundle.obj" >nul 2>&1
copy /y "%ROOT%\Tools\bundle.c" "%T%\bundle.c" >nul
setlocal
set "VC=C:\Program Files\Microsoft Visual Studio"
set "PATH=%VC%\VC98\Bin;%VC%\Common\MSDev98\Bin;%PATH%"
set "INCLUDE=%VC%\VC98\Include;%INCLUDE%"
set "LIB=%VC%\VC98\Lib;%LIB%"
pushd "%T%"
cl /nologo /O2 /ML bundle.c > bundle.log 2>&1
if not exist bundle.exe icl -nologo -O2 -ML bundle.c >> bundle.log 2>&1
popd
endlocal
if not exist "%T%\bundle.exe" (
  copy /y "%T%\bundle.log" "%OUT%\bundle.log" >nul
  echo   bundle.c did not compile ^(Results\bundle.log^) - writing the plain bundle
  goto :eof
)
"%T%\bundle.exe" "%RES%" "%T%\ALL.tmp"
if errorlevel 1 (
  echo   bundle.exe failed - writing the plain bundle
  goto :eof
)
set SLIM=1
goto :eof

:plainbundle
pushd "%RES%"
(for %%f in (*.txt) do (
  echo ##FILE %%f
  type "%%f"
  if exist "%%~nf.rel" echo ##FILE %%~nf.rel
  if exist "%%~nf.rel" type "%%~nf.rel"
)) > "%T%\ALL.tmp"
popd
goto :eof


rem ======================================================================  full rebuild (as before)
:full
echo   FULL rebuild (%FULL%)
set MODE=full (%FULL%)
del /q "%OUT%\*.txt" >nul 2>&1
del /q "%OUT%\*.obj" >nul 2>&1
del /q "%OUT%\*.rel" >nul 2>&1
if exist "%RES%" rd /s /q "%RES%"
mkdir "%RES%"
if exist "%WORK%" rd /s /q "%WORK%"
mkdir "%WORK%"
xcopy /E /I /Y /Q "%ROOT%\Src\*" "%WORK%\" >nul
rem headers belong only in include\ - a stray one next to the .cpp would override it
del /q "%WORK%\*.h" >nul 2>&1
rem a one-folder or other-compiler build does not record a baseline: the next normal round is full again
if defined ONLY if exist "%MIRROR%" rd /s /q "%MIRROR%"
if defined ALTICC if exist "%MIRROR%" rd /s /q "%MIRROR%"
if not defined ONLY if not defined ALTICC (
  if exist "%MIRROR%" rd /s /q "%MIRROR%"
  xcopy /E /I /Y /Q "%ROOT%\Src\*" "%MIRROR%\" >nul
  del /q /s "%MIRROR%\Var*.cpp" >nul 2>&1
  del /q /s "%MIRROR%\Var*.flags" >nul 2>&1
)
rem one folder per DLL: Src\<Dll>\*.cpp  (Src\include is shared). Results\<Dll>.<file>.txt
for /d %%D in ("%WORK%\*") do if /i not "%%~nxD"=="include" call :dir "%%~nxD"
goto :eof

:dir
if defined ONLY if /i not "%~1"=="%ONLY%" goto :eof
pushd "%WORK%\%~1"
for %%f in (*.cpp) do call :one "%~1" "%%f"
popd
goto :eof


rem ======================================================================  incremental build
:incremental
setlocal enabledelayedexpansion
del /q "%T%\*.txt" >nul 2>&1
rem 1. results of sources that no longer exist (deleted files, last round's Var experiments)
for %%r in ("%RES%\*.compile.txt") do call :stale "%%~nxr"
rem 2. what changed since it was last compiled: xcopy /D /L lists files newer than (or missing from) the mirror
echo   looking for changed files
xcopy "%ROOT%\Src" "%MIRROR%" /D /E /L /Y /I 2>nul | findstr /v /c:"File(s)" > "%T%\changed.txt"
for /f "usebackq delims=" %%p in ("%T%\changed.txt") do (
  set "X=%%~xp"
  if /i "!X!"==".cpp" echo %%~fp>>"%T%\cpp.txt"
  if /i "!X!"==".h" echo %%~nxp>>"%T%\hdr.txt"
  if /i "!X!"==".inl" echo %%~nxp>>"%T%\hdr.txt"
  if /i "!X!"==".hpp" echo %%~nxp>>"%T%\hdr.txt"
  if /i "%%~nxp"=="flags.txt" for %%c in ("%%~dpp*.cpp") do echo %%~fc>>"%T%\cpp.txt"
  if /i "!X!"==".flags" echo %%~dpnp>>"%T%\cpp.txt"
)
rem 3. headers that include a changed header (up to 6 levels), then every .cpp that includes any of them.
rem    One findstr per level over the headers and ONE over all .cpp files, each with all names at once
rem    (/G: list; /R because findstr's multi-string literal search can miss matches; "." matching any
rem    character only ever adds files, never loses one).
if exist "%T%\hdr.txt" (
  echo   finding the files that include the changed header^(s^)
  copy /y "%T%\hdr.txt" "%T%\frontier.txt" >nul
  for /l %%i in (1,1,6) do (
    if exist "%T%\frontier.txt" (
      type nul > "%T%\next.txt"
      for /f "delims=" %%f in ('findstr /m /r /i /g:"%T%\frontier.txt" "%ROOT%\Src\include\*.h" 2^>nul') do (
        findstr /x /i /l /c:"%%~nxf" "%T%\hdr.txt" >nul 2>&1 || (echo %%~nxf>>"%T%\hdr.txt"& echo %%~nxf>>"%T%\next.txt")
      )
      del /q "%T%\frontier.txt" >nul 2>&1
      for %%z in ("%T%\next.txt") do if %%~zz GTR 0 move /y "%T%\next.txt" "%T%\frontier.txt" >nul
    )
  )
  for /f "delims=" %%f in ('findstr /s /m /r /i /g:"%T%\hdr.txt" "%ROOT%\Src\*.cpp" 2^>nul') do echo %%~ff>>"%T%\cpp.txt"
)
if not exist "%T%\cpp.txt" type nul > "%T%\cpp.txt"
sort "%T%\cpp.txt" > "%T%\cpp_sorted.txt"
set N=0
set PREV=
for /f "usebackq delims=" %%p in ("%T%\cpp_sorted.txt") do (
  if /i not "%%p"=="!PREV!" if exist "%%p" (echo %%p>>"%T%\todo.txt" & set /a N+=1)
  set "PREV=%%p"
)
if !N! GTR 400 (
  endlocal
  set FULL=over 400 files affected
  goto :eof
)
echo   INCREMENTAL build: !N! file(s) to compile
set "MODE=incremental, !N! file(s)"
rem 4. copy what changed into WORK and MIRROR first (a file edited during the build is newer than its
rem    mirror copy and so is compiled next round), then compile the list
for /f "usebackq delims=" %%p in ("%T%\changed.txt") do (
  set "P=%%p"
  rem the path below Src\ (everything after the first "\Src\")
  set "R=!P:*\Src\=!"
  if exist "%%p" (
    copy /y "%%p" "%WORK%\!R!" >nul 2>&1 || (xcopy "%%p" "%WORK%\!R!*" /Y /Q >nul)
    rem with a one-folder request, only that folder's own files count as built (a changed header is
    rem compiled again by the next all-folder round for the other folders)
    for %%d in ("%%~dpp.") do set "PARENT=%%~nxd"
    set MIR=1
    if defined ONLY if /i not "!PARENT!"=="%ONLY%" set MIR=
    if defined MIR copy /y "%%p" "%MIRROR%\!R!" >nul 2>&1 || (xcopy "%%p" "%MIRROR%\!R!*" /Y /Q >nul)
  )
)
del /q "%WORK%\*.h" >nul 2>&1
del /q /s "%MIRROR%\Var*.cpp" >nul 2>&1
del /q /s "%MIRROR%\Var*.flags" >nul 2>&1
if exist "%T%\todo.txt" for /f "usebackq delims=" %%p in ("%T%\todo.txt") do (
  for %%d in ("%%~dpp.") do set "DLL=%%~nxd"
  set SKIP=
  if /i "!DLL!"=="include" set SKIP=1
  if defined ONLY if /i not "!DLL!"=="%ONLY%" set SKIP=1
  if not defined SKIP (
    pushd "%WORK%\!DLL!"
    call :one "!DLL!" "%%~nxp"
    popd
  )
)
endlocal & set "MODE=%MODE%"
goto :eof

:stale
for /f "tokens=1,2 delims=." %%a in ("%~1") do if not exist "%ROOT%\Src\%%a\%%b.cpp" (
  del /q "%OUT%\%%a.%%b.txt" "%OUT%\%%a.%%b.rel" "%OUT%\%%a.%%b.compile.txt" >nul 2>&1
  del /q "%RES%\%%a.%%b.txt" "%RES%\%%a.%%b.rel" "%RES%\%%a.%%b.compile.txt" >nul 2>&1
  if exist "%MIRROR%\%%a\%%b.cpp" del /q "%MIRROR%\%%a\%%b.cpp" >nul 2>&1
)
goto :eof


rem ======================================================================  one source file
:one
set N1=%~1.%~n2
rem a variant file over 128 KB is refused: it costs minutes per round to compile, dump and bundle
set "NM=%~n2"
set SZ=0
for %%s in ("%~2") do set SZ=%%~zs
if /i "%NM:~0,3%"=="Var" if %SZ% GTR 131072 (
  del /q "%RES%\%N1%.txt" "%RES%\%N1%.rel" "%OUT%\%N1%.txt" "%OUT%\%N1%.rel" >nul 2>&1
  > "%RES%\%N1%.compile.txt" echo REFUSED: %~2 is %SZ% bytes - variant files must stay under 128 KB ^(CLAUDE.md^)
  copy /y "%RES%\%N1%.compile.txt" "%OUT%\" >nul
  echo   REFUSED: %~1\%~2 ^(%SZ% bytes^)
  goto :eof
)
rem extra compiler flags: Src\<Dll>\flags.txt (whole folder) and <file>.cpp.flags (one file)
set XF=
set XF2=
if exist "flags.txt" set /p XF=<"flags.txt"
if exist "%~2.flags" set /p XF2=<"%~2.flags"
echo   compiling %~1\%~2 %XF% %XF2%
rem no stale output may survive a failed compile
del /q "%~n2.obj" "%OUT%\%N1%.txt" "%OUT%\%N1%.rel" "%RES%\%N1%.txt" "%RES%\%N1%.rel" >nul 2>&1
> "%RES%\%N1%.compile.txt" echo extra flags: [%XF% %XF2%]
icl %FLAGS% %XF% %XF2% -I "%WORK%\include" -c "%~2" >> "%RES%\%N1%.compile.txt" 2>&1
if exist "%~n2.obj" dumpbin /disasm "%~n2.obj" > "%RES%\%N1%.txt"
if exist "%~n2.obj" dumpbin /relocations /symbols "%~n2.obj" > "%RES%\%N1%.rel"
if not exist "%~n2.obj" echo   FAILED: %~1\%~2
copy /y "%RES%\%N1%.compile.txt" "%OUT%\" >nul
if exist "%RES%\%N1%.txt" copy /y "%RES%\%N1%.txt" "%OUT%\" >nul
if exist "%RES%\%N1%.rel" copy /y "%RES%\%N1%.rel" "%OUT%\" >nul
goto :eof

:runcmd
rem anti-cheat: a command file could replace the compiler, so only run them when the user allows it
if not exist "C:\anticheat_allow_cmd.txt" (
  >> "%OUT%\cmd.txt" echo REFUSED %~nx1 - commands are disabled by the anti-cheat. To allow them, create C:\anticheat_allow_cmd.txt INSIDE the VM yourself.
  del /q "%~1" >nul 2>&1
  goto :eof
)
call "%~1" >> "%OUT%\cmd.txt" 2>&1
del /q "%~1" >nul 2>&1
goto :eof
