import sys,struct; sys.path.insert(0,'/home/claude/sf3/tools')
from x5decode import X5
from PIL import Image
x=X5(open(sys.argv[1],'rb').read())
msb = sys.argv[2]=='msb'; right1 = sys.argv[3]=='1'; out=sys.argv[4]
nk=(x.tree_tab-x.font_k)//24
def tb(pos):
    b=x.d[pos>>3]; return (b>>(7-(pos&7)))&1 if msb else (b>>(pos&7))&1
def dchar(prev,pos):
    lp,tp=x.trees[prev]; t=0; leaf=0
    while True:
        if x.bit(tp,t)==1: return x.d[lp+leaf],pos
        t+=1
        r = tb(pos)==(1 if right1 else 0); pos+=1
        if r:
            depth=1
            while depth:
                if x.bit(tp,t)==1: depth-=1; leaf+=1
                else: depth+=1
                t+=1
def glyph(kind,idx):
    im=Image.new('L',(13,13),255)
    if kind=='a':
        o=x.font_a+idx*26+2
    else:
        o=x.font_k+idx*24
    if o<0 or o+24>len(x.d): return None
    for r in range(12):
        row=struct.unpack('>H',x.d[o+2*r:o+2+2*r])[0]
        for c in range(12):
            if row&(0x8000>>c): im.putpixel((c,r),0)
    return im
pos=x.blocks[0]*8; prev=0; seq=[]
for _ in range(600):
    c,pos=dchar(prev,pos); seq.append(c); prev=c
cells=[]; i=0
while i<len(seq):
    c=seq[i]
    if c==0: cells.append('NL'); i+=1; continue
    if 1<=c<=3 and i+1<len(seq):
        cells.append(glyph('k',(c-1)*256+seq[i+1])); i+=2; continue
    if c>=0x20: cells.append(glyph('a',c-0x20))
    else: cells.append('CTL')
    i+=1
W=40; img=Image.new('RGB',(W*13+4,40*14),(255,255,255)); x0=y0=0
for cell in cells:
    if cell=='NL':
        img.paste((200,40,40),(x0*13,y0*14,x0*13+4,y0*14+12)); y0+=1; x0=0
    elif cell=='CTL' or cell is None:
        img.paste((40,40,200),(x0*13,y0*14,x0*13+10,y0*14+12)); x0+=1
    else:
        img.paste(cell.convert('RGB'),(x0*13,y0*14)); x0+=1
    if x0>=W: x0=0;y0+=1
    if y0>=40: break
img=img.resize((img.width*2,img.height*2),Image.NEAREST); img.save(out)
