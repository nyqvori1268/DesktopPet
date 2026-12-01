#pragma once
#include "decoration.h"
#include "nameplate_layout.h"
#include <objidl.h>
#include <gdiplus.h>
#include <cmath>
namespace pet {
class Nameplate{
 ULONG_PTR gdiplusToken=0;
#ifdef PET_TEXT_SCALING_TESTING
 unsigned rasterBuilds=0;int rasterFont=0;
#endif
 HWND window=nullptr;HDC dc=nullptr;HBITMAP bitmap=nullptr;HGDIOBJ oldBitmap=nullptr;uint32_t*pixels=nullptr;UITheme theme;std::wstring cachedText;int cachedDpi=0,cachedWidth=0,cachedOpacity=0,width=0,height=0;Language cachedLanguage=Language::ZhTW;PanelStyle cachedStyle;bool dirty=true,cachedTop=true;std::optional<UiRect> placed;
 static LRESULT CALLBACK proc(HWND w,UINT message,WPARAM wp,LPARAM lp){auto self=reinterpret_cast<Nameplate*>(GetWindowLongPtrW(w,GWLP_USERDATA));if(message==WM_NCCREATE){self=static_cast<Nameplate*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);SetWindowLongPtrW(w,GWLP_USERDATA,LONG_PTR(self));}if(message==WM_NCHITTEST)return HTTRANSPARENT;if(message==WM_MOUSEACTIVATE)return MA_NOACTIVATE;if(message==WM_ERASEBKGND)return 1;if(message==WM_PAINT){PAINTSTRUCT ps;BeginPaint(w,&ps);EndPaint(w,&ps);return 0;}if(self&&(message==WM_THEMECHANGED||message==WM_SETTINGCHANGE||message==WM_DWMCOMPOSITIONCHANGED)){self->noShadow();self->invalidate();}return DefWindowProcW(w,message,wp,lp);}
 void noShadow(){if(!window)return;auto style=GetClassLongPtrW(window,GCL_STYLE);if(style&CS_DROPSHADOW)SetClassLongPtrW(window,GCL_STYLE,style&~LONG_PTR(CS_DROPSHADOW));DWMNCRENDERINGPOLICY policy=DWMNCRP_DISABLED;DwmSetWindowAttribute(window,DWMWA_NCRENDERING_POLICY,&policy,sizeof(policy));int corner=1;DwmSetWindowAttribute(window,DWMWINDOWATTRIBUTE(33),&corner,sizeof(corner));BOOL disabled=TRUE;DwmSetWindowAttribute(window,DWMWA_TRANSITIONS_FORCEDISABLED,&disabled,sizeof(disabled));}
 void releaseBitmap(){if(dc){SelectObject(dc,oldBitmap);DeleteObject(bitmap);DeleteDC(dc);}dc=nullptr;bitmap=nullptr;pixels=nullptr;}
 void prepare(const Config&config,int dpi,int maxWidth){auto text=wide(config.effectiveName());if(!dirty&&cachedText==text&&cachedDpi==dpi&&cachedWidth==maxWidth&&cachedLanguage==config.language&&cachedStyle==config.appearance().nameplate)return;theme.sync(window,false);noShadow();cachedText=text;cachedDpi=dpi;cachedWidth=maxWidth;cachedLanguage=config.language;cachedStyle=config.appearance().nameplate;
  if(!gdiplusToken){Gdiplus::GdiplusStartupInput input;if(Gdiplus::GdiplusStartup(&gdiplusToken,&input,nullptr)!=Gdiplus::Ok)throw std::runtime_error(tr(TextId::S006));}
  auto metrics=nameplateMetrics(dpi,0,cachedStyle.font);int decorationDpi=dpi;auto ornament=decorationInsets(decorationIndex(cachedStyle.id),decorationDpi,false);if(decorationIndex(cachedStyle.id)){metrics.padX=std::max(metrics.padX,ornament.x);metrics.padY=std::max(metrics.padY,ornament.y);}int fontPixels=metrics.font;
  Gdiplus::Bitmap measuringSurface(1,1,PixelFormat32bppPARGB);Gdiplus::Graphics measuring(&measuringSurface);measuring.SetPageUnit(Gdiplus::UnitPixel);measuring.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
  Gdiplus::StringFormat format;format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap|Gdiplus::StringFormatFlagsMeasureTrailingSpaces);format.SetTrimming(Gdiplus::StringTrimmingNone);
  Gdiplus::RectF measured;auto measure=[&]{Gdiplus::Font font(uiFontName(),float(fontPixels),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);measuring.MeasureString(text.c_str(),int(text.size()),&font,Gdiplus::PointF(0,0),&format,&measured);};measure();
  // Narrow work areas and legacy long names shrink the font rather than truncate text.
  while(fontPixels>1&&nameplateSize(measured.Width,measured.Height,metrics).w>maxWidth){--fontPixels;metrics=nameplateMetrics(dpi,fontPixels,cachedStyle.font);if(decorationIndex(cachedStyle.id)){metrics.padX=std::max(metrics.padX,ornament.x);metrics.padY=std::max(metrics.padY,ornament.y);}measure();}
  auto size=nameplateSize(measured.Width,measured.Height,metrics);width=size.w;height=size.h;releaseBitmap();dc=CreateCompatibleDC(nullptr);if(!dc)throw std::runtime_error(tr(TextId::S060));BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=width;info.bmiHeader.biHeight=-height;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,reinterpret_cast<void**>(&pixels),nullptr,0);if(!bitmap){DeleteDC(dc);dc=nullptr;throw std::runtime_error(tr(TextId::S060));}oldBitmap=SelectObject(dc,bitmap);std::fill(pixels,pixels+size_t(width)*height,0);


  Gdiplus::Bitmap surface(width,height,width*4,PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(pixels));Gdiplus::Graphics graphics(&surface);graphics.SetPageUnit(Gdiplus::UnitPixel);graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);drawNameplateFrame(graphics,Gdiplus::RectF(0,0,float(width),float(height)),cachedStyle,theme,dpi);auto colors=paletteFor(cachedStyle,theme,false);auto fg=RGB(colors.text>>16,(colors.text>>8)&255,colors.text&255);Gdiplus::Font textFont(uiFontName(),float(fontPixels),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);Gdiplus::SolidBrush ink(Gdiplus::Color(255,GetRValue(fg),GetGValue(fg),GetBValue(fg)));Gdiplus::PointF origin((float(width)-measured.Width)/2-measured.X,(float(height)-measured.Height)/2-measured.Y);graphics.DrawString(text.c_str(),int(text.size()),&textFont,origin,&format,&ink);
#ifdef PET_TEXT_SCALING_TESTING
 ++rasterBuilds;rasterFont=fontPixels;
#endif
 dirty=false;
 }
public:
#ifdef PET_TEXT_SCALING_TESTING
 void testPrepare(const Config&c,int dpi,int maxWidth){prepare(c,dpi,maxWidth);}UiRect testSize()const{return {0,0,width,height};}unsigned testBuilds()const{return rasterBuilds;}int testFont()const{return rasterFont;}HBITMAP testBitmap()const{return bitmap;}
#endif
 ~Nameplate(){if(window&&IsWindow(window))DestroyWindow(window);releaseBitmap();if(gdiplusToken)Gdiplus::GdiplusShutdown(gdiplusToken);}
 static int logicalHeight(int dpi){return nameplateReservedHeight(dpi);}
 static int logicalHeight(int dpi,const PanelStyle&style){if(style.font==14&&!decorationIndex(style.id))return logicalHeight(dpi);auto m=nameplateMetrics(dpi,0,style.font);return std::max(nameplateReservedHeight(dpi),m.font*2+2*decorationInsets(decorationIndex(style.id),dpi,false).y);}
 void create(HWND owner,HINSTANCE instance){WNDCLASSW wc{};wc.style=0;wc.hInstance=instance;wc.lpfnWndProc=proc;wc.lpszClassName=L"DesktopPetNameplate";RegisterClassW(&wc);window=CreateWindowExW(WS_EX_LAYERED|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE|WS_EX_TRANSPARENT,L"DesktopPetNameplate",L"",WS_POPUP,0,0,1,1,owner,nullptr,instance,this);if(!window)throw std::runtime_error(tr(TextId::S247));noShadow();}
 HWND hwnd()const{return window;}
 void setTopmost(bool top){setWindowTopmost(window,top);cachedTop=top;}
 void invalidate(){dirty=true;}
 void hide(){if(window)ShowWindow(window,SW_HIDE);placed.reset();}
 std::optional<UiRect>bounds()const{return placed;}
 void place(const Config&config,int canvas,int dpi,bool hidden,std::optional<UiRect>avoid={},std::optional<UiRect>visible={},std::optional<bool>topmost={}){if(!window)return;if(hidden||!config.showNameplate){hide();return;}MONITORINFO mi{sizeof(mi)};RECT pet{config.x,config.y,config.x+canvas,config.y+canvas};GetMonitorInfoW(MonitorFromRect(&pet,MONITOR_DEFAULTTONEAREST),&mi);UiRect work{int(mi.rcWork.left),int(mi.rcWork.top),int(mi.rcWork.right-mi.rcWork.left),int(mi.rcWork.bottom-mi.rcWork.top)};bool imageChanged=dirty||cachedText!=wide(config.effectiveName())||cachedDpi!=dpi||cachedWidth!=work.w||cachedLanguage!=config.language||!(cachedStyle==config.appearance().nameplate);prepare(config,dpi,work.w);auto target=accessoryPlacement(visible.value_or(UiRect{config.x,config.y,canvas,canvas}),work,width,height,std::max(1,uiPixels(5,dpi)),false,avoid);if(!target){hide();return;}bool redraw=imageChanged||!placed||cachedOpacity!=panelOpacity(config.opacity,config.appearance().nameplate.opacity,false);bool moved=!placed||placed->x!=target->x||placed->y!=target->y;bool top=topmost.value_or(config.top);bool order=cachedTop!=top;placed=target;cachedTop=top;cachedOpacity=panelOpacity(config.opacity,config.appearance().nameplate.opacity,false);POINT dest{target->x,target->y},source{0,0};SIZE size{width,height};BLENDFUNCTION blend{AC_SRC_OVER,0,BYTE(cachedOpacity*255/100),AC_SRC_ALPHA};if(redraw)UpdateLayeredWindow(window,nullptr,&dest,&size,dc,&source,0,&blend,ULW_ALPHA);if(redraw||moved||order)SetWindowPos(window,top?HWND_TOPMOST:HWND_NOTOPMOST,target->x,target->y,width,height,SWP_NOACTIVATE|SWP_SHOWWINDOW|(redraw?0:SWP_NOREDRAW));}
};
}
