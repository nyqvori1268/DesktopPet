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
assert 'previewPetExtent(centerPetScale,dpi)' in center and 'GetClipBox' in center
for name in ['tests/v170_windows_tests.cpp','tests/v171_windows_tests.cpp']:
 s=read(name);assert 'pass<21' in s and '+8' in s and '[GDI TRACE]' in s
assert {'* text=auto','assets/** -text','data/dialogue.json -text'}<=set(read('.gitattributes').splitlines())
a=read('tools/Apply-Increment.ps1')
assert '--no-pager @args' in a and '$LASTEXITCODE -ne 0' in a
assert "if ($Mode -ne 'git-text') { throw" in a and 'hash-object "--path=$Relative"' in a
assert "'filter', 'working-tree-encoding'" in a and 'Canonical text content mismatch' in a
assert 'reset --hard' not in a and 'git clean' not in a
assert 'VERSION 1.7.6' in read('CMakeLists.txt')
baseline=json.loads(read('tests/fixtures/store_asset_hashes.json'));assert len(baseline)==246
for p,digest in baseline.items():assert hashlib.sha256((r/p).read_bytes()).hexdigest()==digest,p
print('PASS v172 independent raster keys/DPI-only geometry, measured centered preview, unchanged stress guards, strict Git normalization and246 exact assets')

menu=read('src/pet_menu.h');centerlogic=read('src/center_logic.h');theme=read('src/ui_theme.h')
assert 'visibility,top,pass,settings' in menu and 'ids.top,tw(c.top?TextId::DisableTopmost:TextId::EnableTopmost)' in menu
assert 'Visibility,Top,Pass,OpenCenter,Exit' in main and 'case Top:c.top=!c.top;applyTopmost();persist();break;' in main
assert 'if(id!=Top)lastInput=GetTickCount64()' in main
apply=main.split('void applyTopmost(){',1)[1].split('\n',1)[0]
for required in ['setWindowTopmost(window,desktopTopmost(c.top,settingsOpen))','nameplate.setTopmost(desktopTopmost(c.top,settingsOpen))','bubbleRenderer.setTopmost(bubble,desktopTopmost(c.top,settingsOpen))','settingsCenter.topmostStatus(c.top)']:assert required in apply
for forbidden in ['clampPosition','SetForegroundWindow','action=','speech.clear','timers.']:assert forbidden not in apply
assert 'SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER' in theme
assert 'syncCenterTopmost(base,draft,enabled)' in center and 'if(!edited)draft.top=top' in centerlogic
print('PASS nine-entry dynamic topmost route,three-window no-move/no-focus band update and draft rebase guards')

apply_script=(r/"tools/Apply-Increment.ps1").read_text(encoding="utf-8")
assert 'if ($Head -ne $Base)' in apply_script and 'merge-base --is-ancestor $Base $Remote' in apply_script
assert '$Head -ne $Base -or $Remote -ne $Base' not in apply_script

assert "80bb45c1b7f7bdd5cf472960bc9ecf8e2bed4e3c" in apply_script
assert "DesktopPet-1.7.6.patch" in apply_script and "DesktopPet-1.7.2.patch" not in apply_script

# v1.7.4: content-only scrolling, buffered complete owner draw and Apply-only sizing.
wheel=center.split('if((m==WM_VSCROLL||m==WM_MOUSEWHEEL)',1)[1].split('if(m==WM_GETMINMAXINFO)',1)[0]
assert 'positionContent();' in wheel and 'layout();' not in wheel
moving=center.split('void positionContent()',1)[1].split('void refreshStatus()',1)[0]
assert 'RDW_ALLCHILDREN' in moving and 'RedrawWindow(window' not in moving and 'footer' not in moving and 'nav[' not in moving
assert 'auto buffered=*item' in center and 'drawItem(&buffered);BitBlt' in center and 'catch(...){release();throw;}' in center
assert 'if(preview&&id!=121&&id!=124)' in center and 'boundedPetSliderWidth(body-112)' in center
assert 'draft.opacity' not in center.split('void paintPreview(',1)[1].split('void drawItem(',1)[0]
assert 'previewPetExtent(draft.scale' not in center
assert 'appendReminderMenu' in main and 'hasReminder()?&reminderIds:nullptr' in main
assert 'c.timers.acknowledge(now())' in main

# Native animation evidence must be recorded after actual drawing and presentation.
preview=read('src/pet_preview.h');native=read('tests/v171_windows_tests.cpp')
assert 'std::optional<size_t> draw' in preview and 'return index;' in preview
paint=center.split('void paintPreview(',1)[1].split('void drawItem(',1)[0]
assert paint.index('paintedFrame=petPreview.draw')<paint.index('submitted=output.DrawImage')<paint.index('renderedFrame=*paintedFrame')
assert '++previewPaints;renderedFrame=petPreview.frame()' not in paint
assert "tracePreview('T')" in center and "tracePreview('P',*paintedFrame)" in center
assert 'seen.size()==4' in native and 'center.testTimerTicks()>=4' in native and 'loop' in native
assert 'constexpr ULONGLONG timeout=5000' in native and 'MsgWaitForMultipleObjectsEx' in native
assert 'if(pass==0)observeAnimation(reused,action,paints)' in native and 'action<7' in native
assert 'GetTickCount64()+530' not in native and 'seen.insert(reused.testRenderedFrame())' not in native

# Fullscreen changes must retain all animation observation and existing UI behavior.
full=read('src/fullscreen.h');desktop=read('src/desktop_ui_logic.h')
for api in ['DWMWA_EXTENDED_FRAME_BOUNDS','DWMWA_CLOAKED','ClientToScreen','GetWindowRect','GetMonitorInfoW','IsIconic','IsWindowVisible']:assert api in full
assert 'fullscreenCovers(client,petMonitor,0)' in desktop
assert 'EVENT_OBJECT_LOCATIONCHANGE' in main and 'if(geometryHook)UnhookWinEvent(geometryHook)' in main
assert 'self->visibilityPending=true;if(!PostMessageW' in main and 'self->visibilityPending=false;self->visibility()' in main
visibility=main.split('void visibility(){',1)[1].split('void tick()',1)[0]
assert visibility.index('fullscreenHidden=c.autoHide&&isFullscreen()')<visibility.index('maintainZOrder(was)')
assert 'pid==GetCurrentProcessId()' in main and 'manualHidden||fullscreenHidden' in main
assert 'ShowWindow(window,SW_HIDE);ShowWindow(bubble,SW_HIDE);nameplate.hide()' in visibility
assert 'SetTimer(window,1,1000,nullptr)' in main
assert 'center.testTimerTicks()>=4' in native and 'seen.size()==4' in native

# Parent-committed geometry and all-or-nothing deferred positioning fallback.
assert 'ChildPositionBatch frameBatch(window,11)' in center and 'ChildPositionBatch footerBatch(footer,4)' in center
assert center.index('frameResult=frameBatch.commit()')<center.index('GetClientRect(content,&contentClient)')<center.index('ChildPositionBatch footerBatch')
assert 'ChildPositionBatch batch(content,items.size()+1)' in center
assert 'fallbackAttempts' in theme and 'for(auto&m:moves)' in theme and 'batch=nullptr;fallback();return result;' in theme
assert 'api.end(batch)' in theme and 'if(!result.endOk)' in theme and 'sameParent' in theme
for path in ['src/settings_center.h','src/form.h','src/timer_window.h']:assert 'BeginDeferWindowPos(' not in read(path) and 'EndDeferWindowPos(' not in read(path)
for detail in ['begin_error','defer_error','end_error','preview.intersection.content','invalidate_result','clip_type','drawitem_count','last_paint_complete']:assert detail in center
assert 'testDumpLayout(std::cerr)' in native and 'for(int stage:{1,2,3})' in native

assert 'hooks.visibility=[&](bool open){settingsOpen=open;applyTopmost();}' in main
assert 'callbacks.visibility(true)' in center and 'callbacks.visibility(false)' in center
assert 'keepPetBelowSettings(' in theme and 'keepBelowSettings();' in main
assert 'sliderControlStyle' in center and 'sliderControlStyle' in read('src/scale_window.h')
assert 'TBS_NOTICKS' in theme and 'TBS_AUTOTICKS' not in center and 'TBS_AUTOTICKS' not in read('src/scale_window.h')
assert 'put(536+n*3,m,row+30,boundedPetSliderWidth(body-112),34)' in center
assert 'put(537+n*3,m+12+boundedPetSliderWidth(body-112),row+30,68,30)' in center
