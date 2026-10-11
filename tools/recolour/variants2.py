import sys, colorsys; sys.path.insert(0,'.')
from chp import *
from render import *
def band(h_lo,h_hi,to_h=None,sat=None,val=1.0,smin=0.15,vmin=0.0):
    def f(v):
        if v in (0,0x8000,0x7FFF): return v
        r=(v&31)/31; g=((v>>5)&31)/31; b=((v>>10)&31)/31
        h,s,vv=colorsys.rgb_to_hsv(r,g,b); hd=h*360
        inb = h_lo<=hd<=h_hi if h_lo<=h_hi else (hd>=h_lo or hd<=h_hi)
        if s<smin or vv<vmin or not inb: return v
        nh=(to_h/360) if to_h is not None else h
        r,g,b=colorsys.hsv_to_rgb(nh,min(1,s*(1 if sat is None else sat)),min(1,vv*val))
        return 0x8000|round(b*31)<<10|round(g*31)<<5|round(r*31)
    return f
def grey_tint(to_h, sat, val=1.0, smax=0.15, vmin=0.55):
    def f(v):
        if v in (0,0x8000,0x7FFF): return v
        r=(v&31)/31; g=((v>>5)&31)/31; b=((v>>10)&31)/31
        h,s,vv=colorsys.rgb_to_hsv(r,g,b)
        if s>smax or vv<vmin: return v
        r,g,b=colorsys.hsv_to_rgb(to_h/360,sat,min(1,vv*val))
        return 0x8000|round(b*31)<<10|round(g*31)<<5|round(r*31)
    return f
def show(row, path, W=64):
    canvas=Image.new('RGBA',(W*len(row),W+16),(70,70,70,255)); d=ImageDraw.Draw(canvas)
    for k,(name,idx,f) in enumerate(row):
        s=sprite_set(idx)
        if f:
            for e in entries(s):
                for t in frames(s,e): recolor_stream(s,t,f)
        im=first_frame(s); canvas.paste(im,(k*W+(W-im.width)//2,2),im); d.text((k*W+2,W+2),name,fill=(255,255,255,255))
    return canvas
