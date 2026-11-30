"""Structural regression checks supplement native execution; never GUI proof."""
from pathlib import Path
import re,json,hashlib
r=Path(__file__).resolve().parent.parent
read=lambda p:(r/p).read_text(encoding='utf-8')
s=read('src/settings_center.h');p=read('src/pet_preview.h');m=read('src/main.cpp');menu=read('src/pet_menu.h')
assert 'buildDesktopPetMenu(c,{Quick0,Profile0,Size,Opacity,Visibility,Top,Pass,OpenCenter,Exit},hasReminder()?&reminderIds:nullptr)' in m
assert 'self->menu(p,true)' in m and 'if(fromTray)' in m
assert 'if(window){ShowWindow(window,SW_RESTORE);SetForegroundWindow(window);return;}' in s
assert 'build(true);SetWindowTextW(status,tw(TextId::Saved))' in s
assert 'if(preserve)scroll=savedScroll' in s and 'restoredScroll(scroll,extent,int(view.bottom))' in s
assert 'CBS_OWNERDRAWFIXED|CBS_HASSTRINGS' in s and 'boundedComboWidth(width)' in s
assert 'footer,reinterpret_cast<HMENU>(INT_PTR(800+i))' in s
assert 'ChildPositionBatch' in s and 'SWP_NOCOPYBITS' in read('src/ui_theme.h') and 'ScrollWindowEx' not in s
assert 'g.SetClip(RectF' in s and 'r.bottom-px(id>=510?44:32)' in s
assert 'float(draft.scale)/300' not in s and 'previewPetExtent(centerPetScale,dpi)' in s
assert 'void playAction(){if(!previewSetup())' in s and 'scroll=0;layout();' in s
assert 'animationTimer();InvalidateRect(preview' in s and 'std::max(1u,petPreview.nextDelay())' in s
assert 'custom.frameAt(animate?t-started:0)' in p and 'for(auto&f:art.frames)' in p
assert 'stableBounds=clip().visibleBounds()' in p
assert 'HighQualityBicubic' not in p and 'if(animate&&key<16)' in p
icons=read('src/animal_icons.h');assert all(f'case {i}:' in icons for i in range(8))
assert 'Emoji' not in icons and 'Original MIT' in icons
chrome=read('src/native_ui_chrome.h');assert 'GetScrollBarInfo' in chrome and 'DefSubclassProc' in chrome and '!theme->contrast' in chrome
stress=read('tests/v170_windows_tests.cpp');assert 'pass<21' in stress and 'gdiBefore+8' in stress and 'userBefore+8' in stress and 'gdiCold+32' in stress and 'userCold+16' in stress and '[GDI TRACE]' in stress
assert len(re.findall(r'add_test\(NAME ',read('CMakeLists.txt')))==37
baseline=json.loads(read('tests/fixtures/store_asset_hashes.json'))
assert len(baseline)==246
for name,digest in baseline.items():assert hashlib.sha256((r/name).read_bytes()).hexdigest()==digest,name
print('PASS v171 exact menu routing, singleton drafts, retained state, footer ownership, clipped cards, native keyboard chrome,8 original icons, timing lifecycle and 238 preserved +8 navigation assets')
