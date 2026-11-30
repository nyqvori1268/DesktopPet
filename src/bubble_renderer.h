#pragma once
#include "decoration.h"
#include "desktop_ui_logic.h"
namespace pet {
// One cached raster; animation/drag updates placement without font allocation.
class BubbleRenderer{
 ULONG_PTR token=0;HDC dc=nullptr;HBITMAP bitmap=nullptr;HGDIOBJ old=nullptr;std::wstring text;PanelStyle style;int dpi=0,maxW=0,maxH=0,width=0,height=0;bool above=true;int anchor=0;Language language=Language::ZhTW;int themeMode=-1;bool dirty=true,rasterChanged=true,spaceConstrained=false;std::optional<UiRect>placed;bool cachedTop=true;
 #ifdef PET_TEXT_SCALING_TESTING
 unsigned rasterBuilds=0;int rasterFont=0;
 #endif
 void release(){if(dc){if(old)SelectObject(dc,old);if(bitmap)DeleteObject(bitmap);DeleteDC(dc);}dc=nullptr;bitmap=nullptr;old=nullptr;}
public:
#ifdef PET_TEXT_SCALING_TESTING
 unsigned testBuilds()const{return rasterBuilds;}int testFont()const{return rasterFont;}HBITMAP testBitmap()const{return bitmap;}
#endif
 ~BubbleRenderer(){release();if(token)Gdiplus::GdiplusShutdown(token);}
 void setTopmost(HWND window,bool top){setWindowTopmost(window,top);cachedTop=top;}
 void invalidate(){dirty=true;}
 UiRect size()const{return {0,0,width,height};}
 void prepare(HWND window,const std::wstring&value,const PanelStyle&look,int density,int maximumWidth,int maximumHeight,bool isAbove,int tailPosition){
  if(!dirty&&text==value&&style==look&&dpi==density&&maxW==maximumWidth&&(maxH==maximumHeight||(!spaceConstrained&&height<=maximumHeight))&&above==isAbove&&anchor==tailPosition&&language==uiLanguage()&&themeMode==themePreference.load())return;
  dirty=true;if(!token){Gdiplus::GdiplusStartupInput input;if(Gdiplus::GdiplusStartup(&token,&input,nullptr)!=Gdiplus::Ok)throw std::runtime_error(tr(TextId::S006));}
  text=value;style=look;dpi=density;maxW=std::max(1,maximumWidth);maxH=std::max(1,maximumHeight);above=isAbove;anchor=tailPosition;language=uiLanguage();themeMode=themePreference.load();UITheme theme;theme.sync(window,false);
  using namespace Gdiplus;Bitmap measure(1,1,PixelFormat32bppPARGB);Graphics metrics(&measure);metrics.SetPageUnit(UnitPixel);StringFormat format;format.SetFormatFlags(StringFormatFlagsMeasureTrailingSpaces);format.SetTrimming(StringTrimmingNone);
  auto padding=decorationInsets(decorationIndex(style.id),dpi,true);padding.x=std::min(padding.x,std::max(0,(maxW-1)/2));padding.y=std::min(padding.y,std::max(0,(maxH-padding.tail-1)/2));int fontSize=std::max(1,uiPixels(style.font,dpi));RectF measured;
  auto calculate=[&](int limit){Font font(uiFontName(),float(fontSize),FontStyleRegular,UnitPixel);metrics.MeasureString(text.c_str(),int(text.size()),&font,RectF(0,0,float(std::max(1,limit-2*padding.x)),1000000),&format,&measured);};
  width=std::min(maxW,uiPixels(480,dpi));calculate(width);
  spaceConstrained=measured.Height+2*padding.y+padding.tail>maxH;if(spaceConstrained){width=maxW;calculate(width);}
  while(fontSize>1&&measured.Height+2*padding.y+padding.tail>maxH){--fontSize;calculate(width);}
  width=std::clamp(int(std::ceil(measured.Width))+2*padding.x,1,maxW);calculate(width);height=std::clamp(int(std::ceil(measured.Height))+2*padding.y+padding.tail,1,maxH);
  release();dc=CreateCompatibleDC(nullptr);if(!dc)throw std::runtime_error(tr(TextId::S060));BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=width;info.bmiHeader.biHeight=-height;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;uint32_t*pixels=nullptr;bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,reinterpret_cast<void**>(&pixels),nullptr,0);if(!dc||!bitmap){release();throw std::runtime_error(tr(TextId::S060));}old=SelectObject(dc,bitmap);std::fill(pixels,pixels+size_t(width)*height,0);
  Bitmap surface(width,height,width*4,PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(pixels));Graphics g(&surface);g.SetPageUnit(UnitPixel);g.SetSmoothingMode(SmoothingModeAntiAlias);g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);drawDecoration(g,RectF(0,0,float(width),float(height)),style,theme,dpi,true,!above,float(anchor));
  Font font(uiFontName(),float(fontSize),FontStyleRegular,UnitPixel);SolidBrush ink(vectorColor(paletteFor(style,theme,true).text));g.DrawString(text.c_str(),int(text.size()),&font,RectF(float(padding.x),float(padding.y+(above?0:padding.tail)),float(std::max(1,width-2*padding.x)),float(std::max(1,height-2*padding.y-padding.tail))),&format,&ink);
#ifdef PET_TEXT_SCALING_TESTING
 ++rasterBuilds;rasterFont=fontSize;
#endif
 dirty=false;rasterChanged=true;
 }
 void place(HWND window,UiRect target,bool top){bool moved=!placed||target.x!=placed->x||target.y!=placed->y;bool order=top!=cachedTop;if(rasterChanged){POINT dest{target.x,target.y},origin{};SIZE size{width,height};BLENDFUNCTION blend{AC_SRC_OVER,0,BYTE(style.opacity*255/100),AC_SRC_ALPHA};if(!UpdateLayeredWindow(window,nullptr,&dest,&size,dc,&origin,0,&blend,ULW_ALPHA))throw std::runtime_error(tr(TextId::S060));rasterChanged=false;}if(moved||order||!IsWindowVisible(window))SetWindowPos(window,top?HWND_TOPMOST:HWND_NOTOPMOST,target.x,target.y,width,height,SWP_NOACTIVATE|SWP_SHOWWINDOW|SWP_NOREDRAW);placed=target;cachedTop=top;}

};
}
