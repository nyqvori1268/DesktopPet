"""Validate staged or MakeAppx-unpacked product. SDK schema validation remains mandatory."""
from pathlib import Path
import sys,json,re,xml.etree.ElementTree as E,struct,zlib
root=Path(__file__).resolve().parent.parent
IDENTITY=json.loads((root/'store/identity.json').read_text(encoding='utf-8'))
def expected_files():
    names={'DesktopPet.exe','data/dialogue.json','LICENSE','THIRD_PARTY_NOTICES.md','AppxManifest.xml'}
    names|={f'privacy/{lang}.md' for lang in ['zh-TW','en-US','ja-JP']}
    names|={f'Assets/{name}{suffix}.png' for name in ['StoreLogo','Square44x44Logo','Square150x150Logo'] for suffix in ['','.scale-200','.scale-400']}
    return names

def validate(folder,unpacked=False):
    folder=Path(folder)
    version=re.search(r'project\(DesktopPet VERSION (\d+\.\d+\.\d+)',(root/'CMakeLists.txt').read_text(encoding='utf-8'))[1]+'.0'
    manifest=E.parse(folder/'AppxManifest.xml').getroot()
    ns={'f':'http://schemas.microsoft.com/appx/manifest/foundation/windows10','d':'http://schemas.microsoft.com/appx/manifest/desktop/windows10','u':'http://schemas.microsoft.com/appx/manifest/uap/windows10','r':'http://schemas.microsoft.com/appx/manifest/foundation/windows10/restrictedcapabilities'}
    i=manifest.find('f:Identity',ns)
    assert i.attrib==dict(Name=IDENTITY['name'],Publisher=IDENTITY['publisher'],Version=version,ProcessorArchitecture='x64')
    props=manifest.find('f:Properties',ns)
    assert props.find('f:DisplayName',ns).text==IDENTITY['displayName']
    assert props.find('f:PublisherDisplayName',ns).text==IDENTITY['publisherDisplayName']
    dep=manifest.find('f:Dependencies/f:TargetDeviceFamily',ns)
    assert dep.get('Name')=='Windows.Desktop' and dep.get('MinVersion')=='10.0.22000.0'
    assert re.fullmatch(r'10\.0\.\d+\.\d+',dep.get('MaxVersionTested',''))
    assert tuple(map(int,dep.get('MaxVersionTested').split('.'))) >= (10,0,22000,0)
    app=manifest.find('f:Applications/f:Application',ns)
    assert app.get('Executable')=='DesktopPet.exe' and app.get('EntryPoint')=='Windows.FullTrustApplication'
    task=app.find('f:Extensions/d:Extension/d:StartupTask',ns)
    assert task is not None and task.get('TaskId')=='DesktopPetStartup' and task.get('Enabled')=='false'
    caps=manifest.find('f:Capabilities',ns)
    assert len(caps)==1 and caps[0].tag=='{'+ns['r']+'}Capability' and caps[0].get('Name')=='runFullTrust'
    actual=set()
    for p in folder.rglob('*'):
        assert not p.is_symlink(),p
        if p.is_file():actual.add(p.relative_to(folder).as_posix())
    expected=expected_files()
    extras={'AppxBlockMap.xml','[Content_Types].xml','AppxSignature.p7x','AppxMetadata/CodeIntegrity.cat'} if unpacked else set()
    assert expected<=actual and actual-expected<=extras,(expected-actual,actual-expected-extras)
    for name in expected:
        assert (folder/name).stat().st_size>0,name
    for stem,base in [('StoreLogo',50),('Square44x44Logo',44),('Square150x150Logo',150)]:
        for suffix,scale in [('',1),('.scale-200',2),('.scale-400',4)]:
            b=(folder/f'Assets/{stem}{suffix}.png').read_bytes()
            assert b[:8]==b'\x89PNG\r\n\x1a\n'
            assert struct.unpack_from('>IIBB',b,16)==(base*scale,base*scale,8,6)
            pos=8
            while pos<len(b):
                n=struct.unpack_from('>I',b,pos)[0];tag=b[pos+4:pos+8];data=b[pos+8:pos+8+n]
                assert pos+n+12<=len(b) and zlib.crc32(tag+data)&0xffffffff==struct.unpack_from('>I',b,pos+8+n)[0]
                pos+=n+12
            assert pos==len(b)
    print('PASS Store identity/version, Win32 entry, explicit StartupTask, capability, assets and exact content allowlist')
if __name__=='__main__':
    validate(sys.argv[1],'--unpacked' in sys.argv[2:])
