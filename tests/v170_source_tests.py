"""Portable structure/resource checks, not a native GUI or performance result."""
from pathlib import Path
import re,json,hashlib
root=Path(__file__).resolve().parent.parent
read=lambda name:(root/name).read_text(encoding='utf-8')
center=read('src/settings_center.h');main=read('src/main.cpp');decoration=read('src/decoration.h');preview=read('src/decoration_preview.h');logic=read('src/appearance_logic.h');cmake=read('CMakeLists.txt')
for page in ['HomePage','PetsPage','CustomPage','TimersPage','DialoguePage','AppearancePage','GeneralPage','AboutPage']:assert 'TextId::'+page in center,page
for token in ['WS_OVERLAPPEDWINDOW','WM_GETMINMAXINFO','WM_DPICHANGED','WM_VSCROLL','WM_MOUSEWHEEL','WM_NCDESTROY','IsDialogMessageW','GCS_COMPSTR','ES_WANTRETURN']:
    assert token in center,token
assert 'for(int i=0;i<22' in center and 'for(int i=0;i<7' in center and 'for(int i=0;i<8' in center
assert '1100+i*4' in center and 'ImmNotifyIME' in center and 'captureDialogue()' in center
assert 'SetWindowSubclass' in center and 'RemoveWindowSubclass' in center and 'SWP_NOCOPYBITS' in read('src/ui_theme.h')
assert 'fontDpi==dpi&&fontLanguage==uiLanguage()' in center
assert 'if(!image||!(cached==style)' in preview and 'std::unique_ptr<Gdiplus::ImageAttributes>' in preview
assert 'private' not in logic.lower() # no signing inputs
for name in ['Paw','Love','Star','Cloud','Ribbon','Pixel','Royal','Sakura','Forest','Ocean','Moon']:assert 'Style'+name in read('src/i18n.h') and 'Bubble'+name in read('src/i18n.h')
for shape in ['AddBezier','AddPolygon','FillPolygon','FillEllipse','AddLine']:assert shape in decoration
assert 'else if(index==4)' in decoration and 'if(index==6)' in decoration and 'GraphicsPath path(FillModeWinding)' in decoration
assert 'MenuThumbnails' in main and 'buildDesktopPetMenu' in main and 'trackPetPopup(menuLayer,window,desktopTopmost(c.top,settingsOpen),m,p)' in main
assert 'void maintainZOrder(bool force=false){if(menuLayer.active())return;' in main
assert 'Nameplate::logicalHeight(dpi,c.appearance().nameplate)' in main
assert 'c.appearance().seconds*1000' in main and 'bubbleEnd=0' in main
assert 'SetWindowRgn(bubble' not in main and 'WS_EX_LAYERED|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"DesktopPetBubble"' in main
# Every referenced translation resolves, and catalog keys match enum order.
i18n=read('src/i18n.h');ids=[x.strip() for x in re.search(r'enum class TextId\{(.*?)\};',i18n,re.S)[1].split(',')][:-1]
rows=re.findall(r'^ \{"([^"\n]+)",',i18n,re.M);assert ids==rows
for folder in ['src','tests']:
    for path in (root/folder).glob('*'):
        if path.suffix in ['.h','.cpp']:
            for name in re.findall(r'TextId::(\w+)',path.read_text(encoding='utf-8')):assert name in ids or name=='Count',(path,name)
assert 'VERSION 1.7.6' in cmake and 'v170_native_center' in cmake and 'v170_appearance_settings' in cmake
assert {'assets/** -text','data/dialogue.json -text'} <= set(read('.gitattributes').splitlines())
print('PASS v170 native page routes/control lifecycle,7 actions/8 states/12+12 styles, translation order, draft/cache/menu guards and unchanged asset policy')
