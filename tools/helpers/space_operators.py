#!/usr/bin/env python3
"""clang-format only the lines written without spaces around operators.

    python3 -I tools/helpers/space_operators.py FILE...

Line breaks stay (ColumnLimit 0), and lines that already have their spaces are
not touched, so the diff holds nothing else. Formatting changes no code.
"""
import re
import subprocess
import sys

CFG = ("{BasedOnStyle: LLVM, IndentWidth: 4, ColumnLimit: 0, SortIncludes: Never, IndentCaseLabels: false, "
       "PointerAlignment: Right, AllowShortIfStatementsOnASingleLine: WithoutElse, "
       "AllowShortBlocksOnASingleLine: Always, AllowShortCaseLabelsOnASingleLine: true, "
       "AllowShortLoopsOnASingleLine: true, AllowShortFunctionsOnASingleLine: All, AlignTrailingComments: false, "
       "AlignConsecutiveMacros: None, AlignOperands: DontAlign, AlignAfterOpenBracket: DontAlign, "
       "ReflowComments: false, AccessModifierOffset: -4, NamespaceIndentation: None, "
       "MaxEmptyLinesToKeep: 2, SpaceAfterCStyleCast: false}")
DENSE = re.compile(r"[\w)\]](=|\+=|-=|\*=|/=|\|=|==|<=|>=|!=|&&|\|\||<|\?)[\w(&*\-.!]|\b(if|for|while|switch)\(|\)\{|[\w)\]][+/][\w(]")
SURE = re.compile(r"[\w)\]](=|\+=|-=|\*=|/=|\|=|==|<=|>=|!=|&&|\|\|)[\w(&*\-.!]|\b(if|for|while|switch)\(|\)\{")


def main():
    for path in sys.argv[1:]:
        text = open(path, encoding="utf-8").read()
        lines = text.split("\n")
        want = []
        for n, line in enumerate(lines, 1):
            code = re.sub(r'"(\\.|[^"\\])*"|/\*.*?\*/|//.*', "", line)
            if code.lstrip().startswith(("#", "*", "/*")) or code.rstrip().endswith("\\"):
                continue
            if SURE.search(code) or (DENSE.search(code) and not re.search(r"<\w[\w:, *]*>", code)):
                want.append("--lines=%d:%d" % (n, n))
        if not want:
            continue
        r = subprocess.run(["clang-format", "--style=" + CFG, "--assume-filename=x.cpp", *want],
                           input=text, capture_output=True, text=True, encoding="utf-8")
        if r.returncode:
            sys.exit(r.stderr)
        open(path, "w", encoding="utf-8").write(r.stdout)
        print(path, len(want))


if __name__ == "__main__":
    main()
