# Trial of tool proposal 'slim_bundle' - JPOGDecompiled

Run 2026-12-23 22:48 by AntiCheat/anticheat.py. Proposal hash `a22184593b0cb6ff`.

**Result: NEUTRAL - no function changes verdict**

- functions verified: 16405 rows with the current tools (15273 MATCH), 16405 with the proposed tools (15273 MATCH)
- newly accepted (MISMATCH -> MATCH): **0**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 0
- not tested here (build scripts): build_core.bat, bundle.c

## Diff

```diff
--- Tools/build_core.bat (current)
+++ Tools/build_core.bat (proposed)
@@ -75,4 +75,62 @@
 rem (reading 1,300+ files across the shared folder one by one took minutes), then copied once
 if exist "%T%\ALL.tmp" del /q "%T%\ALL.tmp" >nul 2>&1
+rem Tools\bundle.c writes it without the repeated copies of header functions; if that fails, the plain bundle is written
+set SLIM=
+call :slimbundle
+if not defined SLIM call :plainbundle
+copy /y "%T%\ALL.tmp" "%OUT%\ALL.txt" >nul
+del /q "%T%\ALL.tmp" >nul 2>&1
+rem files that did not compile (in this round or an earlier one): their functions are missing from the build
+del /q "%OUT%\FAILED.txt" >nul 2>&1
+set BADN=0
+pushd "%RES%"
+for %%r in (*.compile.txt) do call :built "%%~nxr"
+popd
+if not "%BADN%"=="0" set "MODE=%MODE%; %BADN% FILE(S) DID NOT COMPILE, see Results\FAILED.txt"
+rem the line must END with OK (the anti-cheat checks it)
+> "%OUT%\DONE.txt" echo %REQ% [%MODE%] OK
+goto :eof
+
+
+rem ======================================================================  did this file give an object?
+:built
+for /f "tokens=1,2 delims=." %%a in ("%~1") do set "ONE=%%a.%%b"
+if exist "%RES%\%ONE%.txt" goto :eof
+set /a BADN+=1
+>> "%OUT%\FAILED.txt" echo %ONE%
+echo   DID NOT COMPILE: %ONE%
+goto :eof
+
+
+rem ======================================================================  the bundle
+:slimbundle
+if not exist "%ROOT%\Tools\bundle.c" goto :eof
+rem compiled every time (under a second), so the program always is the checked source file
+del /q "%T%\bundle.exe" "%T%\bundle.obj" >nul 2>&1
+copy /y "%ROOT%\Tools\bundle.c" "%T%\bundle.c" >nul
+setlocal
+set "VC=C:\Program Files\Microsoft Visual Studio"
+set "PATH=%VC%\VC98\Bin;%VC%\Common\MSDev98\Bin;%PATH%"
+set "INCLUDE=%VC%\VC98\Include;%INCLUDE%"
+set "LIB=%VC%\VC98\Lib;%LIB%"
+pushd "%T%"
+cl /nologo /O2 /ML bundle.c > bundle.log 2>&1
+if not exist bundle.exe icl -nologo -O2 -ML bundle.c >> bundle.log 2>&1
+popd
+endlocal
+if not exist "%T%\bundle.exe" (
+  copy /y "%T%\bundle.log" "%OUT%\bundle.log" >nul
+  echo   bundle.c did not compile ^(Results\bundle.log^) - writing the plain bundle
+  goto :eof
+)
+"%T%\bundle.exe" "%RES%" "%T%\ALL.tmp"
+if errorlevel 1 (
+  echo   bundle.exe failed - writing the plain bundle
+  goto :eof
+)
+set SLIM=1
+goto :eof
+
+:plainbundle
 pushd "%RES%"
 (for %%f in (*.txt) do (
@@ -83,8 +141,4 @@
 )) > "%T%\ALL.tmp"
 popd
-copy /y "%T%\ALL.tmp" "%OUT%\ALL.txt" >nul
-del /q "%T%\ALL.tmp" >nul 2>&1
-rem the line must END with OK (the anti-cheat checks it)
-> "%OUT%\DONE.txt" echo %REQ% [%MODE%] OK
 goto :eof
 
+++ NEW FILE Tools/bundle.c (290 lines) - becomes a protected tool
+/* bundle.c - writes Results\ALL.txt without the repetitions. Protected tool, compiled by build_core.bat in the VM.
+
+   usage: bundle <folder with the result files> <ALL.txt to write>
+
+   A header function that is inline and exported is compiled into every object that includes the header, so the plain
+   bundle held hundreds of copies of it. This program leaves out
+     - a function whose name, machine code listing AND relocations are identical to one already written for the same
+       game file (the first copy stays); a copy that differs in any byte is kept;
+     - lines of NAME.rel that no tool reads (data sections, line numbers, undefined symbols, readable forms of names).
+   Everything else is written as it is. The separate files in Results\ stay complete.
+   Any problem -> exit code 1, and build_core.bat writes the plain bundle instead.
+   C89, for Visual C++ 6 / Intel C++ 5. */
+#include <stdio.h>
+#include <stdlib.h>
+#include <string.h>
+#include <io.h>
+
+typedef unsigned int u32;
+typedef struct { char* text; int len; int sect; int dup; } Func;            /* one function of the listing */
+typedef struct { char* name; int nlen; int sect; char* val; } Sym;          /* one function symbol of the .rel */
+typedef struct { char* line; int len; int sect; } Rel;                      /* one relocation */
+typedef struct { u32 a, b, c; } Key;
+
+static void die(const char* what, const char* arg) { fprintf(stderr, "bundle: %s %s\n", what, arg); exit(1); }
+
+static void* grow(void* p, int count, int* cap, int size)
+{
+    if (count < *cap) return p;
+    *cap = *cap ? *cap * 2 : 1024;
+    p = realloc(p, (size_t)*cap * size);
+    if (!p) die("out of memory", "");
+    return p;
+}
+
+static char* load(const char* path, int* len)
+{
+    FILE* f = fopen(path, "rb"); char* p; long n;
+    if (!f) return 0;
+    fseek(f, 0, SEEK_END); n = ftell(f); fseek(f, 0, SEEK_SET);
+    p = (char*)malloc(n + 2);
+    if (!p) die("out of memory for", path);
+    if ((long)fread(p, 1, n, f) != n) die("cannot read", path);
+    fclose(f);
+    if (n && p[n - 1] != '\n') p[n++] = '\n';
+    p[n] = 0; *len = (int)n;
+    return p;
+}
+
+/* ---- set of what was already written (three independent 32-bit hashes) */
+static Key* table; static u32 tableSize, tableCount;
+static void mix(Key* k, const char* p, int n)
+{
+    u32 a = k->a, b = k->b, c = k->c; int i;
+    for (i = 0; i < n; i++)
+    {
+        unsigned char ch = (unsigned char)p[i];
+        a = (a ^ ch) * 16777619u; b = b * 31u + ch + 7u; c = (c << 5 | c >> 27) ^ (ch * 2654435761u);
+    }
+    k->a = a; k->b = b; k->c = c;
+}
+static int seen(Key k)                                                       /* 1 = was there; adds it otherwise */
+{
+    u32 i;
+    if (!(k.a | k.b | k.c)) k.a = 1;
+    if ((tableCount + 1) * 2 > tableSize)
+    {
+        Key* old = table; u32 n = tableSize, j;
+        tableSize = n ? n * 2 : 65536u;
+        table = (Key*)calloc(tableSize, sizeof(Key));
+        if (!table) die("out of memory", "");
+        for (j = 0; j < n; j++) if (old[j].a | old[j].b | old[j].c)
+        {
+            for (i = old[j].a & (tableSize - 1); table[i].a | table[i].b | table[i].c; i = (i + 1) & (tableSize - 1)) ;
+            table[i] = old[j];
+        }
+        free(old);
+    }
+    for (i = k.a & (tableSize - 1); table[i].a | table[i].b | table[i].c; i = (i + 1) & (tableSize - 1))
+        if (table[i].a == k.a && table[i].b == k.b && table[i].c == k.c) return 1;
+    table[i] = k; tableCount++;
+    return 0;
+}
+
+static int isSpace(char c) { return c == ' ' || c == '\t' || c == '\r'; }
+static char* lineEnd(char* p) { while (*p != '\n') p++; return p; }
+static int field(char** pp, char* end, char** out)                           /* next word of a line, its length */
+{
+    char* p = *pp;
+    while (p < end && isSpace(*p)) p++;
+    *out = p;
+    while (p < end && !isSpace(*p)) p++;
+    *pp = p;
+    return (int)(p - *out);
+}
+static int is(const char* p, int n, const char* word) { return n == (int)strlen(word) && !memcmp(p, word, n); }
+static int isHex(const char* p, int n)
+{
+    int i;
+    for (i = 0; i < n; i++) if (!((p[i] >= '0' && p[i] <= '9') || (p[i] >= 'A' && p[i] <= 'F'))) return 0;
+    return n > 0;
+}
+
+static Func* funcs; static int nf, cf;
+static Sym* syms;   static int ns, cs;
+static Rel* rels;   static int nr, cr;
+static char** sectName; static int* sectLen; static int nSectName, cSectName, cSectLen;
+
+/* the function names of the listing (a line that starts in column 1 and ends with ':') */
+static int nameLen(const char* line, int len)
+{
+    int n = 0;
+    while (len && isSpace(line[len - 1])) len--;
+    if (!len || isSpace(line[0]) || line[len - 1] != ':') return 0;
+    while (n < len && line[n] != ' ') n++;
+    if (n == len) return n - 1;                                              /* "name:" */
+    if (line[n + 1] == '(' && line[len - 2] == ')') return n;                /* "name (readable form):" */
+    return 0;
+}
+
+static void copyFile(FILE* out, const char* name, const char* text, int len)
+{
+    fprintf(out, "##FILE %s\r\n", name);
+    fwrite(text, 1, len, out);
+}
+
+static void object(FILE* out, const char* base, char* txt, int txtLen, char* rel)
+{
+    char *p, *e, *q, *w, *w2, *w3; int i, j, n, n2, n3, cur, head = txtLen;
+    char game[64];
+    nf = ns = nr = nSectName = 0;
+    for (i = 0; base[i] && base[i] != '.' && i < 63; i++) game[i] = base[i];
+    game[i] = 0;
+
+    /* the listing: split at the function names, stop at the summary */
+    for (p = txt; *p; p = e + 1)
+    {
+        e = lineEnd(p);
+        if (!strncmp(p, "  Summary", 9)) { if (nf) funcs[nf - 1].len = (int)(p - funcs[nf - 1].text); break; }
+        if (nameLen(p, (int)(e - p)) && strncmp(p, "Dump of", 7))
+        {
+            if (nf) funcs[nf - 1].len = (int)(p - funcs[nf - 1].text); else head = (int)(p - txt);
+            funcs = (Func*)grow(funcs, nf, &cf, sizeof(Func));
+            funcs[nf].text = p; funcs[nf].len = (int)(txt + txtLen - p); funcs[nf].sect = -1; funcs[nf].dup = 0; nf++;
+        }
+    }
+    if (!nf) head = txtLen;
+
+    /* the relocations and the function symbols */
+    cur = -1;
+    for (p = rel; *p; p = e + 1)
+    {
+        e = lineEnd(p); q = p;
+        n = field(&q, e, &w);
+        if (is(w, n, "RELOCATIONS")) { n2 = field(&q, e, &w2); cur = n2 > 1 ? (int)strtol(w2 + 1, 0, 16) : -1; continue; }
+        n2 = field(&q, e, &w2);
+        if (n == 8 && isHex(w, n) && (is(w2, n2, "DIR32") || is(w2, n2, "REL32") || is(w2, n2, "DIR32NB") || is(w2, n2, "SECREL") || is(w2, n2, "SECTION")))
+        {
+            if (cur < 0) continue;
+            field(&q, e, &w3); field(&q, e, &w3); n3 = field(&q, e, &w3);    /* addend, index, name */
+            rels = (Rel*)grow(rels, nr, &cr, sizeof(Rel));
+            rels[nr].line = p; rels[nr].len = (int)(w3 + n3 - p); rels[nr].sect = cur; nr++;
+            continue;
+        }
+        if (n >= 3 && isHex(w, n) && n2 == 8 && isHex(w2, n2))
+        {
+            char* val = w2;
+            n3 = field(&q, e, &w3);
+            if (n3 < 5 || strncmp(w3, "SECT", 4)) continue;
+            i = (int)strtol(w3 + 4, 0, 16);
+            field(&q, e, &w);                                                /* notype */
+            n = field(&q, e, &w);
+            if (is(w, n, "()"))
+            {
+                n = field(&q, e, &w); n2 = field(&q, e, &w2); n3 = field(&q, e, &w3);
+                if ((is(w, n, "External") || is(w, n, "Static")) && is(w2, n2, "|") && n3)
+                {
+                    syms = (Sym*)grow(syms, ns, &cs, sizeof(Sym));
+                    syms[ns].name = w3; syms[ns].nlen = n3; syms[ns].sect = i; syms[ns].val = val; ns++;
+                }
+            }
+            else if (is(w, n, "Static"))                                     /* a section: the anti-cheat checks the names */
+            {
+                char* nl = e + 1; char* ne; int k;
+                n2 = field(&q, e, &w2); n3 = field(&q, e, &w3);
+                if (!is(w2, n2, "|") || !n3 || !*nl) continue;
+                ne = lineEnd(nl); q = nl; k = field(&q, ne, &w);
+                if (!is(w, k, "Section")) continue;
+                for (j = 0; j < nSectName; j++) if (sectLen[j] == n3 && !memcmp(sectName[j], w3, n3)) break;
+                if (j == nSectName)
+                {
+                    sectName = (char**)grow(sectName, nSectName, &cSectName, sizeof(char*));
+                    sectLen = (int*)grow(sectLen, nSectName, &cSectLen, sizeof(int));
+                    sectName[nSectName] = w3; sectLen[nSectName++] = n3;
+                }
+            }
+        }
+    }
+
+    /* which functions were written before? Only a function that is alone in its section can be left out. */
+    for (i = 0; i < nf; i++)
+    {
+        int k = nameLen(funcs[i].text, (int)(lineEnd(funcs[i].text) - funcs[i].text)), hits = 0, owners = 0, sameName = 0;
+        Key key;
+        for (j = 0; j < ns; j++) if (syms[j].nlen == k && !memcmp(syms[j].name, funcs[i].text, k)) { funcs[i].sect = syms[j].sect; hits++; }
+        if (hits != 1) { funcs[i].sect = -1; continue; }
+        for (j = 0; j < ns; j++) if (syms[j].sect == funcs[i].sect) owners++;
+        for (j = 0; j < nf; j++) if (nameLen(funcs[j].text, (int)(lineEnd(funcs[j].text) - funcs[j].text)) == k && !memcmp(funcs[j].text, funcs[i].text, k)) sameName++;
+        if (owners != 1 || sameName != 1) { funcs[i].sect = -1; continue; }
+        /* labels printed inside a function split it in the listing: then the rest cannot be compared, keep it */
+        if (i + 1 < nf && funcs[i + 1].text[0] == '$') { funcs[i].sect = -1; continue; }
+        key.a = 2166136261u; key.b = 1; key.c = 0x9E3779B9u;
+        mix(&key, game, (int)strlen(game) + 1);
+        mix(&key, funcs[i].text, funcs[i].len);
+        for (j = 0; j < nr; j++) if (rels[j].sect == funcs[i].sect)
+        {
+            char* a[5]; int l[5], m;                                         /* without the symbol index: it differs per file */
+            q = rels[j].line; e = q + rels[j].len;
+            for (m = 0; m < 5; m++) l[m] = field(&q, e, &a[m]);
+            for (m = 0; m < 5; m++) if (m != 3) { mix(&key, a[m], l[m]); mix(&key, "|", 1); }
+        }
+        funcs[i].dup = seen(key);
+    }
+
+    fprintf(out, "##FILE %s.txt\r\n", base);
+    fwrite(txt, 1, head, out);
+    for (i = 0; i < nf; i++) if (!funcs[i].dup) fwrite(funcs[i].text, 1, funcs[i].len, out);
+
+    fprintf(out, "##FILE %s.rel\r\n", base);
+    cur = -1;
+    for (j = 0; j < nr; j++)
+    {
+        int keep = 0, has = 0;
+        for (i = 0; i < ns && !has; i++) if (syms[i].sect == rels[j].sect) has = 1;
+        if (!has) continue;                                                  /* a data section: no function to check */
+        keep = 1;
+        for (i = 0; i < nf; i++) if (funcs[i].dup && funcs[i].sect == rels[j].sect) { keep = 0; break; }
+        if (!keep) { while (j + 1 < nr && rels[j + 1].sect == rels[j].sect) j++; continue; }
+        if (rels[j].sect != cur) { cur = rels[j].sect; fprintf(out, "RELOCATIONS #%X\r\n", cur); }
+        fwrite(rels[j].line, 1, rels[j].len, out); fputs("\r\n", out);
+    }
+    fputs("COFF SYMBOL TABLE\r\n", out);
+    for (j = 0; j < nSectName; j++) fprintf(out, "000 00000000 SECT1  notype       Static       | %.*s\r\n    Section length    0\r\n", sectLen[j], sectName[j]);
+    for (j = 0; j < ns; j++)
+    {
+        int gone = 0;
+        for (i = 0; i < nf; i++) if (funcs[i].dup && funcs[i].sect == syms[j].sect) { gone = 1; break; }
+        if (!gone) fprintf(out, "000 %.8s SECT%X  notype ()    External     | %.*s\r\n", syms[j].val, syms[j].sect, syms[j].nlen, syms[j].name);
+    }
+}
+
+static int cmp(const void* a, const void* b) { return strcmp(*(char**)a, *(char**)b); }
+
+int main(int argc, char** argv)
+{
+    char** names = 0; int n = 0, cap = 0, i, len, rl; long h;
+    char path[600], pattern[600]; struct _finddata_t fd; FILE* out;
+    if (argc != 3 || strlen(argv[1]) > 250) die("usage: bundle <folder> <ALL.txt>", "");
+    sprintf(pattern, "%s\\*.txt", argv[1]);
+    h = (long)_findfirst(pattern, &fd);
+    if (h == -1) die("no results in", argv[1]);
+    do
+    {
+        names = (char**)grow(names, n, &cap, sizeof(char*));
+        names[n] = (char*)malloc(strlen(fd.name) + 1);
+        if (!names[n]) die("out of memory", "");
+        strcpy(names[n++], fd.name);
+    } while (_findnext(h, &fd) == 0);
+    _findclose(h);
+    qsort(names, n, sizeof(char*), cmp);
+    out = fopen(argv[2], "wb");
+    if (!out) die("cannot write", argv[2]);
+    setvbuf(out, 0, _IOFBF, 1 << 16);
+    for (i = 0; i < n; i++)
+    {
+        char *t, *r = 0, base[300];
+        len = (int)strlen(names[i]);
+        if (len > 280) die("name too long", names[i]);
+        sprintf(path, "%s\\%s", argv[1], names[i]);
+        t = load(path, &len);
+        if (!t) die("cannot open", path);
+        strcpy(base, names[i]); base[strlen(base) - 4] = 0;
+        sprintf(path, "%s\\%s.rel", argv[1], base);
+        r = load(path, &rl);
+        if (r) object(out, base, t, len, r); else copyFile(out, names[i], t, len);
+        free(t); if (r) free(r);
+    }
+    if (ferror(out) || fclose(out)) die("write error on", argv[2]);
+    printf("  bundle: %d files, %u different functions\n", n, tableCount);
+    return 0;
+}
```

