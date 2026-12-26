#!/bin/bash
# draft_measure.sh -- draft every unoptimised function, compile the drafts, compare them with the original, print the score.
# Run it from Git Bash in the project folder: bash tools/draft_measure.sh
#
# build/draft/src has the drafts of everything, for the measurement. build/draft/todo/src has the ones to work from: the
# functions that aren't in src/ yet. Nothing is written to src/.
#
# A function that doesn't compile would hide its whole file, so it is left out, listed and counted as a failure.
export MSYS_NO_PATHCONV=1
ROOT=$(cd "$(dirname "$0")/.." && pwd -W 2>/dev/null || pwd)
LINUX=/mnt/$(echo "${ROOT:0:1}" | tr A-Z a-z)${ROOT:2}
TOOL=$LINUX/build/bin
cd "$ROOT" || exit 2
OUT=build/draft
mkdir -p $OUT/src1; : > $OUT/skip.txt
run() { wsl.exe -e bash -c "cd '$LINUX' && $1"; }
run "make -s -C tools ../build/bin/draft ../build/bin/match" || exit 2
for round in 1 2 3 4 5 6 7 8; do
    run "timeout 200 $TOOL/draft all -o $OUT/src -skip $OUT/skip.txt" 2> $OUT/summary.txt || { echo "the generator stopped:"; tail -3 $OUT/summary.txt; exit 2; }
    run "timeout 500 $TOOL/match -a -s $OUT/src" > $OUT/compare.txt 2>&1
    grep -q " does not compile" $OUT/compare.txt || break
    [ $round = 1 ] && { cp $OUT/compare.txt $OUT/errors1.txt; cp -r $OUT/src/. $OUT/src1; }            # to look at them
    # "C:/Projects/XMen3/x.cpp:120: parse error" -> the function that line belongs to
    tr -d '\r' < $OUT/compare.txt | sed -n 's,^C:/Projects/\([^:]*\):\([0-9][0-9]*\): ,\1:\2: ,p' | grep -v "warning:" |
        awk -F: 'NR == FNR { split($0, m, "\t"); n++; f[n] = m[1]; a[n] = m[2]; b[n] = m[3]; name[n] = m[4]; next }
                 { for (i = 1; i <= n; i++) if (tolower(f[i]) == tolower($1) && $2 >= a[i] && $2 <= b[i]) print name[i] }' $OUT/map.txt - | sort -u > $OUT/new.txt
    [ -s $OUT/new.txt ] || { echo "a file doesn't compile, and no function is to blame:"; grep -E "error|failed|\.(cpp|h):" $OUT/compare.txt | grep -v warning | head; break; }
    cat $OUT/new.txt >> $OUT/skip.txt
done
# once more, with marks where the compiled draft uses less of the stack than the original; and, at the same time, the drafts to
# work from: only what isn't in src/ yet
mkdir -p $OUT/todo/src
run "timeout 200 $TOOL/draft all -o $OUT/todo/src -done src" 2> $OUT/todo/summary.txt & todo=$!
wait $todo || { echo "the drafts to work from failed:"; tail -3 $OUT/todo/summary.txt; }
cat $OUT/summary.txt
run "$TOOL/draft -report $OUT"
# what changed since the last run
[ -f $OUT/matched.txt ] && mv $OUT/matched.txt $OUT/matched_before.txt
grep "^  MATCH" $OUT/compare.txt | tr -d '\r' | awk '{ print $2, $3 }' | sort > $OUT/matched.txt
[ -f $OUT/matched_before.txt ] && echo "gained: $(comm -13 $OUT/matched_before.txt $OUT/matched.txt | wc -l)  lost: $(comm -23 $OUT/matched_before.txt $OUT/matched.txt | awk '{ print $2 }' | head -20 | tr '\n' ' ')"
true
