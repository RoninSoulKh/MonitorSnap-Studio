"""Source geometry for original Fold identity. No downloaded assets."""
from pathlib import Path
from PIL import Image, ImageDraw
import io, struct
D=Path(__file__).resolve().parents[1]/"assets"/"icons"
PALETTES=[
 ('Original','#ede9e0','#f05236','#983b2c'),
 ('Obsidian','#1b1d22','#ff6347','#a83226'),
 ('Cobalt','#3335bf','#f5f2eb','#a6a8f4'),
 ('Mono','#dedede','#292929','#777777'),
 ('Recording','#1b1d22','#ff6347','#a83226'),
]
def render(index,size):
    _,bg,front,fold=PALETTES[index]
    factor=8
    i=Image.new('RGBA',(size*factor,size*factor))
    d=ImageDraw.Draw(i); k=size*factor/160
    def box(coords):return tuple(round(x*k) for x in coords)
    def poly(pts,color):d.polygon([box(p) for p in pts],fill=color)
    d.rounded_rectangle(box((8,8,152,152)),radius=round(30*k),fill=bg)
    poly([(37,40),(123,40),(123,74),(79,118),(79,74),(37,74)],front)
    poly([(79,74),(123,74),(79,118)],fold)
    if index==4:
        d.ellipse(box((105,99,145,139)),fill='#1b1d22')
        d.ellipse(box((111,105,139,133)),fill='#f05236')
    return i.resize((size,size),Image.Resampling.LANCZOS)
def resource_image(index,size):
    im=render(index,size)
    if size>=128:
        f=io.BytesIO();im.save(f,format='PNG',optimize=True);return f.getvalue()
    # 32-bit Windows icon DIB: bottom-up BGRA plus a padded 1bpp AND mask.
    pix=im.load();mask=bytearray();stride=((size+31)//32)*4
    for y in range(size-1,-1,-1):
        row=bytearray(stride)
        for x in range(size):
            if pix[x,y][3]==0:row[x//8]|=0x80>>(x%8)
        mask.extend(row)
    return struct.pack('<IiiHHIIiiII',40,size,size*2,1,32,0,size*size*4,0,0,0,0)+im.transpose(Image.Transpose.FLIP_TOP_BOTTOM).tobytes('raw','BGRA')+mask
def write_assets():
    for index,(name,bg,front,fold) in enumerate(PALETTES[:4]):
        svg=f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 160 160"><rect x="8" y="8" width="144" height="144" rx="30" fill="{bg}"/><path d="M37 40 H123 V74 L79 118 V74 H37 Z" fill="{front}"/><path d="M79 74 H123 L79 118 Z" fill="{fold}"/></svg>\n'
        (D/f'fold-{name.lower()}.svg').write_text(svg)
        sizes=[16,24,32,48,64,128,256]; data=[resource_image(index,s) for s in sizes]; off=6+16*len(sizes); ents=[]
        for s,b in zip(sizes,data):
            ents.append(struct.pack('<BBBBHHII',s%256,s%256,0,0,1,32,len(b),off));off+=len(b)
        (D/f'fold-{name.lower()}.ico').write_bytes(struct.pack('<HHH',0,1,len(sizes))+b''.join(ents)+b''.join(data))
    render(0,256).save(D/'icon.png')
if __name__=='__main__':write_assets()
