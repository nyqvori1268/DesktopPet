"""Executes the actual PowerShell verifier, with LF/CRLF positives and corruptions."""
from pathlib import Path
import subprocess,tempfile,sys,hashlib
r=Path(__file__).resolve().parent.parent
pwsh=sys.argv[1]
checks=0
def run(args,cwd=None):
 p=subprocess.run(args,cwd=cwd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 if p.returncode:raise RuntimeError(p.stdout)
 return p.stdout.strip()
with tempfile.TemporaryDirectory(prefix='DesktopPet-v172-apply-') as temp:
 root=Path(temp);repo=root/'repo';package=root/'package';repo.mkdir();package.mkdir();run(['git','--no-pager','init','--quiet',str(repo)])
 attributes='* text=auto\n*.bin -text\nexact.txt -text\n*.png -text\n'
 (repo/'.gitattributes').write_text(attributes)
 text='繁體中文 English 日本語\nsecond line\n'.encode();binary=b'GIF\x00\r\nbytes\r\n';exact=b'exact\r\n'
 content={'text.txt':(text,'git-text'),'sample.bin':(binary,'binary'),'exact.txt':(exact,'binary'),'home.png':((r/'assets/icons/navigation/home.png').read_bytes(),'binary')}
 rows=[]
 for name,(data,mode) in content.items():
  (repo/name).write_bytes(data);blob=run(['git','--no-pager','hash-object','--path='+name,'--',name],repo)
  rows.append('\t'.join([name,'A',hashlib.sha256(data).hexdigest(),mode,blob]))
 (package/'FILES.txt').write_text('\n'.join(rows)+'\n')
 def verify(ok,label):
  global checks
  p=subprocess.run([pwsh,'-NoLogo','-NoProfile','-File',str(r/'tools/Apply-Increment.ps1'),'-Repository',str(repo),'-PackageDirectory',str(package),'-VerifyOnly'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  if (p.returncode==0)!=ok:raise RuntimeError(label+'\n'+p.stdout)
  print(('ACCEPT ' if ok else 'REJECT ')+label);checks+=1
 verify(True,'exact LF text and byte-identical binary')
 (repo/'text.txt').write_bytes(text.replace(b'\n',b'\r\n'));verify(True,'legal CRLF normalized by Git attributes')
 (repo/'text.txt').write_bytes(text.replace(b'\n',b'\r'));verify(False,'CR-only is not a blanket newline exemption')
 (repo/'text.txt').write_bytes(text+b' ');verify(False,'real whitespace/content change')
 (repo/'text.txt').write_bytes(b'\xef\xbb\xbf'+text);verify(False,'unexpected BOM is real content')
 (repo/'text.txt').write_bytes(text);(repo/'sample.bin').write_bytes(binary.replace(b'\r\n',b'\n'));verify(False,'binary EOL change requires exact SHA256')
 (repo/'sample.bin').write_bytes(binary);(repo/'home.png').write_bytes(content['home.png'][0].replace(b'\r\n',b'\n'));verify(False,'actual PNG signature EOL change must fail SHA256');(repo/'home.png').write_bytes(content['home.png'][0]);(repo/'exact.txt').write_bytes(b'exact\n');verify(False,'explicit -text cannot use normalization fallback')
 (repo/'exact.txt').write_bytes(exact);(repo/'text.txt').write_bytes(text.replace(b'\n',b'\r\n'));(repo/'.gitattributes').write_text(attributes+'text.txt filter=unsupported\n');verify(False,'custom clean filter rejected')
 (repo/'.gitattributes').write_text(attributes+'text.txt -text\n');verify(False,'changed attributes cannot allow text exemption')
 (repo/'.gitattributes').write_text(attributes);(repo/'text.txt').write_bytes(text);verify(True,'valid state restored')
 print('PASS',checks,'actual PowerShell normalization positive/negative cases; no commits created')
