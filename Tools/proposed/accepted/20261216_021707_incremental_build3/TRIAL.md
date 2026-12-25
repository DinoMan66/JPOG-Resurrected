# Trial of tool proposal 'incremental_build3' - JPOGDecompiled

Run 2026-12-16 02:16 by AntiCheat/anticheat.py. Proposal hash `73d5a1f8e5a91a3c`.

**Result: NEUTRAL - no function changes verdict**

- functions verified: 12717 rows with the current tools (11525 MATCH), 12717 with the proposed tools (11525 MATCH)
- newly accepted (MISMATCH -> MATCH): **0**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 0
- not tested here (build scripts): build_core.bat

## Diff

```diff
--- Tools/build_core.bat (current)
+++ Tools/build_core.bat (proposed)
@@ -132,4 +132,5 @@
 for %%r in ("%RES%\*.compile.txt") do call :stale "%%~nxr"
 rem 2. what changed since it was last compiled: xcopy /D /L lists files newer than (or missing from) the mirror
+echo   looking for changed files
 xcopy "%ROOT%\Src" "%MIRROR%" /D /E /L /Y /I 2>nul | findstr /v /c:"File(s)" > "%T%\changed.txt"
 for /f "usebackq delims=" %%p in ("%T%\changed.txt") do (
@@ -142,17 +143,22 @@
   if /i "!X!"==".flags" echo %%~dpnp>>"%T%\cpp.txt"
 )
-rem 3. headers that include a changed header (up to 6 levels), then every .cpp that includes any of them
+rem 3. headers that include a changed header (up to 6 levels), then every .cpp that includes any of them.
+rem    One findstr per level over the headers and ONE over all .cpp files, each with all names at once
+rem    (/G: list; /R because findstr's multi-string literal search can miss matches; "." matching any
+rem    character only ever adds files, never loses one).
 if exist "%T%\hdr.txt" (
+  echo   finding the files that include the changed header^(s^)
+  copy /y "%T%\hdr.txt" "%T%\frontier.txt" >nul
   for /l %%i in (1,1,6) do (
-    copy /y "%T%\hdr.txt" "%T%\hdr_prev.txt" >nul
-    for /f "usebackq delims=" %%h in ("%T%\hdr_prev.txt") do (
-      for /f "delims=" %%f in ('findstr /m /i /c:"%%h" "%ROOT%\Src\include\*.h" "%ROOT%\Src\include\*.inl" 2^>nul') do (
-        findstr /x /i /c:"%%~nxf" "%T%\hdr.txt" >nul 2>&1 || echo %%~nxf>>"%T%\hdr.txt"
+    if exist "%T%\frontier.txt" (
+      type nul > "%T%\next.txt"
+      for /f "delims=" %%f in ('findstr /m /r /i /g:"%T%\frontier.txt" "%ROOT%\Src\include\*.h" 2^>nul') do (
+        findstr /x /i /l /c:"%%~nxf" "%T%\hdr.txt" >nul 2>&1 || (echo %%~nxf>>"%T%\hdr.txt"& echo %%~nxf>>"%T%\next.txt")
       )
+      del /q "%T%\frontier.txt" >nul 2>&1
+      for %%z in ("%T%\next.txt") do if %%~zz GTR 0 move /y "%T%\next.txt" "%T%\frontier.txt" >nul
     )
   )
-  for /f "usebackq delims=" %%h in ("%T%\hdr.txt") do (
-    for /f "delims=" %%f in ('findstr /s /m /i /c:"%%h" "%ROOT%\Src\*.cpp" 2^>nul') do echo %%~ff>>"%T%\cpp.txt"
-  )
+  for /f "delims=" %%f in ('findstr /s /m /r /i /g:"%T%\hdr.txt" "%ROOT%\Src\*.cpp" 2^>nul') do echo %%~ff>>"%T%\cpp.txt"
 )
 if not exist "%T%\cpp.txt" type nul > "%T%\cpp.txt"
```

