#pragma once
#include "platform.h"
#include "desktop_ui_logic.h"
#include <dwmapi.h>
namespace pet {
inline HWND fullscreenRoot(HWND window){return window?GetAncestor(window,GA_ROOT):nullptr;}
// Filter location events before queuing work: browser child/video activity is irrelevant.
inline bool fullscreenRecheckEvent(DWORD event,HWND changed,LONG object,LONG child,HWND foreground){
 if(!changed)return false;
 if(event==EVENT_SYSTEM_FOREGROUND)return true;
 return event==EVENT_OBJECT_LOCATIONCHANGE&&object==OBJID_WINDOW&&child==CHILDID_SELF&&changed==fullscreenRoot(foreground);
}
// Geometry probe only. App excludes its own process before calling this function.
inline bool fullscreenOnPetMonitor(HWND candidate,HWND pet){
 auto window=fullscreenRoot(candidate);if(!window||!pet||window==pet||window==GetShellWindow()||window==GetDesktopWindow()||!IsWindowVisible(window)||IsIconic(window))return false;
 wchar_t name[128]{};if(!GetClassNameW(window,name,128)||!wcscmp(name,L"Progman")||!wcscmp(name,L"WorkerW")||wcsstr(name,L"TrayWnd"))return false;
 DWORD cloaked=0;if(SUCCEEDED(DwmGetWindowAttribute(window,DWMWA_CLOAKED,&cloaked,sizeof(cloaked)))&&cloaked)return false;
 MONITORINFO foreign{sizeof(foreign)},own{sizeof(own)};if(!GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&foreign)||!GetMonitorInfoW(MonitorFromWindow(pet,MONITOR_DEFAULTTONEAREST),&own))return false;
 RECT raw{},client{};if(!GetWindowRect(window,&raw)||!GetClientRect(window,&client))return false;
 POINT top{client.left,client.top},bottom{client.right,client.bottom};if(!ClientToScreen(window,&top)||!ClientToScreen(window,&bottom))return false;client={top.x,top.y,bottom.x,bottom.y};if(client.right<=client.left||client.bottom<=client.top)return false;
 auto rect=[](RECT value){return UiRect{int(value.left),int(value.top),int(value.right-value.left),int(value.bottom-value.top)};};
 auto style=GetWindowLongPtrW(window,GWL_STYLE);auto check=[&](RECT frame){return fullscreenOnPetMonitor(rect(frame),rect(foreign.rcMonitor),rect(own.rcMonitor),IsZoomed(window)!=FALSE,(style&(WS_CAPTION|WS_THICKFRAME))!=0,true,rect(client));};
 RECT frame{};if(FAILED(DwmGetWindowAttribute(window,DWMWA_EXTENDED_FRAME_BOUNDS,&frame,sizeof(frame)))||frame.right<=frame.left||frame.bottom<=frame.top)return check(raw);
 if(check(frame))return true;
 // Retained browser styles can produce stale/inset DWM borders. Raw bounds are
 // accepted only with independent, exact client-area coverage of the pet monitor.
 return fullscreenCovers(rect(client),rect(own.rcMonitor),0)&&check(raw);
}
}
