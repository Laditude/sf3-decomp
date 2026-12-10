"""Check data/skills/climber_limits.csv against the owner's rule (SKL12, rounds 99 and 100).

Climb limit = 9 + floor(4.5 * tier); drop limit = 17 + floor(8.5 * tier); slope extra cost reduced 20 % per tier.
Run: python -I tools/data/skill_climber_check.py   (exit 1 on a mismatch)
"""
import csv, os, sys

BASE_CLIMB, BASE_DROP = 9, 17


def limits(tier):
    """(climb, drop, slope reduction %) for a Climber tier 0-4; tier 0 = no skill."""
    return (BASE_CLIMB + (BASE_CLIMB * tier) // 2, BASE_DROP + (BASE_DROP * tier) // 2, 20 * tier)


def main():
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "data", "skills", "climber_limits.csv")
    rows = list(csv.DictReader(open(path, newline="")))
    bad = 0
    for r in rows:
        t = int(r["tier"])
        want = limits(t)
        got = (int(r["climb_up_limit"]), int(r["drop_limit"]), int(r["slope_extra_cost_reduction_pct"]))
        if got != want:
            print("tier %d: file %s, rule %s" % (t, got, want)); bad += 1
    assert [limits(t)[1] for t in range(1, 5)] == [25, 34, 42, 51]
    assert [limits(t)[0] for t in range(1, 5)] == [13, 18, 22, 27]
    print("climber limits: %d rows, %d mismatches" % (len(rows), bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
