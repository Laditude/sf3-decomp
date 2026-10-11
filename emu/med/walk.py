import sys, time, subprocess
from medrun import *
def press(k, hold=0.12, after=0.5):
    keydown(k); time.sleep(hold); keyup(k); time.sleep(after)
def hold(k, t, after=0.6):
    keydown(k); time.sleep(t); keyup(k); time.sleep(after)
def strip(steps, out):
    files = []
    for i, (k, t) in enumerate(steps):
        if k == 'C': press('KP_3')
        elif k == 'A': press('KP_1')
        elif k == 'S': press('Return')
        elif k == 'wait': time.sleep(t)
        else: hold(k, t)
        f = f'/tmp/claude-0/st{i:02d}.png'; shot(f); files.append(f)
    subprocess.run(['convert'] + files + ['-resize', '50%', '+append', out])
