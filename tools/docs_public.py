"""Write a community copy of a doc with private details replaced by neutral placeholders.

The repo copy stays as it is; the copy written here is for publishing. Replaced:
  - each name given with --name (and its possessive) -> "the user" / "the user's"
  - absolute local paths (P:/..., C:\\...) -> <local path>
  - the private working folder's paths (Work/..., WORK/...) -> <private notes>
  - disc image paths (Discs/...) -> <disc image>
  - test file names: test images (unifiedNN, b10, s2a) -> <test image>, save-state files (GS-9203_V1.001.stateN,
    .stateN, stateNN) -> <save state>, scratch script names -> "a scratch script"

Nothing else is changed: what the doc says is decided in the doc itself (since 19 Nov 2026 ENGINE_NOTES keeps engine
facts only; the SF3X notes are in the internal SF3X_REFERENCE.md, which is not for publishing).

  python tools/docs_public.py docs/ENGINE_NOTES.md -o public/ENGINE_NOTES.md --name SOMEONE
"""
import argparse
import re
import sys


def scrub(text, names):
    count = {}

    def sub(pattern, repl, s, key, flags=0):
        new, n = re.subn(pattern, repl, s, flags=flags)
        count[key] = count.get(key, 0) + n
        return new

    for name in names:
        esc = re.escape(name)

        def person(m, suffix):
            start = m.start()
            before = text_ref[0][max(0, start - 3):start]
            cap = start == 0 or before.rstrip().endswith((".", "!", "?", "\n")) or before.endswith("\n")
            return ("The user" if cap else "the user") + suffix

        text_ref = [text]
        text = re.sub(r"\b%s's\b" % esc, lambda m: person(m, "'s"), text)
        text_ref[0] = text
        n_pos = len(re.findall(r"\b%s\b" % esc, text))
        text = re.sub(r"\b%s\b" % esc, lambda m: person(m, ""), text)
        count["name " + name] = n_pos
    text = sub(r"(?<![\w/])[A-Za-z]:[/\\][^\s`)\"'<>,;]*", "<local path>", text, "local paths")
    text = sub(r"(?<![\w/.])(?:Work|WORK)/[^\s`)\"',;]*", "<private notes>", text, "Work paths")
    text = sub(r"(?<![\w/])Discs/[^`\"\n]*?\.(?:cue|bin|iso|chd|img)", "<disc image>", text, "disc paths")
    text = sub(r"\bscratch\s+`?[\w-]+\.py`?(?:(?:,|\s+and)\s+`?[\w-]+\.py`?)*",
               lambda m: "scratch scripts" if re.search(r",|\sand\s", m.group(0)) else "a scratch script",
               text, "scratch scripts")
    text = sub(r"`?GS-9203_V1\.001\.state\d*`?", "<save state>", text, "save-state files")
    text = sub(r"`?\.state\d+`?(?:-`?\.state\d+`?)?", "<save state>", text, "save-state files")
    text = sub(r"\bstate\d+\b", "<save state>", text, "save-state files")
    text = sub(r"\bunified\d+(?:-\d+)?\b", "<test image>", text, "test images")
    text = sub(r"`?\bb10\b`?", "<test image>", text, "test images")
    text = sub(r"\bimage s2a\b", "a test image", text, "test images")
    return text, count


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--name", action="append", default=[], help="a private name to replace (repeatable)")
    a = ap.parse_args()
    with open(a.src, encoding="utf-8", newline="") as f:
        text = f.read()
    text, count = scrub(text, a.name)
    with open(a.out, "w", encoding="utf-8", newline="") as f:
        f.write(text)
    for k, v in count.items():
        print(f"{k}: {v}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
