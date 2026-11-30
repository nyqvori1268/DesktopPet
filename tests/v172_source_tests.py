"""Source guards complement, not replace, Windows raster/cache tests."""
from pathlib import Path
import re,json,hashlib
r=Path(__file__).resolve().parent.parent
read=lambda p:(r/p).read_text(encoding='utf-8')
n=read('src/nameplate.h');layout=read('src/nameplate_layout.h');dec=read('src/decoration.h');main=read('src/main.cpp');center=read('src/settings_center.h');bubble=read('src/bubble_renderer.h')
assert 'config.scale' not in n and 'cachedScale' not in n
assert 'nameplateMetrics(int dpi,' in layout and 'baseFont,10,24),dpi)' in layout
assert 'MulDiv(dpi,scale' not in dec and 'int scale=100' not in dec
assert 'Nameplate::logicalHeight(dpi,c.appearance().nameplate)' in main
assert 'if(themeChanged){nameplate.invalidate();bubbleRenderer.invalidate();}sizeChanged()' in main
assert 'spaceConstrained' in bubble and '!spaceConstrained&&height<=maximumHeight' in bubble
assert 'layoutPreviewGroup(' in center and 'preparePreview(' in center
assert 'constexpr float showcase=' not in center and 'petY=h-' not in center
assert 'previewPetExtent(draft.scale,dpi)' in center and 'GetClipBox' in center
for name in ['tests/v170_windows_tests.cpp','tests/v171_windows_tests.cpp']:
 s=read(name);assert 'pass<21' in s and '+8' in s and '[GDI TRACE]' in s
assert {'* text=auto','assets/** -text','data/dialogue.json -text'}<=set(read('.gitattributes').splitlines())
a=read('tools/Apply-Increment.ps1')
assert '--no-pager @args' in a and '$LASTEXITCODE -ne 0' in a
assert "if ($Mode -ne 'git-text') { throw" in a and 'hash-object "--path=$Relative"' in a
assert "'filter', 'working-tree-encoding'" in a and 'Canonical text content mismatch' in a
assert 'reset --hard' not in a and 'git clean' not in a
assert 'VERSION 1.7.3' in read('CMakeLists.txt')
baseline=json.loads(read('tests/fixtures/store_asset_hashes.json'));assert len(baseline)==246
for p,digest in baseline.items():assert hashlib.sha256((r/p).read_bytes()).hexdigest()==digest,p
print('PASS v172 independent raster keys/DPI-only geometry, measured centered preview, unchanged stress guards, strict Git normalization and246 exact assets')

menu=read('src/pet_menu.h');centerlogic=read('src/center_logic.h');theme=read('src/ui_theme.h')
assert 'visibility,top,pass,settings' in menu and 'ids.top,tw(c.top?TextId::DisableTopmost:TextId::EnableTopmost)' in menu
assert 'Visibility,Top,Pass,OpenCenter,Exit' in main and 'case Top:c.top=!c.top;applyTopmost();persist();break;' in main
assert 'if(id!=Top)lastInput=GetTickCount64()' in main
apply=main.split('void applyTopmost(){',1)[1].split('\n',1)[0]
for required in ['setWindowTopmost(window,c.top)','nameplate.setTopmost(c.top)','bubbleRenderer.setTopmost(bubble,c.top)','settingsCenter.topmostStatus(c.top)']:assert required in apply
for forbidden in ['clampPosition','SetForegroundWindow','action=','speech.clear','timers.']:assert forbidden not in apply
assert 'SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER' in theme
assert 'syncCenterTopmost(base,draft,enabled)' in center and 'if(!edited)draft.top=top' in centerlogic
print('PASS nine-entry dynamic topmost route,three-window no-move/no-focus band update and draft rebase guards')

apply_script=(r/"tools/Apply-Increment.ps1").read_text(encoding="utf-8")
assert 'if ($Head -ne $Base)' in apply_script and 'merge-base --is-ancestor $Base $Remote' in apply_script
assert '$Head -ne $Base -or $Remote -ne $Base' not in apply_script

assert "4bf76a6f10d1cec0b6589ff63b99a0de54fe0ace" in apply_script
assert "DesktopPet-1.7.3.patch" in apply_script and "DesktopPet-1.7.2.patch" not in apply_script
