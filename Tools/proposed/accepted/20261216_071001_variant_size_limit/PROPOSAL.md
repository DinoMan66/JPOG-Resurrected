# variant_size_limit: refuse variant files over 128 KB

**What:** build_core.bat refuses to compile a Src\<Dll>\Var*.cpp file larger than 128 KB. Its compile.txt says
`REFUSED: ... variant files must stay under 128 KB` and the round goes on with everything else. All other behaviour is
as in incremental_build3.

**Why:** on 2026-12-16 a mismatch session wrote seven PGUICore variant files of 450-680 KB each: the whole
PGUIDiscLayout.cpp copied into about 60 namespaces, each re-including every header. Each took 25-50 s to compile and
produced 10-15 MB of listings, which were then bundled into ALL.txt. That is minutes per round, and it is what made
the rounds look stuck. CLAUDE.md now says variants hold only the function(s) being varied.
