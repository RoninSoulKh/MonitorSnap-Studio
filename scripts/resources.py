"""Native PE icon and version resources."""
from pe import pack, writecoff
def icon_obj(out, version, filename, setup=False):
 from make_icons import resource_image
 icons={}; groups={}; ident=1
 for i in range(5):
  sizes=[16,24,32,48] if i==4 else [16,24,32,48,64,128,256]
  entries=[]
  for size in sizes:
   data=resource_image(i,size);icons[ident]=data;entries.append(pack('BBBBHHIH',size%256,size%256,0,0,1,32,len(data),ident));ident+=1
  groups[i+1]=pack('HHH',0,1,len(entries))+b''.join(entries)
 def pad4(b):return b+b'\0'*((-len(b))%4)
 def vblock(key,value=b'',kind=0,children=()):
  keybytes=(key+'\0').encode('utf-16le')
  vlen=len(value)//2 if kind==1 else len(value)
  result=pad4(pack('HHH',0,vlen,kind)+keybytes)+value
  for child in children:result=pad4(result)+child
  return pack('H',len(result))+result[2:]
 def vs(key,value):return vblock(key,(value+'\0').encode('utf-16le'),1)
 major,minor,patch,build=map(int,version.split('.'))
 ms=(major<<16)|minor;ls=(patch<<16)|build
 fixed=pack('13I',0xFEEF04BD,0x10000,ms,ls,ms,ls,0x3f,0,0x40004,1,0,0,0)
 table=vblock('040904B0',kind=1,children=[vs(k,v) for k,v in [('FileDescription','MonitorSnap Studio Setup' if setup else 'MonitorSnap Studio'),('FileVersion',version),('ProductName','MonitorSnap Studio'),('ProductVersion',version),('OriginalFilename',filename),('InternalName','MonitorSnapSetup' if setup else 'MonitorSnap')]])
 version=vblock('VS_VERSION_INFO',fixed,children=[vblock('StringFileInfo',kind=1,children=[table]),vblock('VarFileInfo',kind=1,children=[vblock('Translation',pack('HH',0x409,1200))])])
 # Numeric PE resource tree: type -> ID -> language -> data entry.
 tree={3:icons,14:groups,16:{1:version}}
 r=bytearray();rel=[];blobs=[]
 def alloc(n):
  pos=len(r);r.extend(b'\0'*n);return pos
 def directory(entries):
  pos=alloc(16+8*len(entries));r[pos:pos+16]=pack('IIHHHH',0,0,0,0,0,len(entries))
  for j,(ident,target) in enumerate(sorted(entries.items())):
   if isinstance(target,dict):off=directory(target)|0x80000000
   else:off=alloc(16);blobs.append((off,target))
   at=pos+16+j*8;r[at:at+8]=pack('II',ident,off)
  return pos
 directory({kind:{ident:{1033:blob} for ident,blob in ids.items()} for kind,ids in tree.items()})
 for entry,blob in blobs:
  while len(r)%4:r.append(0)
  pos=len(r);r.extend(blob);r[entry:entry+16]=pack('IIII',pos,len(blob),0,0);rel.append(pack('IIH',entry,0,3))
 sym=b'.rsrc\0\0\0'+pack('IhHBB',0,1,0,3,0)
 writecoff(out,[(b'.rsrc',r,len(r),b''.join(rel),0x40300040)],sym,bytearray(4))
