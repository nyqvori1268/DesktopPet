"""Bounded stdlib PNG decoding, integrity and embedded-resource source contract."""
from pathlib import Path
import struct,zlib,hashlib,json,re
r=Path(__file__).resolve().parent.parent
meta=json.loads((r/'docs/NAVIGATION_ICONS.json').read_text(encoding='utf-8'))
baseline=json.loads((r/'tests/fixtures/store_asset_hashes.json').read_text(encoding='utf-8'))
assert len(baseline)==246 and len({p for p in baseline if not p.startswith('assets/icons/navigation/')})==238
seen=set();total=0
for page,record in enumerate(meta['icons']):
 assert record['page_id']==page and record['resource_id']==501+page
 path=r/record['path'];data=path.read_bytes();assert hashlib.sha256(data).hexdigest()==record['sha256']==baseline[record['path']]
 assert len(data)==record['bytes']<20*1024 and data[:8]==b'\x89PNG\r\n\x1a\n';total+=len(data)
 pos=8;compressed=bytearray();tags=[]
 while pos<len(data):
  assert pos+12<=len(data);n=struct.unpack_from('>I',data,pos)[0];assert n<=len(data)-pos-12
  tag=data[pos+4:pos+8];body=data[pos+8:pos+8+n];assert zlib.crc32(tag+body)&0xffffffff==struct.unpack_from('>I',data,pos+8+n)[0];tags.append(tag)
  if tag==b'IHDR':assert struct.unpack('>IIBBBBB',body)==(96,96,8,6,0,0,0)
  if tag==b'IDAT':compressed+=body
  pos+=n+12
 assert tags[0]==b'IHDR' and tags[-1]==b'IEND' and tags.count(b'IHDR')==1 and pos==len(data)
 inflater=zlib.decompressobj();raw=inflater.decompress(compressed,96*(96*4+1)+1);assert inflater.eof and not inflater.unused_data and len(raw)==96*(96*4+1)
 previous=bytearray(384);pixels=bytearray()
 def paeth(a,b,c):
  p=a+b-c;pa,pb,pc=abs(p-a),abs(p-b),abs(p-c);return a if pa<=pb and pa<=pc else b if pb<=pc else c
 for y in range(96):
  at=y*385;mode=raw[at];assert mode in range(5);row=bytearray(raw[at+1:at+385])
  for i in range(384):
   a=row[i-4] if i>=4 else 0;b=previous[i];c=previous[i-4] if i>=4 else 0
   row[i]=(row[i]+(0 if mode==0 else a if mode==1 else b if mode==2 else (a+b)//2 if mode==3 else paeth(a,b,c)))&255
  pixels+=row;previous=row
 alpha=pixels[3::4];assert min(alpha)==0 and max(alpha)==255 and alpha[0]==0 and alpha[-1]==0
 occupied=[(i%96,i//96) for i,a in enumerate(alpha) if a];box=[min(x for x,y in occupied),min(y for x,y in occupied),max(x for x,y in occupied)+1,max(y for x,y in occupied)+1];assert box==record['alpha_bounds']
 digest=hashlib.sha256(pixels).hexdigest();assert digest not in seen;seen.add(digest)
 assert f'{501+page} RCDATA "@CMAKE_CURRENT_SOURCE_DIR@/{record["path"]}"' in (r/'src/navigation.rc.in').read_text()
 print(record['original'],'->',path.name,'96x96 RGBA',len(data),'bytes alpha',box,record['sha256'])
assert total==meta['total_bytes']==89802 and total<160*1024
header=(r/'src/navigation_icons.h').read_text();center=(r/'src/settings_center.h').read_text();cmake=(r/'CMakeLists.txt').read_text();package=(r/'tools/Package-Store.ps1').read_text()
pairs=re.findall(r'\{(\d+),"([^"]+)","([0-9a-f]{64})"\}',header)
assert pairs==[(str(x['resource_id']),Path(x['path']).name,x['sha256']) for x in meta['icons']]
assert 'SetTimer' not in header and 'readBytes' not in header
assert 'if(loaded)return;loaded=true;' in header and 'std::array<Entry,8>cache' in header and 'catch(...)' in header
assert 'sha256(std::vector<unsigned char>(bytes,bytes+size))!=expected' in header
assert 'WrapModeTileFlipXY' in header and 'drawAnimalIcon(dc,page' in header and 'ColorMatrix' not in header
assert 'navigation.load(app)' in center and 'navigation.clear()' in center and 'navigation.draw(item->hDC,id-100,px(12),(r.bottom-px(24))/2,px(24),navInk)' in center
assert 'navigation.rc' in cmake and 'v172_native_navigation' in cmake and 'v172_navigation_tests.exe' in package and package.count('--resources-only')==2
print('PASS eight unique original RGBA PNGs,CRC/alpha/bounds,246 hashes,fixed page resources,one-load cache,vector fallback and staged/unpacked verification; total',total,'bytes')
