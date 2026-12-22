#!/usr/bin/env python3
"""Rewrite escaped Shift-JIS string literals as UTF-8 text.

    python3 -I tools/sjis_literals.py FILE...

`"\\x83\\x41\\x83\\x74"` or `"\\202\\240"` becomes `"アフ"`. sjiswrap
converts UTF-8 source back to Shift-JIS, so the bytes do not change. A
literal (or a run of adjacent pieces such as `"\\x83" "A"` on one line) is only
rewritten when its bytes hold at least one double-byte character, decode as
cp932 and encode back to the same bytes. Comments, character constants
and wide literals are left alone. Build and
check the DOL afterwards.
"""
import re
import sys

SIMPLE = {"n": 10, "t": 9, "r": 13, "0": 0, "\\": 92, '"': 34, "'": 39, "a": 7, "b": 8, "f": 12, "v": 11, "?": 63}
TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|\'(?:\\.|[^\'\\\n])*\'|L?"(?:\\.|[^"\\\n])*"(?:[ \t]*"(?:\\.|[^"\\\n])*")*', re.S)
PIECE = re.compile(r'"((?:\\.|[^"\\\n])*)"')


def unescape(body):
    out = bytearray()
    i = 0
    while i < len(body):
        c = body[i]
        if c != "\\":
            out += c.encode("utf-8")
            i += 1
            continue
        n = body[i + 1]
        if n == "x":
            m = re.match(r"[0-9A-Fa-f]+", body[i + 2:])
            out.append(int(m.group(0), 16) & 0xFF)
            i += 2 + len(m.group(0))
        elif n in "01234567":
            m = re.match(r"[0-7]{1,3}", body[i + 1:])
            out.append(int(m.group(0), 8) & 0xFF)
            i += 1 + len(m.group(0))
        elif n in SIMPLE:
            out.append(SIMPLE[n])
            i += 2
        else:
            return None
    return bytes(out)


def escape(text):
    out = ""
    for ch in text:
        o = ord(ch)
        if ch == "\\":
            out += "\\\\"
        elif ch == '"':
            out += '\\"'
        elif ch == "\n":
            out += "\\n"
        elif ch == "\t":
            out += "\\t"
        elif ch == "\r":
            out += "\\r"
        elif o < 0x20 or o == 0x7F:
            out += "\\%03o" % o
        else:
            out += ch
    return out


def convert(tok):
    pieces = PIECE.findall(tok)
    if not any("\\" in p for p in pieces):
        return tok
    raw = b""
    for p in pieces:
        b = unescape(p)
        if b is None:
            return tok
        raw += b
    if not any(x >= 0x80 for x in raw):
        return tok
    try:
        text = raw.decode("cp932")
    except UnicodeDecodeError:
        return tok
    if text.encode("cp932") != raw or "\0" in text:
        return tok
    if not any(ord(ch) > 0x7F for ch in text):
        return tok
    # \ooo after a control escape could swallow a following digit
    out = escape(text)
    out = re.sub(r"(\\[0-7]{3})(?=[0-7])", r'\1""', out)
    return '"' + out + '"'


def main():
    for path in sys.argv[1:]:
        src = open(path, encoding="utf-8").read()
        new = TOKEN.sub(lambda m: m.group(0) if m.group(0)[0] in "/'L" else convert(m.group(0)), src)
        if new != src:
            open(path, "w", encoding="utf-8").write(new)
            print(path)


if __name__ == "__main__":
    main()
