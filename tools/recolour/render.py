import sys; sys.path.insert(0,'.')
from chp import *
from PIL import Image, ImageDraw
def img(px,w,h):
    im=Image.new('RGBA',(w,h))
    im.putdata([((v&31)*255//31,((v>>5)&31)*255//31,((v>>10)&31)*255//31,255 if v&0x8000 else 0) for v in px[:w*h]])
    return im
def first_frame(s):
    e=entries(s)[0]; return img(decode(s,frames(s,e)[0]),e['w'],e['h'])
