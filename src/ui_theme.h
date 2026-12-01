#pragma once
#include "platform.h"
#include <commctrl.h>
#include <atomic>
#include <dwmapi.h>
#include <uxtheme.h>
namespace pet {
inline std::wstring controlText(HWND control){int length=GetWindowTextLengthW(control);std::wstring text(size_t(length)+1,0);GetWindowTextW(control,text.data(),length+1);text.resize(length);return text;}
// A transaction owns every requested position so any failure can replay ALL of it.
struct ChildPositionApis{decltype(&::BeginDeferWindowPos)begin=::BeginDeferWindowPos;decltype(&::DeferWindowPos)defer=::DeferWindowPos;decltype(&::EndDeferWindowPos)end=::EndDeferWindowPos;decltype(&::SetWindowPos)set=::SetWindowPos;};
struct ChildPositionResult{HWND parent=nullptr;size_t requested=0,changed=0;bool sameParent=true,beginTried=false,beginOk=false,deferTried=false,deferOk=true,endTried=false,endOk=false,fallback=false;DWORD beginError=0,deferError=0,endError=0,fallbackError=0;size_t fallbackAttempts=0,fallbackFailures=0;};
class ChildPositionBatch{
 struct Move{HWND child;int x,y,w,h;};HWND parent;ChildPositionApis api;std::vector<Move>moves;
 static bool unchanged(const Move&m){RECT r{};if(!GetWindowRect(m.child,&r))return false;SetLastError(0);auto mapped=MapWindowPoints(nullptr,GetParent(m.child),reinterpret_cast<POINT*>(&r),2);if(!mapped&&GetLastError())return false;return r.left==m.x&&r.top==m.y&&r.right-r.left==m.w&&r.bottom-r.top==m.h;}
public:
 static constexpr UINT flags=SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOREDRAW|SWP_NOCOPYBITS;
 explicit ChildPositionBatch(HWND owner,size_t reserve=0,ChildPositionApis calls={}):parent(owner),api(calls){moves.reserve(reserve);}
 void add(HWND child,int x,int y,int w,int h){if(child)moves.push_back({child,x,y,w,h});}
 ChildPositionResult commit(){ChildPositionResult result;result.parent=parent;result.requested=moves.size();for(auto&m:moves){if(GetParent(m.child)!=parent)result.sameParent=false;if(!unchanged(m))++result.changed;}
  auto fallback=[&]{result.fallback=true;for(auto&m:moves){++result.fallbackAttempts;SetLastError(0);if(!api.set(m.child,nullptr,m.x,m.y,m.w,m.h,flags)){++result.fallbackFailures;if(!result.fallbackError)result.fallbackError=GetLastError();}}};
  if(!result.sameParent){result.deferOk=false;result.deferError=ERROR_INVALID_PARAMETER;fallback();return result;}
  if(!result.changed)return result;
  result.beginTried=true;SetLastError(0);HDWP batch=api.begin(int(result.changed));result.beginOk=batch!=nullptr;if(!batch){result.beginError=GetLastError();fallback();return result;}
  for(auto&m:moves){if(unchanged(m))continue;result.deferTried=true;SetLastError(0);auto next=api.defer(batch,m.child,nullptr,m.x,m.y,m.w,m.h,flags);if(!next){result.deferOk=false;result.deferError=GetLastError();batch=nullptr;fallback();return result;}batch=next;}
  result.endTried=true;SetLastError(0);result.endOk=api.end(batch)!=FALSE;if(!result.endOk){result.endError=GetLastError();fallback();}return result;
 }
};
inline void positionChild(ChildPositionBatch&batch,HWND child,int x,int y,int w,int h){batch.add(child,x,y,w,h);}

inline bool windowAbove(HWND first,HWND second){for(auto w=GetTopWindow(nullptr);w;w=GetWindow(w,GW_HWNDNEXT)){if(w==first)return true;if(w==second)return false;}return false;}
// Keep the native settings window above the pet group without activation or timers.
inline void keepPetBelowSettings(HWND center,HWND body,HWND plate,HWND bubble){if(!center)return;bool above=windowAbove(bubble,plate);HWND layers[]{body,above?plate:bubble,above?bubble:plate};for(auto layer:layers)if(layer&&windowAbove(layer,center))SetWindowPos(layer,center,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER);}
inline constexpr DWORD sliderControlStyle=WS_TABSTOP|TBS_HORZ|TBS_NOTICKS;

// Change only the band; owned accessories are ordered explicitly after the pet.
inline void setWindowTopmost(HWND window,bool top){if(window)SetWindowPos(window,top?HWND_TOPMOST:HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER);}
inline void setTextIfChanged(HWND control,const std::wstring&text){if(controlText(control)!=text)SetWindowTextW(control,text.c_str());}
inline std::atomic<int> themePreference{0};
struct UITheme{
 bool dark=false,contrast=false;COLORREF background=0,card=0,foreground=0,muted=0,accent=0,border=0;HBRUSH backBrush=nullptr,cardBrush=nullptr;
 ~UITheme(){if(backBrush)DeleteObject(backBrush);if(cardBrush)DeleteObject(cardBrush);}
 void sync(HWND window,bool nativeFrame=true,int preference=-1){
  HIGHCONTRASTW hc{sizeof(hc)};contrast=SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0)&&(hc.dwFlags&HCF_HIGHCONTRASTON);DWORD light=1,bytes=sizeof(light);RegGetValueW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",L"AppsUseLightTheme",RRF_RT_REG_DWORD,nullptr,&light,&bytes);int mode=preference<0?themePreference.load():std::clamp(preference,0,2);dark=!contrast&&(mode==2||(mode==0&&!light));
  background=contrast?GetSysColor(COLOR_WINDOW):dark?RGB(25,28,35):RGB(243,245,249);card=contrast?GetSysColor(COLOR_WINDOW):dark?RGB(37,42,52):RGB(255,255,255);foreground=contrast?GetSysColor(COLOR_WINDOWTEXT):dark?RGB(237,240,247):RGB(32,42,58);muted=contrast?foreground:dark?RGB(178,188,208):RGB(87,102,123);accent=contrast?GetSysColor(COLOR_HIGHLIGHT):dark?RGB(113,168,240):RGB(39,105,190);border=contrast?foreground:dark?RGB(75,84,101):RGB(209,217,229);
  if(backBrush)DeleteObject(backBrush);if(cardBrush)DeleteObject(cardBrush);backBrush=CreateSolidBrush(background);cardBrush=CreateSolidBrush(card);if(nativeFrame){BOOL enabled=dark;DwmSetWindowAttribute(window,DWMWINDOWATTRIBUTE(20),&enabled,sizeof(enabled));int corner=contrast?1:2;DwmSetWindowAttribute(window,DWMWINDOWATTRIBUTE(33),&corner,sizeof(corner));}RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
 }
 HBRUSH color(HDC dc,bool input=false){SetTextColor(dc,foreground);SetBkColor(dc,input?card:background);return input?cardBrush:backBrush;}
 void panel(HDC dc,RECT r,int radius){auto pen=CreatePen(PS_SOLID,1,border);auto oldPen=SelectObject(dc,pen);auto oldBrush=SelectObject(dc,cardBrush);RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);SelectObject(dc,oldBrush);SelectObject(dc,oldPen);DeleteObject(pen);}
 void button(DRAWITEMSTRUCT*item,const std::wstring&text,bool primary=false,bool selected=false){HDC dc=item->hDC;auto previousFont=SelectObject(dc,reinterpret_cast<HFONT>(SendMessageW(item->hwndItem,WM_GETFONT,0,0)));RECT r=item->rcItem;FillRect(dc,&r,backBrush);bool disabled=(item->itemState&ODS_DISABLED)!=0;POINT mouse{};GetCursorPos(&mouse);RECT screen{};GetWindowRect(item->hwndItem,&screen);bool hover=PtInRect(&screen,mouse)!=FALSE;bool emphasized=primary||selected||(item->itemState&ODS_SELECTED);auto fill=CreateSolidBrush(contrast&&emphasized&&!disabled?GetSysColor(COLOR_HIGHLIGHT):primary&&!disabled?accent:selected||hover||(item->itemState&ODS_SELECTED)?border:card);auto pen=CreatePen(PS_SOLID,1,border);auto oldPen=SelectObject(dc,pen);auto oldBrush=SelectObject(dc,fill);RoundRect(dc,r.left,r.top,r.right-1,r.bottom-1,10,10);SelectObject(dc,oldBrush);SelectObject(dc,oldPen);DeleteObject(fill);DeleteObject(pen);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,disabled?muted:contrast&&emphasized?GetSysColor(COLOR_HIGHLIGHTTEXT):primary?(contrast?GetSysColor(COLOR_HIGHLIGHTTEXT):RGB(255,255,255)):foreground);InflateRect(&r,-6,-3);DrawTextW(dc,text.c_str(),-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);if(item->itemState&ODS_FOCUS)DrawFocusRect(dc,&r);SelectObject(dc,previousFont);}
};
}
