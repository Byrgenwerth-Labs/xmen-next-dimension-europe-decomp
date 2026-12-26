#!/bin/bash
# selftest.sh -- test the tools. Run it in WSL: wsl.exe -e bash tools/selftest.sh
#
# Each part prints its own result; the exit code is 0 when all of them pass.
#
#   rules --test    the rule checker must give exactly the findings that the examples in tools/tests/rules ask for: `//! R17 match, R7` at the end of a line.
#                   It needs build/bin/match as well, because some findings depend on what the compiler makes of an example, and the American build's
#                   executable beside this folder (README.md): without that this part is left out
#   declarations    compare.py and match must report exactly the variables that tools/tests/declare asks for: `//! DECLARE NAME: what is wrong`. good/ has the
#                   original's static members, planted/ has them with another size and an initial value
#   labels          a jump to a label inside a function's assembly counts by the place that it leads to, not by the label's name: good/ of tools/tests/labels has the
#                   original's jump, in planted/ the label of the same name stands one instruction further on, and the jump there must differ. The data under the
#                   label S5432 belongs to _sceVu0ecossin: with another number there, that function differs
#   names           strFileOpen calls the library's index(), and two files have statics of that name: good/ of tools/tests/names has to match, and planted/, which calls
#                   strchr() instead, has to differ
#   verdicts        compare.py and match must say the same about every function of src/ (with -q this part is left out: it takes a minute)
#   behind          movelst.cpp without the include that brings its last constant gets a BEHIND line of compare.py, and none with it
#   halves          IGM_Do_Practice_Options has several upper halves of g_Con's address in the same register: each belongs to the low half that the code reaches with it. It has to
#                   match, and with one of them changed in a copy of the executable (HH_EXE) it has to differ
#   sixteen         Update_Cloak sets a vector of 16 bytes to zero from a constant (.octa). It has to match, and with the last four bytes of the constant changed in a
#                   copy of the executable it has to differ
#   constants       a text that nothing in the file refers to has to be in the game: it is in good/ of tools/tests/constants, and planted/ has another one
ROOT=$(cd "$(dirname "$0")/.." && pwd)
make -s -C "$ROOT/tools" ../build/bin/match ../build/bin/rules || exit 2
cd "$ROOT" || exit 2
failed=0
american=$(python3 -c "import json; g = json.load(open('config/game.json')); print('../%s/orig/%s' % (g['sister'], g['sister_exe']))")
if [ -f "$american" ]; then build/bin/rules --test || failed=1; else echo "rules --test is left out: its examples need the American build's debug info, $american"; fi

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
verdict() { tr -d '\r' | sed -nE 's/^  (ASM|DIFFERS) +[^ ]+ +(_sceVu0ecossin).*/\1 \2/p'; }
labels=0
name=pxMath_RotMatrixX__FPA3_ff
for part in good planted; do
    folder=tools/tests/labels/$part
    [ $part = good ] && want="ASM _sceVu0ecossin" || want=$(grep -rhoE '//! DIFFERS .*' $folder | tr -d '\r' | sed 's/^\/\/! //')
    declare number_$part=$(build/bin/match -s $folder $name 2>&1 | differ)
    jump=$(HH_SRC=$folder HH_BUILD=build/selftest/labels_$part python3 tools/compare.py --diff $name 2>&1 | grep 'MB_ROTMATRIX_X_02' | cut -c1)
    [ $part = good ] && expect=" " || expect="*"
    [ "$jump" = "$expect" ] || { echo "compare.py on $folder: the jump is marked '$jump', expected '$expect'"; labels=1; }
    for tool in compare.py match; do
        if [ $tool = match ]; then have=$(build/bin/match -s $folder 2>&1 | verdict); else have=$(HH_SRC=$folder HH_BUILD=build/selftest/labels_$part python3 tools/compare.py 2>&1 | verdict); fi
        [ "$have" = "$want" ] || { echo "$tool on $folder: found '$have', expected '$want'"; labels=1; }
    done
done
[ "$number_planted" = $((number_good + 1)) ] || { echo "match: $number_good instructions differ in good/ and $number_planted in planted/, expected one more"; labels=1; }
[ $labels = 0 ] && echo "labels inside assembly: the right jump and the right data pass, the wrong ones are reported, by compare.py and by match" || failed=1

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

names=0
for part in good planted; do
    folder=tools/tests/names/$part
    want=$(grep -rhoE '//! (MATCH|DIFFERS) .*' $folder | tr -d '\r' | sed 's/^\/\/! //')
    for tool in compare.py match; do
        if [ $tool = match ]; then have=$(build/bin/match -s $folder 2>&1); else have=$(HH_SRC=$folder HH_BUILD=build/selftest/names_$part python3 tools/compare.py 2>&1); fi
        have=$(tr -d '\r' <<< "$have" | sed -nE 's/^  (MATCH|OPEN|DIFFERS) +[^ ]+ +([^ ]+).*/\1 \2/p')
        [ "$have" = "$want" ] || { echo "$tool on $folder: found '$have', expected '$want'"; names=1; }
    done
done
[ $names = 0 ] && echo "a name that the library and a static of the game share: the library's function passes, another one is reported, by compare.py and by match" || failed=1

behind=0
folder=build/selftest/behind
file=XMen3/SOURCE/Gamecode/movelst.cpp
mkdir -p $folder/src/$(dirname $file) && (cd src && find . -name '*.h' -exec cp --parents {} "$ROOT/$folder/src/" \;) || behind=1
for want in "" "the original has 60 at 0x29CF58, behind this file's last constant"; do
    if [ -z "$want" ]; then cp src/$file $folder/src/$file; else grep -v '"sixty.h"' src/$file > $folder/src/$file; fi
    have=$(HH_SRC=$folder/src HH_BUILD=$folder/obj python3 tools/compare.py 2>&1 | tr -d '\r' | sed -n 's/^  BEHIND  *[^ ]* *//p')
    [ "$have" = "$want" ] || { echo "compare.py on $folder: found '$have', expected '$want'"; behind=1; }
done
[ $behind = 0 ] && echo "a constant behind a file's last one: reported by compare.py when the file doesn't have it" || failed=1

halves=0
name=IGM_Do_Practice_Options__Fii
mkdir -p build/selftest/halves && python3 tools/tests/other_word.py 1F0028 3C030025 build/selftest/halves/other.elf || halves=1
for exe in "" build/selftest/halves/other.elf; do
    [ -n "$exe" ] && export HH_EXE=$exe
    one=$(build/bin/match XMen3/SOURCE/Gamecode/story.cpp 2>&1 | grep "$name"); two=$(python3 tools/compare.py --diff $name 2>&1 | grep "$name\|^\*")
    unset HH_EXE
    if [ -z "$exe" ]; then grep -q "^  MATCH " <<< "$one" && grep -q "$name: match" <<< "$two"
    else grep -q "^  DIFFERS " <<< "$one" && grep -q "$name: differs" <<< "$two" && grep -q '^\*  358 ' <<< "$two"; fi || { echo "with ${exe:-the original}: $one; $two"; halves=1; }
done
rm -f build/selftest/halves/other.elf
[ $halves = 0 ] && echo "an upper half in a jump's delay slot, among others of the same symbol: the right one matches, a wrong one is reported, by compare.py and by match" || failed=1

sixteen=0
name=Update_Cloak__FP15tgt_Object_Type
mkdir -p build/selftest/sixteen && python3 tools/tests/other_word.py 2A360C 3F800000 build/selftest/sixteen/other.elf || sixteen=1
for exe in "" build/selftest/sixteen/other.elf; do
    [ -n "$exe" ] && export HH_EXE=$exe
    one=$(build/bin/match Paradox/ClothHair/BonedAnim.cpp 2>&1 | grep "$name"); two=$(python3 tools/compare.py --diff $name 2>&1 | grep "$name\|^\*")
    unset HH_EXE
    if [ -z "$exe" ]; then grep -q "^  MATCH " <<< "$one" && grep -q "$name: match" <<< "$two"
    else grep -q "^  DIFFERS " <<< "$one" && grep -q "$name: differs" <<< "$two" && grep -q 'at byte 12' <<< "$two"; fi || { echo "with ${exe:-the original}: $one; $two"; sixteen=1; }
done
rm -f build/selftest/sixteen/other.elf
[ $sixteen = 0 ] && echo "a constant of 16 bytes: the original's passes, one with another last word is reported, by compare.py and by match" || failed=1

if [ "$1" != -q ]; then
    states() { tr -d '\r' | sed -nE 's/^  (MATCH|OPEN|WAITS|ASM|DIFFERS|UNKNOWN) +([^ ]+) +([^ ]+).*/\1 \2 \3/p' | sort; }
    python3 tools/compare.py > build/selftest/compare.txt 2>&1
    build/bin/match > build/selftest/match.txt 2>&1
    if diff <(states < build/selftest/compare.txt) <(states < build/selftest/match.txt); then
        echo "compare.py and match say the same about $(states < build/selftest/match.txt | wc -l) functions of src/"
    else
        echo "compare.py (<) and match (>) differ"
        failed=1
    fi
fi
exit $failed
