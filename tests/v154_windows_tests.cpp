#include "nameplate.h"
#include <iostream>
using namespace pet;
static void require(bool ok,const char*message){if(!ok)throw std::runtime_error(message);}
static COLORREF backdrop=RGB(245,245,245);
static LRESULT CALLBACK backgroundProc(HWND w,UINT message,WPARAM wp,LPARAM lp){if(message==WM_ERASEBKGND)return 1;if(message==WM_PAINT){PAINTSTRUCT ps;auto dc=BeginPaint(w,&ps);RECT r{};GetClientRect(w,&r);auto brush=CreateSolidBrush(backdrop);FillRect(dc,&r,brush);DeleteObject(brush);EndPaint(w,&ps);return 0;}return DefWindowProcW(w,message,wp,lp);}
static HWND labelWindow(HWND owner){struct Query{HWND owner,result=nullptr;}q{owner};EnumWindows([](HWND w,LPARAM data)->BOOL{auto&q=*reinterpret_cast<Query*>(data);DWORD pid=0;GetWindowThreadProcessId(w,&pid);wchar_t name[100]{};GetClassNameW(w,name,100);if(pid==GetCurrentProcessId()&&GetWindow(w,GW_OWNER)==q.owner&&!wcscmp(name,L"DesktopPetNameplate")){q.result=w;return FALSE;}return TRUE;},LPARAM(&q));return q.result;}
static std::vector<uint32_t>screen(UiRect region){auto target=GetDC(nullptr),dc=CreateCompatibleDC(target);auto bitmap=CreateCompatibleBitmap(target,region.w,region.h);require(dc&&bitmap,"capture resources");auto previous=SelectObject(dc,bitmap);BOOL copied=BitBlt(dc,0,0,region.w,region.h,target,region.x,region.y,SRCCOPY|CAPTUREBLT);SelectObject(dc,previous);BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=region.w;info.bmiHeader.biHeight=-region.h;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;std::vector<uint32_t>pixels(size_t(region.w)*region.h);int rows=GetDIBits(dc,bitmap,0,UINT(region.h),pixels.data(),&info,DIB_RGB_COLORS);DeleteObject(bitmap);DeleteDC(dc);ReleaseDC(nullptr,target);require(copied&&rows==region.h,"screen pixels available on interactive desktop");for(auto&p:pixels)p&=0xffffff;return pixels;}
struct Desktop{HWND owner=nullptr;~Desktop(){if(owner)DestroyWindow(owner);}};
// Select a real, fully on-screen 144px pet fixture. The original centered
// position is preferred whenever the independently measured label can fit.
// High synthetic DPI on small CI desktops may need a fixture near an edge.
static std::optional<UiRect> nameplateTestPet(UiRect work,UiRect label,int gap){
 const int centerX=work.x+work.w/2-72,right=work.x+work.w,bottom=work.y+work.h;
 const std::array<UiRect,5> fixtures{{{centerX,work.y+work.h/3,144,144},{centerX,work.y,144,144},{centerX,bottom-144,144,144},{work.x,work.y,144,144},{right-144,work.y,144,144}}};
 if(label.w<=0||label.h<=0||label.w>work.w||label.h>work.h)return {};
 for(auto pet:fixtures){
  if(!contains(work,pet))continue;
  const UiRect anchor{pet.x+24,pet.y+24,96,72};
  const bool vertical=bottom-(anchor.y+anchor.h+gap)>=label.h||anchor.y-gap-work.y>=label.h;
  const bool horizontal=bottom-anchor.y>=label.h&&(right-(anchor.x+anchor.w+gap)>=label.w||anchor.x-gap-work.x>=label.w);
  if(vertical||horizontal)return pet;
 }
 return {};
}
int wmain(){try{require(secureDllLoading(),"secure DLL loading preserved");SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);BOOL composition=FALSE;require(SUCCEEDED(DwmIsCompositionEnabled(&composition))&&composition,"DWM composition required for real shadow regression");Desktop desktop;auto instance=GetModuleHandleW(nullptr);WNDCLASSW wc{};wc.hInstance=instance;wc.lpfnWndProc=backgroundProc;wc.lpszClassName=L"PetNameplateBackgroundTest";RegisterClassW(&wc);POINT zero{};MONITORINFO mi{sizeof(mi)};require(GetMonitorInfoW(MonitorFromPoint(zero,MONITOR_DEFAULTTOPRIMARY),&mi)!=FALSE,"primary work area");UiRect work{int(mi.rcWork.left),int(mi.rcWork.top),int(mi.rcWork.right-mi.rcWork.left),int(mi.rcWork.bottom-mi.rcWork.top)};desktop.owner=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,wc.lpszClassName,L"",WS_POPUP,work.x,work.y,work.w,work.h,nullptr,nullptr,instance,nullptr);require(desktop.owner!=nullptr,"isolated test backdrop");SetWindowPos(desktop.owner,HWND_TOPMOST,work.x,work.y,work.w,work.h,SWP_NOACTIVATE|SWP_SHOWWINDOW);
 Nameplate plate;plate.create(desktop.owner,instance);auto window=labelWindow(desktop.owner);require(window!=nullptr,"native nameplate");Config c;c.x=work.x+work.w/2-72;c.y=work.y+work.h/3;UiRect anchor{c.x+24,c.y+24,96,72};
 // The corner preference attribute is supported starting with Windows build 22000.
 // Query the real OS build (not the manifest-dependent GetVersionEx result).
 using RtlGetVersionFn=LONG (WINAPI*)(OSVERSIONINFOW*);
 auto ntdll=GetModuleHandleW(L"ntdll.dll");require(ntdll!=nullptr,"native OS version module available");
 auto getVersion=reinterpret_cast<RtlGetVersionFn>(GetProcAddress(ntdll,"RtlGetVersion"));
 OSVERSIONINFOW version{};version.dwOSVersionInfoSize=sizeof(version);
 require(getVersion&&getVersion(&version)==0,"query actual Windows build for DWM capability");
 const bool supportsCorners=version.dwMajorVersion>10||(version.dwMajorVersion==10&&version.dwBuildNumber>=22000);
 if(!supportsCorners)std::cout<<"INFO: Windows build "<<version.dwBuildNumber<<" does not support DWM corner preference; non-client, class-style and pixel shadow checks remain required.\n";
 auto policy=[&]{BOOL enabled=TRUE;require(SUCCEEDED(DwmGetWindowAttribute(window,DWMWA_NCRENDERING_ENABLED,&enabled,sizeof(enabled)))&&!enabled,"nameplate non-client decoration disabled");
  if(supportsCorners){int corner=0;require(SUCCEEDED(DwmGetWindowAttribute(window,DWMWINDOWATTRIBUTE(33),&corner,sizeof(corner)))&&corner==1,"DWM corners disabled; own rounded alpha background remains");}
  require(!(GetClassLongPtrW(window,GCL_STYLE)&CS_DROPSHADOW),"no class drop shadow");};
 // Initialize the real Nameplate/GDI+ before independent text measurements.
 const int originalX=c.x,originalY=c.y;
 setUILanguage(Language::ZhTW);c.setLanguage(Language::ZhTW);c.scale=100;c.rename("Blue Dolphin");
 plate.place(c,144,96,false,{},anchor);
 require(plate.bounds().has_value()&&IsWindowVisible(window),"baseline nameplate visible before matrix");
 std::cout<<"INFO: nameplate work area "<<work.x<<","<<work.y<<" "<<work.w<<"x"<<work.h<<"\n";
 unsigned matrixCases=0,relocatedCases=0;
 for(int language=0;language<3;++language){
  setUILanguage(Language(language));c.setLanguage(Language(language));
  for(int scale:{50,75,100,150,200,300})for(int dpi:{96,120,144,192,288,384})for(auto text:{"中文日文混合","あいうえおか","WWWWWWWWWWWW","Blue Dolphin"}){
   c.scale=scale;c.rename(text);
   auto m=nameplateMetrics(scale,dpi);
   Gdiplus::Bitmap sample(1,1,PixelFormat32bppPARGB);Gdiplus::Graphics graphics(&sample);
   graphics.SetPageUnit(Gdiplus::UnitPixel);graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
   Gdiplus::StringFormat format;format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap|Gdiplus::StringFormatFlagsMeasureTrailingSpaces);format.SetTrimming(Gdiplus::StringTrimmingNone);
   auto label=wide(text);Gdiplus::RectF measured;
   auto measure=[&]{Gdiplus::Font font(uiFontName(),float(m.font),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);require(graphics.MeasureString(label.c_str(),int(label.size()),&font,Gdiplus::PointF(0,0),&format,&measured)==Gdiplus::Ok,"actual GDI+ text measurement");};
   measure();while(m.font>1&&nameplateSize(measured.Width,measured.Height,m).w>work.w){m=nameplateMetrics(scale,dpi,m.font-1);measure();}
   auto expected=nameplateSize(measured.Width,measured.Height,m);
   const int gap=std::max(1,uiPixels(5*scale/100,dpi));
   auto fixture=nameplateTestPet(work,expected,gap);
   auto describe=[&]{std::cerr<<"INFO: language="<<language<<" scale="<<scale<<" dpi="<<dpi<<" name="<<text<<" font="<<m.font<<" label="<<expected.w<<"x"<<expected.h<<" gap="<<gap<<" work="<<work.x<<","<<work.y<<" "<<work.w<<"x"<<work.h;if(fixture)std::cerr<<" pet="<<fixture->x<<","<<fixture->y;std::cerr<<"\n";};
   if(!fixture){describe();require(false,"test desktop cannot accommodate the full measured label and pet fixture");}
   c.x=fixture->x;c.y=fixture->y;anchor={c.x+24,c.y+24,96,72};
   if(c.x!=originalX||c.y!=originalY)++relocatedCases;
   plate.place(c,144,dpi,false,{},anchor);
   if(!plate.bounds().has_value()||!IsWindowVisible(window)){describe();require(false,"legal full name has a visible label");}
   policy();auto actual=*plate.bounds();
   require(actual.w==expected.w&&actual.h==expected.h,"full GDI+ extent and both padding axes determine actual layer size");
   RECT physical{};require(GetWindowRect(window,&physical)&&physical.left==actual.x&&physical.top==actual.y&&physical.right-physical.left==expected.w&&physical.bottom-physical.top==expected.h,"real HWND dimensions and position match the complete text raster");
   require(contains(work,actual)&&!overlaps(actual,anchor),"larger label stays inside work area and does not overlap pet contour");
   auto stable=plate.bounds();for(int frame=0;frame<8;++frame)plate.place(c,144,dpi,false,{},anchor);
   require(plate.bounds().has_value()&&plate.bounds()->x==stable->x&&plate.bounds()->y==stable->y&&plate.bounds()->w==stable->w&&plate.bounds()->h==stable->h,"unchanged animation frames preserve label geometry");
   ++matrixCases;
  }
 }
 require(matrixCases==432,"all language/scale/DPI/name combinations exercised");
 std::cout<<"INFO: "<<matrixCases<<" nameplate matrix cases; "<<relocatedCases<<" needed alternate fixture position\n";
 // Restore the original position for the existing real screen-pixel tests.
 c.x=originalX;c.y=originalY;anchor={c.x+24,c.y+24,96,72};
 setUILanguage(Language::ZhTW);c.setLanguage(Language::ZhTW);c.scale=100;c.rename("中文日文混合");
 for(auto color:{RGB(245,245,245),RGB(25,28,35)}){plate.hide();backdrop=color;RedrawWindow(desktop.owner,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW);plate.place(c,144,96,false,{},anchor);require(plate.bounds().has_value()&&IsWindowVisible(window),"shadow sample nameplate visible");auto r=*plate.bounds();plate.hide();DwmFlush();UiRect expanded{r.x-24,r.y-24,r.w+48,r.h+48};require(contains(work,expanded),"shadow sample stays inside controlled backdrop");auto before=screen(expanded);plate.place(c,144,96,false,{},anchor);DwmFlush();auto after=screen(expanded);bool insideChanged=false;for(int y=0;y<expanded.h;++y)for(int x=0;x<expanded.w;++x){bool inside=x>=24&&x<24+r.w&&y>=24&&y<24+r.h;size_t index=size_t(y)*expanded.w+x;if(!inside)require(before[index]==after[index],"no DWM shadow/glow or painted halo outside the nameplate window");else insideChanged|=before[index]!=after[index];}require(insideChanged,"test captured the real visible semi-transparent nameplate");}
 SetClassLongPtrW(window,GCL_STYLE,GetClassLongPtrW(window,GCL_STYLE)|CS_DROPSHADOW);SendMessageW(window,WM_THEMECHANGED,0,0);plate.place(c,144,96,false,{},anchor);policy();SendMessageW(window,WM_DWMCOMPOSITIONCHANGED,0,0);plate.place(c,144,96,false,{},anchor);policy();auto baseline=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);for(int frame=0;frame<500;++frame)plate.place(c,144,96,false,{},anchor);require(GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS)<=baseline+1,"cached frames do not accumulate GDI resources");for(int n=0;n<30;++n){c.rename(n%2?"Blue Dolphin":"中文日文混合");plate.place(c,144,96,false,{},anchor);}require(GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS)<=baseline+2,"rebuilding font/bitmap releases old resources");require((GetWindowLongPtrW(window,GWL_EXSTYLE)&WS_EX_TRANSPARENT)&&SendMessageW(window,WM_NCHITTEST,0,0)==HTTRANSPARENT,"nameplate remains click-through");plate.hide();require(!IsWindowVisible(window),"nameplate hiding preserved");std::cout<<"PASS native nameplate DWM/no-shadow pixels on two backdrops, complete multilingual GDI+ metrics, DPI/scales, cache stability/GDI and pass-through\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL: "<<e.what()<<"\n";return 1;}}
