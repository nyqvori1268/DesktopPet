#pragma once
#include "ui_theme.h"
namespace pet {
// Native controls own input, range, capture, keyboard and accessibility. Only
// documented client painting is replaced; high contrast keeps native rendering.
inline LRESULT CALLBACK themedScrollbar(HWND w,UINT m,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data){
 auto theme=reinterpret_cast<UITheme*>(data);
 if(m==WM_NCDESTROY){RemoveWindowSubclass(w,themedScrollbar,id);return DefSubclassProc(w,m,wp,lp);}
 if((m==WM_PAINT||m==WM_PRINTCLIENT)&&!theme->contrast){PAINTSTRUCT ps{};HDC dc=m==WM_PAINT?BeginPaint(w,&ps):HDC(wp);RECT r{};GetClientRect(w,&r);FillRect(dc,&r,theme->backBrush);SCROLLBARINFO info{sizeof(info)};if(GetScrollBarInfo(w,OBJID_CLIENT,&info)&&!(info.rgstate[0]&STATE_SYSTEM_UNAVAILABLE)){
  int width=std::max(2,int(r.right*6/12)),left=(r.right-width)/2;POINT cursor{};GetCursorPos(&cursor);ScreenToClient(w,&cursor);bool hot=PtInRect(&r,cursor)!=FALSE;auto brush=CreateSolidBrush(GetCapture()==w?theme->accent:hot?theme->foreground:theme->muted);auto old=SelectObject(dc,brush),pen=SelectObject(dc,GetStockObject(NULL_PEN));RoundRect(dc,left,info.xyThumbTop,left+width,info.xyThumbBottom,width,width);SelectObject(dc,pen);SelectObject(dc,old);DeleteObject(brush);
  // Subtle end marks correspond exactly to the native line-up/down hit areas.
  auto ink=CreatePen(PS_SOLID,1,theme->muted);auto before=SelectObject(dc,ink);int cx=r.right/2,arrow=info.dxyLineButton;MoveToEx(dc,cx-2,arrow/2+1,nullptr);LineTo(dc,cx,arrow/2-1);LineTo(dc,cx+2,arrow/2+1);MoveToEx(dc,cx-2,r.bottom-arrow/2-1,nullptr);LineTo(dc,cx,r.bottom-arrow/2+1);LineTo(dc,cx+2,r.bottom-arrow/2-1);SelectObject(dc,before);DeleteObject(ink);
 }if(GetFocus()==w){InflateRect(&r,-1,-1);DrawFocusRect(dc,&r);}if(m==WM_PAINT)EndPaint(w,&ps);return 0;}
 auto result=DefSubclassProc(w,m,wp,lp);if(m==WM_MOUSEMOVE){TRACKMOUSEEVENT track{sizeof(track),TME_LEAVE,w,0};TrackMouseEvent(&track);}if(m==WM_MOUSEMOVE||m==WM_MOUSELEAVE||m==WM_LBUTTONDOWN||m==WM_LBUTTONUP||m==WM_CAPTURECHANGED||m==WM_SETFOCUS||m==WM_KILLFOCUS)InvalidateRect(w,nullptr,FALSE);return result;
}
inline LRESULT CALLBACK themedCombo(HWND w,UINT m,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data){
 auto theme=reinterpret_cast<UITheme*>(data);if(m==WM_NCDESTROY){RemoveWindowSubclass(w,themedCombo,id);return DefSubclassProc(w,m,wp,lp);}auto result=DefSubclassProc(w,m,wp,lp);
 if(m==WM_PAINT&&!theme->contrast){auto dc=GetDC(w);RECT r{};GetClientRect(w,&r);COMBOBOXINFO info{sizeof(info)};if(GetComboBoxInfo(w,&info)){FillRect(dc,&info.rcButton,theme->cardBrush);int x=(info.rcButton.left+info.rcButton.right)/2,y=(info.rcButton.top+info.rcButton.bottom)/2;auto pen=CreatePen(PS_SOLID,std::max(1,int(GetDpiForWindow(w)/96)),theme->foreground);auto old=SelectObject(dc,pen);MoveToEx(dc,x-4,y-2,nullptr);LineTo(dc,x,y+2);LineTo(dc,x+4,y-2);SelectObject(dc,old);DeleteObject(pen);}auto frame=CreateSolidBrush(theme->border);FrameRect(dc,&r,frame);DeleteObject(frame);ReleaseDC(w,dc);}return result;
}
}
