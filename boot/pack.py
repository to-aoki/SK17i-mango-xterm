import hashlib,struct,pathlib
read=lambda f:pathlib.Path(f).read_bytes()
k,r=read('zImage'),read('ramdisk.gz')
assert k[36:40]==bytes.fromhex('18286f01')
def page(b): return b+b'\0'*(-len(b)%2048)
digest=hashlib.sha1()
for part in (k,r,b''):
    digest.update(part+struct.pack('<I',len(part)))
args=b'console=tty0 noinitrd rdinit=/init panic=10'
h=struct.pack('<8s10I16s512s32s1024s',b'ANDROID!',len(k),0x208000,len(r),0x1200000,0,0x1100000,0x200100,2048,0,0,b'',args,digest.digest(),b'')
pathlib.Path('mango.img').write_bytes(page(h)+page(k)+page(r))
