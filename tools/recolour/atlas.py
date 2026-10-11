from x8 import *
from PIL import Image, ImageDraw
def atlas(d, f=None, cols=1, W=256):
    ents,w,_=textures(d)
    if f: w=[f(x) if x else x for x in w]
    x=y=rowh=0; placed=[]
    for e in ents:
        tw,th,off,_=e
        if x+tw>W: x=0; y+=rowh+2; rowh=0
        placed.append((x,y,e)); x+=tw+2; rowh=max(rowh,th)
    im=Image.new('RGBA',(W,y+rowh+2),(60,60,60,255))
    for x0,y0,(tw,th,off,_) in placed:
        px=w[off*4:off*4+tw*th]
        t=Image.new('RGBA',(tw,th)); t.putdata([((v&31)*255//31,((v>>5)&31)*255//31,((v>>10)&31)*255//31,255 if v&0x8000 else 0) for v in px])
        im.paste(t,(x0,y0),t)
    return im
