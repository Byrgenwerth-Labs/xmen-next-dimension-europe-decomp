#!/bin/bash
# selftest.sh -- test the tools. Run it in WSL: wsl.exe -e bash tools/selftest.sh
#
# Each part prints its own result; the exit code is 0 when all of them pass.
#
#   rules --test    the rule checker must give exactly the findings that the examples in tools/tests/rules ask for: `//! R17 match, R7` at the end of a line.
#                   It needs build/bin/match as well, because some findings depend on what the compiler makes of an example
#   declarations    compare.py and match must report exactly the variables that tools/tests/declare asks for: `//! DECLARE NAME: what is wrong`. good/ has the
#                   original's static members, planted/ has them with another size, an initial value and one too many
#   labels          a jump to a label inside a function's assembly counts by the place that it leads to, not by the label's name: good/ of tools/tests/labels has the
#                   original's jump, in planted/ the label of the same name stands one instruction further on. The jump there must differ, and the label be reported
#                   A label of data in assembly counts by its name and its bytes: in planted/ the value there is another one. One of them stands twice in the original
#   statics         the compiler writes the static of an inline function in front of the next function: good/ of tools/tests/statics has the original's, and both functions
#                   must match; in planted/ the next function has a static of the same name itself, and the inline function must be reported
#   constants       a text that nothing in the file refers to has to be in the game: it is in good/ of tools/tests/constants, and planted/ has another one
ROOT=$(cd "$(dirname "$0")/.." && pwd)
make -s -C "$ROOT/tools" ../build/bin/match ../build/bin/rules || exit 2
cd "$ROOT" || exit 2
failed=0
build/bin/rules --test || failed=1

found() { tr -d '\r' | sed -n 's/^  DECLARE [^ ]* *//p' | sort; }
checked=0
for part in good planted; do
    folder=tools/tests/declare/$part
    want=$(grep -rh '//! DECLARE ' $folder | tr -d '\r' | sed 's/.*\/\/! DECLARE //' | sort)
    for tool in compare.py match; do
        if [ $tool = match ]; then have=$(build/bin/match -s $folder 2>&1 | found); else have=$(HH_SRC=$folder HH_BUILD=build/selftest/$part python3 tools/compare.py 2>&1 | found); fi
        if [ "$have" != "$want" ]; then
            echo "$tool on $folder: expected (<) and found (>)"
            diff <(echo "$want") <(echo "$have")
            failed=1
        fi
    done
    checked=$((checked + $(grep -rh '//! DECLARE ' $folder | wc -l)))
done
[ $failed = 0 ] && echo "$checked planted declarations, by compare.py and by match: all as expected"

differ() { sed -n 's/^  DIFFERS .*(\([0-9]*\) of .*/\1/p'; }
labels=0
name=pxMath_RotMatrixX__FPA3_ff
for part in good planted; do
    folder=tools/tests/labels/$part
    want=$(grep -rh '//! DECLARE ' $folder | tr -d '\r' | sed 's/.*\/\/! DECLARE //' | sort)
    declare number_$part=$(build/bin/match -s $folder $name 2>&1 | differ)
    jump=$(HH_SRC=$folder HH_BUILD=build/selftest/labels_$part python3 tools/compare.py --diff $name 2>&1 | grep 'MB_ROTMATRIX_X_02' | cut -c1)
    [ $part = good ] && expect=" " || expect="*"
    [ "$jump" = "$expect" ] || { echo "compare.py on $folder: the jump is marked '$jump', expected '$expect'"; labels=1; }
    for tool in compare.py match; do
        if [ $tool = match ]; then have=$(build/bin/match -s $folder 2>&1 | found); else have=$(HH_SRC=$folder HH_BUILD=build/selftest/labels_$part python3 tools/compare.py 2>&1 | found); fi
        [ "$have" = "$want" ] || { echo "$tool on $folder: found '$have', expected '$want'"; labels=1; }
    done
done
[ "$number_planted" = $((number_good + 1)) ] || { echo "match: $number_good instructions differ in good/ and $number_planted in planted/, expected one more"; labels=1; }
[ $labels = 0 ] && echo "labels inside assembly: the right jump and the right data pass, the wrong ones are reported, by compare.py and by match" || failed=1

statics=0
for part in good planted; do
    folder=tools/tests/statics/$part
    [ $part = good ] && want=MATCH || want=DIFFERS
    for tool in compare.py match; do
        if [ $tool = match ]; then have=$(build/bin/match -s $folder 2>&1); else have=$(HH_SRC=$folder HH_BUILD=build/selftest/statics_$part python3 tools/compare.py 2>&1); fi
        have=$(tr -d '\r' <<< "$have" | sed -n 's/^  \([A-Z]*\) .* dma_to_spr__FPvi.*/\1/p')
        [ "$have" = "$want" ] || { echo "$tool on $folder: dma_to_spr is '$have', expected '$want'"; statics=1; }
    done
done
[ $statics = 0 ] && echo "the static of an inline function: the original's passes, one too many is reported, by compare.py and by match" || failed=1

constants=0
for part in good planted; do
    folder=tools/tests/constants/$part
    want=$(grep -rh '//! CONSTANTS ' $folder | tr -d '\r' | sed 's/.*\/\/! CONSTANTS //')
    for tool in compare.py match; do
        if [ $tool = match ]; then have=$(build/bin/match -s $folder 2>&1); else have=$(HH_SRC=$folder HH_BUILD=build/selftest/constants_$part python3 tools/compare.py 2>&1); fi
        have=$(tr -d '\r' <<< "$have" | sed -n 's/^  CONSTANTS [^ ]* *//p')
        [ "$have" = "$want" ] || { echo "$tool on $folder: found '$have', expected '$want'"; constants=1; }
    done
done
[ $constants = 0 ] && echo "a text that nothing refers to: the game's passes, another one is reported, by compare.py and by match" || failed=1
exit $failed
