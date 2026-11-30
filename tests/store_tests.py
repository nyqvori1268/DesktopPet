"""Portable checks; not Windows SDK validation or Store certification."""
from pathlib import Path
import json,re,hashlib,tempfile,shutil,importlib.util
root=Path(__file__).resolve().parent.parent
spec=importlib.util.spec_from_file_location('validator',root/'tools/Validate-Store.py');validator=importlib.util.module_from_spec(spec);spec.loader.exec_module(validator)
expected={'name':'nyqvori1268.DesktopPet-','publisher':'CN=BC373215-0379-4233-BD59-678E1F73334B','publisherDisplayName':'nyqvori1268','displayName':'DesktopPet - 寵物鐘','family':'nyqvori1268.DesktopPet-_hv0fb76ej9ykc','storeId':'9PJX618SDX76'}
assert validator.IDENTITY==expected
assert 'VERSION 1.7.3' in (root/'CMakeLists.txt').read_text(encoding='utf-8')
# Synthetic staging exercises strict validation, including rejects. EXE is a
# placeholder here: actual PE checks and MakeAppx run only on Windows in CI.
with tempfile.TemporaryDirectory() as directory:
    stage=Path(directory)
    for name in validator.expected_files():
        dest=stage/name;dest.parent.mkdir(parents=True,exist_ok=True)
        if name=='AppxManifest.xml':continue
        source=root/('store/'+name if name.startswith('Assets/') else 'docs/'+name if name.startswith('privacy/') else name)
        if source.is_file():shutil.copyfile(source,dest)
        else:assert name=='DesktopPet.exe';dest.write_bytes(b'portable-validator-fixture')
    text=(root/'store/AppxManifest.xml.in').read_text(encoding='utf-8')
    replacements={'NAME':expected['name'],'PUBLISHER':expected['publisher'],'PUBLISHER_DISPLAY':expected['publisherDisplayName'],'DISPLAY':expected['displayName'],'VERSION':'1.7.3.0','MAX_VERSION_TESTED':'10.0.26100.0'}
    for key,value in replacements.items():text=text.replace('@'+key+'@',value)
    (stage/'AppxManifest.xml').write_text(text, encoding='utf-8')
    validator.validate(stage)
    for bad in ['config.json','Updater.exe','custom-pets/a.gif','secret.pfx','tests.exe','navigation/home.png']:
        path=stage/bad;path.parent.mkdir(exist_ok=True,parents=True);path.write_bytes(b'bad')
        try:validator.validate(stage);raise RuntimeError('unexpected package file accepted')
        except AssertionError:pass
        path.unlink()
    for old,new in [('nyqvori1268.DesktopPet-','nyqvori1268.DesktopPet'),('1.7.3.0','1.5.5.0'),('Enabled="false"','Enabled="true"'),('10.0.26100.0','10.0.20348.0')]:
        (stage/'AppxManifest.xml').write_text(text.replace(old,new), encoding='utf-8')
        try:validator.validate(stage);raise RuntimeError('wrong identity/version/startup/kernel accepted')
        except AssertionError:pass
    (stage/'AppxManifest.xml').write_text(text, encoding='utf-8')
    validator.validate(stage)
source='\n'.join(p.read_text(encoding='utf-8') for p in (root/'src').glob('*') if p.suffix in ['.cpp','.h'])
for forbidden in ['WinHttp','CryptProtectData','CryptUnprotectData','RegSetValue','RegDeleteValue','CertAdd','CertDelete','UpdateClient','UpdateHandoff','--recover-handoff','--restore-timer','--updated']:
    assert forbidden not in source,forbidden
store=(root/'src/store.cpp').read_text(encoding='utf-8');main=(root/'src/main.cpp').read_text(encoding='utf-8');about=(root/'src/about_window.h').read_text(encoding='utf-8');cmake=(root/'CMakeLists.txt').read_text(encoding='utf-8')
for token in ['ApplicationData::Current().LocalFolder()','GetCurrentPackageFamilyName','KF_FLAG_NO_PACKAGE_REDIRECTION','MOVEFILE_WRITE_THROUGH','FILE_FLAG_OPEN_REPARSE_POINT','info.nNumberOfLinks!=1','verifySource','StartupTask::GetAsync','startupMayEnable','RequestEnableAsync','task.Disable()']:
    assert token in store,token
assert 'requestStartupState(window,true)' in main and 'operation==2?512:0' in store
assert 'ms-windows-store://pdp/?ProductId=' in store and 'PET_STORE_ID' in store
assert 'openStore(w)' in about and 'openPrivacy(w)' in about and 'OpenStore' in main
assert 'WinHTTP' not in source and 'winhttp' not in cmake and 'crypt32' not in cmake and 'add_executable(Updater' not in cmake
assert 'MultiThreaded' in cmake and '/GS' in cmake and '/guard:cf' in cmake and '/HIGHENTROPYVA' in cmake
assert 'else self->preserveTimers=false' in main and 'self->persist();DestroyWindow(w)' in main
assert 'readConfig(locations,c,true)' in main and 'ENDSESSION_CLOSEAPP' in main and 'profileLock=std::make_unique<DataPathLock>' in main
baseline=json.loads((root/'tests/fixtures/store_asset_hashes.json').read_text(encoding='utf-8'))
actual={p.relative_to(root).as_posix() for p in (root/'assets').rglob('*') if p.is_file()}|{'data/dialogue.json'}
assert set(baseline)==actual
for name,digest in baseline.items():assert hashlib.sha256((root/name).read_bytes()).hexdigest()==digest,name
print(f'PASS Store routes, no updater/network/certificate/Run writes, protections, storage and {len(baseline)} unchanged original asset/data hashes')
