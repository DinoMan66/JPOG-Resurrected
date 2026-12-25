# incremental_build3: fix the header search that stalled round 826

**What happened:** when a session changes a header, the builder looks for every header and .cpp that includes it.
incremental_build2 ran one findstr per header name, and on every level for ALL headers found so far, not only the
new ones. A widely included header pulls in hundreds of headers, which meant thousands of findstr scans across the
shared folder. Round 826 sat in that search for 30+ minutes before compiling anything.

**The fix:** one findstr per level, with all the names at once (/G: a file of names), searching only for the headers
found in the previous level. Then ONE findstr over all .cpp files. That is at most 7 searches per round, whatever
changed.

/R (regex) is used instead of /L, because findstr's literal search with several strings of different lengths can miss
matches (a known Windows bug). In a regex, "." matches any character, so the search can only find extra files, never
miss one. The VM window now shows which step the builder is on.

Everything else is as in incremental_build2. If more than 400 files are affected, the round is a full rebuild.
