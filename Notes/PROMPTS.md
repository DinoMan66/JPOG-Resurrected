# Session prompts - JPOG

Copy one block into a new session. The rules live in CLAUDE.md; the prompts only say which part of the work to take.

## Opus (default)

Read CLAUDE.md and continue the JPOG decompilation. Start with what "Current state" lists under Next, including any
Notes\UNSENT_*.txt and matches lost in earlier rounds. Then work Notes\FOR_OPUS.md from the top, and fill every round with
Tools/next.py --round 200, from all game files. Before sending a round run layoutcheck.py on changed headers and precheck.py on
every .cpp you wrote or changed. Collect header changes into one round. Score every round, then start the next one while usage
lasts; keep "Current state" and attempts.csv up to date after each round. Re-read CLAUDE.md every 60 minutes.
At the end report: functions matched, matches lost, first-try rate, and how many precheck warnings were real.

## Sonnet (small functions)

Read CLAUDE.md and continue the JPOG decompilation as a Sonnet session. If "Current state" names a Notes\UNSENT_*.txt, apply it
first, send it with your first round and score it. Take work only from Tools/next.py --round 200 --max-size 256. A function that is hard
(see "Hand-off to Opus") goes to Notes\FOR_OPUS.md without an attempt. Do not change shared headers used by many files; write the needed
change in FOR_OPUS.md instead. Before sending a round run precheck.py on every .cpp you wrote or changed, and layoutcheck.py
if you touched a header. Score every round, then start the next one while usage lasts; keep "Current state" and attempts.csv
up to date after each round. Re-read CLAUDE.md every 60 minutes.
At the end report: functions matched, matches lost, first-try rate, and how many precheck warnings were real.
