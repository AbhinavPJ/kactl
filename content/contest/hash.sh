# Hashes a file, ignoring all whitespace and comments. Use for
# verifying that code was correctly typed.
python3 -c '
import hashlib
import sys

source = sys.stdin.read()
result = []
index = 0
quote = None
while index < len(source):
    char = source[index]
    following = source[index:index + 2]
    if quote:
        result.append(char)
        if char == "\\" and index + 1 < len(source):
            index += 1
            result.append(source[index])
        elif char == quote:
            quote = None
    elif char == chr(34) or char == chr(39):
        quote = char
        result.append(char)
    elif following == "//":
        newline = source.find("\n", index)
        index = len(source) if newline < 0 else newline
        continue
    elif following == "/*":
        end = source.find("*/", index + 2)
        index = len(source) if end < 0 else end + 1
    elif not char.isspace():
        result.append(char)
    index += 1

print(hashlib.md5("".join(result).encode()).hexdigest()[:6])
'
