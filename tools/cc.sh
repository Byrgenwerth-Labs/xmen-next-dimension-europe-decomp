# cc.sh -- compile one source file the way the game was compiled. Runs on the Linux side; used by build.py.
#
# The compiler's three programs, cpp.exe, cc1plus.exe and ps2eeas.exe, are Windows programs, which WSL runs as they are.
#
# hh_setup FOLDER checks the tools. It reads these variables, which come from config/toolchain.json: compilers cc as cpp cflags asflags
# hh_compile UNIT.cpp SPELLED FLAGS, called in the source folder, leaves
#   UNIT.o      the object
#   UNIT.sym.o  the same code with every constant and static made a weak symbol, so that relocations name it instead of saying "section + offset".
#               The comparison uses it to know what the source refers to
#   UNIT.s      the compiler's output without its debug records
#   UNIT.log    messages from the compiler and assembler
#   UNIT.ok     only when everything worked
# SPELLED is the file's name on the original's disk, C:/Projects/XMen3/SOURCE/Gamecode/AI.cpp: __FILE__ is in the game's messages. hh_links makes src/ that folder.

hh_setup() {
  cc1=$compilers/$cc; as=$compilers/$as; cpp=$compilers/$cpp
  for f in "$cc1" "$as" "$cpp"; do [ -x "$f" ] && [ ! -d "$f" ] || { echo "compiler not found: $f (set it in config/toolchain.json)" >&2; return 1; }; done
  export cc1 cpp as cflags asflags
}

hh_links() {                                                   # in the source folder: the names that the original's files have, in every spelling that occurs
  mkdir -p C: && ln -sfn "$PWD" C:/Projects
  mkdir -p Headers                                             # cpp.exe leaves out an -I INCLUDE/../Headers that isn't there
  [ ! -d PS2 ] || { ln -sfn PS2 ps2; ln -sfn PS2 Ps2; }
  [ ! -d PS2/Renderer/Texture ] || ln -sfn Texture PS2/Renderer/TEXTURE
  [ ! -d Paradox ] || ln -sfn Paradox paradox
  [ ! -d Tools ] || ln -sfn Tools tools
  local h                                                      # a Windows program doesn't follow links to folders, so the second spelling of this one is a folder of its own
  for h in PS2/Renderer/Character/*.h; do
    [ ! -e "$h" ] || { mkdir -p PS2/renderer/character PS2/Renderer/character && ln -f "$h" PS2/renderer/character/ && ln -f "$h" PS2/Renderer/character/; }
  done
}

# SPELLED OUT.i, in the source folder. __FILE__ stands in the texts of headers, too (Edge.h): it begins with the folder of the file that includes it and keeps the `..` of the
# #include. cpp.exe finds neither a folder C:/Projects that isn't there nor the links that hh_links makes. So it gets WORK/.. in its place, which is this folder, and the output
# gets the name back. INCLUDE/.. does the same for the two folders of headers that show in such texts, /Projects/Headers and /Projects/PS2/Renderer: a header that is found there
# has their name without the C:. The output goes to a pipe because that is twice as fast as a file
hh_preprocess() {
  local in=$1 folder back='s/\r$//; s|"INCLUDE/\.\./|"/Projects/|g'
  case $1 in ?:/Projects/*/*)
    folder=$(cd "${1%/*}" && pwd -P) && folder=WORK/..${folder#"$(pwd -P)"} || return 1
    in=$folder/${1##*/}; back="$back; s|\"$folder/|\"${1%/*}/|g" ;;
  esac
  "$cpp" -lang-c++ -undef -D__GNUC__=2 -D__GNUG__=2 -D__GNUC_MINOR__=9 -D__cplusplus -D__mips__ -D__R5900__ -I . -I ../include -I INCLUDE/../Headers -I INCLUDE/../PS2/Renderer "$in" - < /dev/null > "$2.raw" &&
    sed "$back" "$2.raw" > "$2"
  local failed=$?; rm -f "$2.raw"; return $failed
}

hh_cc1() {                                                     # IN.i OUT.s FLAGS
  "$cc1" "$1" -quiet $3 -o "$2" < /dev/null && sed -i 's/\r$//' "$2"
}

hh_compile() {
  local u=${1%.*} s; s="$u.full.s"
  { hh_preprocess "$2" "$s.i" && hh_cc1 "$s.i" "$s" "$3" &&
    grep -v '^[[:space:]]*\.stab\|^\$L\(M\|BB\|BE\|scope\|text\)' "$s" > "$u.s" &&
    awk '
      /^\t\.previous/ { data = before }
      /^\t\.section/ { before = data }
      /^\t\.(text|section)/ { data = 0 }
      /^\t\.(data|rdata|sdata)/ || /^\t\.section[ \t]+\.s?(data|rdata|rodata|bss)/ { data = 1 }
      data && /^[$A-Za-z_][^ \t]*:/ { n = $1; sub(/:$/, "", n); print "\t.weak\t" n }
      /^\t\.ent/ { print "\t.weak\t" $2 }
      { print }' "$s" > "$u.sym.s" &&
    "$as" $asflags -o "$u.o" "$s" && "$as" $asflags -L -o "$u.sym.o" "$u.sym.s" && : > "$u.ok"; } > "$u.log" 2>&1
  sed -i 's/\r$//; s|WORK/\.\./|C:/Projects/|g' "$u.log"
  [ -e "$u.ok" ] || rm -f "$u.o" "$u.sym.o"
  rm -f "$s" "$s.i" "$u.sym.s"
}
export -f hh_compile hh_preprocess hh_cc1
