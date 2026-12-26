"""Write a copy of the original executable with one instruction changed: other_word.py ADDRESS WORD FILE. The self-test shows it to the tools through HH_EXE"""
import os, struct, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import compare

address, word, path = int(sys.argv[1], 16), int(sys.argv[2], 16), sys.argv[3]
with open(compare.retail_path(), "rb") as f:
    data = bytearray(f.read())
start, = struct.unpack_from("<I", data, 28)
size, count = struct.unpack_from("<HH", data, 42)
for i in range(count):
    kind, offset, at, _physical, length = struct.unpack_from("<5I", data, start + size * i)
    if kind == 1 and at <= address < at + length:
        struct.pack_into("<I", data, offset + address - at, word)
        break
else:
    sys.exit(f"{address:#x} isn't in the executable")
with open(path, "wb") as f:
    f.write(data)
