#include "settings_center.h"
#include "bubble_renderer.h"
#include <iostream>
#include <set>
using namespace pet;
static void require(bool value,const char*why){if(!value)throw std::runtime_error(why);}
static uint32_t raster(int style,bool bubble,int dpi,Language language){using namespace Gdiplus;int w=MulDiv(340,dpi,96),h=MulDiv(120,dpi,96);Bitmap bitmap(w,h,PixelFormat32bppPARGB);Graphics g(&bitmap);g.Clear(Color(0,0,0,0));g.SetSmoothingMode(SmoothingModeAntiAlias);PanelStyle look;look.id=decorationIds[size_t(style)];look.customColors=true;look.background=0xffffff;look.border=0x334455;look.text=0x112233;UITheme theme;theme.sync(nullptr,false,1);drawDecoration(g,RectF(0,0,float(w),float(h)),look,theme,dpi,bubble);Font font(uiFontName(),float(MulDiv(24,dpi,96)),FontStyleRegular,UnitPixel);StringFormat format;format.SetAlignment(StringAlignmentCenter);format.SetLineAlignment(StringAlignmentCenter);format.SetTrimming(StringTrimmingNone);const wchar_t*text=language==Language::ZhTW?L"中文日文混合":language==Language::EnUS?L"WWWWWWWWWWWW":L"あいうえおか";SolidBrush ink(vectorColor(paletteFor(look,theme,bubble).text));auto pad=decorationInsets(style,dpi,bubble);g.DrawString(text,-1,&font,RectF(float(pad.x),float(pad.y),float(w-2*pad.x),float(h-2*pad.y-pad.tail)),&format,&ink);g.Flush(FlushIntentionSync);BitmapData bits{};Rect box(0,0,w,h);require(bitmap.LockBits(&box,ImageLockModeRead,PixelFormat32bppPARGB,&bits)==Ok,"lock rendered decoration");uint32_t hash=0;for(int y=0;y<h;++y){auto row=static_cast<unsigned char*>(bits.Scan0)+ptrdiff_t(y)*bits.Stride;std::vector<unsigned char>geometry(static_cast<size_t>(w));for(int x=0;x<w;++x){auto pixel=row+x*4;auto alpha=pixel[3];geometry[size_t(x)]=!alpha?0:pixel[0]==alpha&&pixel[1]==alpha&&pixel[2]==alpha?1:2;}hash^=crc32(geometry.data(),geometry.size())+uint32_t(y);}bitmap.UnlockBits(&bits);return hash;}
static HWND centerWindow(){return FindWindowW(L"DesktopPetSettingsCenter",nullptr);}
int wmain(){fs::path directory;ULONG_PTR token=0;try{
 require(secureDllLoading(),"DLL policy");SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);INITCOMMONCONTROLSEX init{sizeof(init),ICC_TAB_CLASSES|ICC_BAR_CLASSES|ICC_UPDOWN_CLASS};require(InitCommonControlsEx(&init)!=FALSE,"native common controls");Gdiplus::GdiplusStartupInput input;require(Gdiplus::GdiplusStartup(&token,&input,nullptr)==Gdiplus::Ok,"GDI+ startup");
 for(int dpi:{96,144,192})for(bool bubble:{false,true})for(int locale=0;locale<3;++locale){setUILanguage(Language(locale));std::set<uint32_t>hashes;for(int style=0;style<12;++style)hashes.insert(raster(style,bubble,dpi,Language(locale)));require(hashes.size()==12,"all12 vector geometries differ after palette normalization at every DPI/language");}
 setUILanguage(Language::ZhTW);directory=fs::temp_directory_path()/L"DesktopPet-v170-tests"/wide(randomId());fs::create_directories(directory);auto instance=GetModuleHandleW(nullptr);HWND owner=CreateWindowExW(0,L"STATIC",L"owner",WS_OVERLAPPEDWINDOW,0,0,400,300,nullptr,nullptr,instance,nullptr);require(owner!=nullptr,"native owner");Config live;live.enableTimerModes();live.timers.at(Mode::Countdown).start(now());auto initial=live.json().dump();CenterCallbacks hooks;int applied=0;hooks.apply=[&](const Config&a,const Config&b){live=mergeCenterSettings(a,b,live);++applied;};hooks.queryStartup=[]{};hooks.timer=[](Mode){};
 auto traceResources=[](const char*stage,int pass=-1,int page=-1){
  std::cerr<<"[GDI TRACE] "<<stage
   <<" pass="<<pass
   <<" page="<<page
   <<" GDI="<<GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS)
   <<" USER="<<GetGuiResources(GetCurrentProcess(),GR_USEROBJECTS)
   <<std::endl;
 };
 const DWORD gdiCold=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);const DWORD userCold=GetGuiResources(GetCurrentProcess(),GR_USEROBJECTS);DWORD gdiBefore=0,userBefore=0;
 traceResources("baseline");
 for(int pass=0;pass<21;++pass){traceResources("before-open",pass);{SettingsCenter center;center.show(owner,instance,live,hooks,0,directory);traceResources("after-open",pass);auto w=centerWindow();require(w&&IsWindowVisible(w),"settings center is an actual native window");MINMAXINFO limits{};SendMessageW(w,WM_GETMINMAXINFO,0,LPARAM(&limits));require(limits.ptMinTrackSize.x>=760,"minimum width enforced");
 for(int page=0;page<8;++page){SendMessageW(w,WM_COMMAND,100+page,0);auto viewport=FindWindowExW(w,nullptr,L"DesktopPetSettingsContent",nullptr);require(viewport!=nullptr,"scrolling viewport");if(page==1)for(int i=0;i<22;++i)require(GetDlgItem(viewport,200+i)!=nullptr,"all22 native pet cards");if(page==2)for(int i=0;i<7;++i)for(int op=0;op<3;++op)require(GetDlgItem(viewport,1100+i*4+op)!=nullptr,"all7 independent action card controls");if(page==4){for(int state=0;state<8;++state)require(GetDlgItem(viewport,400+state)!=nullptr,"all8 native dialogue editors");SetWindowTextW(GetDlgItem(viewport,400),L"繁體中文 日本語 IME");SendMessageW(viewport,WM_COMMAND,395,0);SetWindowTextW(GetDlgItem(viewport,400),L"English draft");SendMessageW(viewport,WM_COMMAND,394,0);require(controlText(GetDlgItem(viewport,400))==L"繁體中文 日本語 IME","language switching preserves unsaved content without replacing edit controls");}if(page==5)for(int i=0;i<12;++i)require(GetDlgItem(viewport,510+i)!=nullptr,"all12 visual style cards");SendMessageW(viewport,WM_VSCROLL,SB_PAGEDOWN,0);SendMessageW(viewport,WM_VSCROLL,SB_PAGEUP,0);SetWindowPos(w,nullptr,0,0,800,600,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);traceResources("after-page",pass,page);}
 SendMessageW(w,WM_COMMAND,802,0);require(!centerWindow()&&applied==0&&live.json().dump()==initial,"cancel closes and preserves all live data/clocks");traceResources("after-close",pass);}traceResources("after-destructor",pass);
 const DWORD gdiNow=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
 const DWORD userNow=GetGuiResources(GetCurrentProcess(),GR_USEROBJECTS);
 require(gdiNow>0&&userNow>0,"valid GUI resource counters");
 if(pass==0){
  gdiBefore=gdiNow;
  userBefore=userNow;
  traceResources("warm-baseline",pass);
  require(gdiNow<=gdiCold+32,"cold-start GDI budget");
  require(userNow<=userCold+16,"cold-start USER budget");
 }else{
  require(gdiNow<=gdiBefore+8,"repeated open/close GDI remains bounded");
  require(userNow<=userBefore+8,"repeated open/close USER remains bounded");
 }}
 DestroyWindow(owner);
 traceResources("final");
 require(GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS)<=gdiBefore+8,"final GDI remains bounded");
 require(GetGuiResources(GetCurrentProcess(),GR_USEROBJECTS)<=userBefore+8,"final USER remains bounded");fs::remove_all(directory);Gdiplus::GdiplusShutdown(token);token=0;std::cout<<"PASS v170 native24 vector frames, all8 pages,22 cards,7 action rows,8 multilingual draft fields, resize/scroll/cancel/GDI\n";return 0;
 }catch(const std::exception&e){if(token)Gdiplus::GdiplusShutdown(token);if(!directory.empty()){std::error_code error;fs::remove_all(directory,error);}std::cerr<<e.what()<<"\n";return 1;}}
