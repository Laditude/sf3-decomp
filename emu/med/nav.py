import sys, time
from medrun import *
def press(k, n=1, hold=0.08, after=0.5):
    for _ in range(n):
        keydown(k); time.sleep(hold); keyup(k); time.sleep(after)
def seq(steps, prefix):
    """steps: list of (key, count) or ('shot', name)"""
    for st in steps:
        if st[0] == 'shot': shot(f'/tmp/claude-0/{prefix}_{st[1]}.png')
        elif st[0] == 'wait': time.sleep(st[1])
        else: press(st[0], st[1] if len(st) > 1 else 1)
