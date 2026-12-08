"""Cross-build a normal Windows GUI PE with GNU ld. No runtime wrapper."""
import struct as s, subprocess as sp, pathlib as p
def pack(fmt,*x):return s.pack('<'+fmt,*x)
def elf_to_coff(src,out):
 b=src.read_bytes(); e=s.unpack_from('<16sHHIQQQIHHHHHH',b); sh=[s.unpack_from('<IIQQQQIIQQ',b,e[6]+i*e[11]) for i in range(e[12])]
 def raw(i):return b[sh[i][4]:sh[i][4]+sh[i][5]]
 def cstr(t,i):return t[i:].split(b'\0',1)[0]
 names=[cstr(raw(e[13]),x[0]) for x in sh]
 keep=[i for i,x in enumerate(sh) if x[1] in (1,8) and x[2]&2]
 secmap={idx:j+1 for j,idx in enumerate(keep)}
 sy=next(i for i,x in enumerate(sh) if x[1]==2); st=raw(sh[sy][6]); symbols=[s.unpack_from('<IBBHQQ',raw(sy),i) for i in range(0,len(raw(sy)),24)]
 strings=bytearray(b'\0'*4)
 def name8(n):
  if len(n)<=8:return n.ljust(8,b'\0')
  off=len(strings);strings.extend(n+b'\0');return pack('II',0,off)
 cmap={};tab=bytearray()
 for i,(nm,info,oth,sec,val,size) in enumerate(symbols):
  if i==0 or (sec not in secmap and sec!=0):continue
  n=cstr(st,nm) or (names[sec] if sec in secmap else b'undefined')
  cmap[i]=len(tab)//18
  tab.extend(name8(n)+pack('IhHBB',val,secmap.get(sec,0),0x20 if info&15==2 else 0,2 if (info>>4 or sec==0) else 3,0))
 sections=[]
 for i in keep:
  x=sh[i];data=bytearray(raw(i)) if x[1]!=8 else bytearray(); rel=[]
  for j,z in enumerate(sh):
   if z[1]!=4 or z[7]!=i:continue
   for off in range(0,len(raw(j)),24):
    addr,inf,add=s.unpack_from('<QQq',raw(j),off); typ=inf&0xffffffff;sym=inf>>32
    if typ in (2,4):t=4;add+=4;size=4
    elif typ==1:t=1;size=8
    elif typ in (10,11):t=2;size=4
    else:raise ValueError((typ,addr))
    data[addr:addr+size]=(add%(1<<(size*8))).to_bytes(size,'little')
    rel.append(pack('IIH',addr,cmap[sym],t))
  n=names[i]; newname=b'.rdata' if n.startswith(b'.rodata') else b'.data' if n.startswith(b'.data') else n[:8]
  flags=0x60000020 if x[2]&4 else (0xc0000080 if x[1]==8 else 0xc0000040 if x[2]&1 else 0x40000040)
  flags|=(min(14,x[8].bit_length())<<20)
  sections.append((newname,data,x[5],b''.join(rel),flags))
 return writecoff(out,sections,tab,strings)
def writecoff(out,sections,tab,strings):
 pos=20+40*len(sections);heads=[];body=bytearray()
 for name,data,size,rel,flags in sections:
  rawptr=pos if data else 0;body.extend(data);pos+=len(data)
  relptr=pos if rel else 0;body.extend(rel);pos+=len(rel)
  heads.append(name.ljust(8,b'\0')+pack('IIIIIIHHI',0,0,size,rawptr,relptr,0,len(rel)//10,0,flags))
 strings[:4]=pack('I',len(strings));out.write_bytes(pack('HHIIIHH',0x8664,len(sections),0,pos,len(tab)//18,0,0)+b''.join(heads)+body+tab+strings)
