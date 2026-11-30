#pragma once
#include "custom_pet.h"
#include "ocean.h"
#include "renewed_pet.h"
#include "decoration.h"
#include <map>
#include <optional>
namespace pet {
class PetPreview{
 OceanPet ocean;RenewedPet renewed;ImageClip custom;int key=-1,state=-1;std::string file;uint64_t started=0;PixelRect stableBounds;
 static std::vector<unsigned char>resource(int id){auto module=GetModuleHandleW(nullptr);auto entry=FindResourceW(module,MAKEINTRESOURCEW(id),RT_RCDATA);if(!entry)throw std::runtime_error(tr(TextId::BuiltinResourceError));auto bytes=static_cast<const unsigned char*>(LockResource(LoadResource(module,entry)));auto size=SizeofResource(module,entry);if(!bytes||!size||size>4*1024*1024)throw std::runtime_error(tr(TextId::BuiltinResourceError));return {bytes,bytes+size};}
public:
 void clear(){ocean.clear();renewed.clear();custom=ImageClip{};key=state=-1;file.clear();stableBounds={};}
 void select(const Config&c,int action,const fs::path&staging={}){auto id=petIdentity(c.pet,c.coat,c.activeCustom);auto name=c.pet==2?c.profiles[size_t(c.activeCustom)].files[customStates[size_t(action)]].str():std::string{};if(key==id&&state==action&&file==name)return;clear();key=id;state=action;file=name;started=GetTickCount64();
  if(c.pet==2){if(!customFileName(name))return;auto path=staging/wide(name);if(staging.empty()||!fs::exists(path))path=customDirectory()/wide(name);rejectReparse(path);custom=decodeCustom(path);}
  else if(oceanSpecies(c.pet))ocean.select(c.pet,c.coat,resource(201+oceanAppearance(c.pet,c.coat)));
  else renewed.select(c.pet,c.coat,resource(301+renewedAppearance(c.pet,c.coat)));
  stableBounds=clip().visibleBounds();started=GetTickCount64();
 }
 PixelRect visibleBounds()const{return stableBounds;}
 const ImageClip&clip()const{return key>=22?custom:key>=16?ocean.clip():renewed.clip();}
 size_t frameAtElapsed(uint64_t elapsed)const{return clip().frameAt(elapsed);}
 unsigned nextDelay()const{if(key<22)return 83;const auto&art=clip();if(art.frames.size()<2)return 0;uint64_t elapsed=GetTickCount64()-started,total=0;for(auto&f:art.frames)total+=f.delay;if(!total)return 0;elapsed%=total;for(auto&f:art.frames){if(elapsed<f.delay)return unsigned(f.delay-elapsed);elapsed-=f.delay;}return 0;}
 size_t frame(bool animate=true){auto t=animate?GetTickCount64():0;static constexpr Action actions[]{Action::Idle,Action::Blink,Action::Sleep,Action::Happy,Action::Angry,Action::Pet,Action::Remind};auto action=actions[size_t(std::clamp(state,0,6))];return key>=22?custom.frameAt(animate?t-started:0):key>=16?ocean.frame(action,t):renewed.frame(action,t);}
 bool animated()const{return key>=22?clip().frames.size()>1:!clip().frames.empty();}
 std::optional<size_t> draw(Gdiplus::Graphics&g,Gdiplus::RectF target,bool animate=true,int opacity=100,std::optional<size_t> stillFrame=std::nullopt){auto&art=clip();if(art.frames.empty())return std::nullopt;auto index=stillFrame?*stillFrame:frame(animate);if(index>=art.frames.size())return std::nullopt;auto&image=art.frames[index];if(animate&&key<16){float breath=1+float(std::sin(GetTickCount64()/1000.*(state==2?1.5:2.5))*.015);target.Y+=target.Height*(1-breath);target.Height*=breath;}auto crop=stableBounds;if(crop.empty())return std::nullopt;Gdiplus::Bitmap bitmap(art.width,art.height,art.width*4,PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(const_cast<uint32_t*>(image.pixels.data())));float ratio=std::min(target.Width/crop.w,target.Height/crop.h);Gdiplus::RectF dest(target.X+(target.Width-crop.w*ratio)/2,target.Y+(target.Height-crop.h*ratio)/2,crop.w*ratio,crop.h*ratio);Gdiplus::ColorMatrix matrix{};for(int i=0;i<5;++i)matrix.m[i][i]=1;matrix.m[3][3]=float(opacity)/100;Gdiplus::ImageAttributes attributes;attributes.SetColorMatrix(&matrix);g.SetInterpolationMode(Gdiplus::InterpolationModeNearestNeighbor);g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);if(g.DrawImage(&bitmap,dest,crop.x,crop.y,crop.w,crop.h,Gdiplus::UnitPixel,&attributes)!=Gdiplus::Ok)return std::nullopt;return index;}
};
inline HBITMAP petThumbnail(const Config&c,int action,const fs::path&staging,int side,bool actionExample=false){PetPreview preview;preview.select(c,action,staging);if(preview.clip().frames.empty())return nullptr;BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=side;info.bmiHeader.biHeight=-side;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;uint32_t*pixels=nullptr;auto bitmap=CreateDIBSection(nullptr,&info,DIB_RGB_COLORS,reinterpret_cast<void**>(&pixels),nullptr,0);if(!bitmap)throw std::runtime_error(tr(TextId::S060));try{std::fill(pixels,pixels+size_t(side)*side,0);Gdiplus::Bitmap surface(side,side,side*4,PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(pixels));Gdiplus::Graphics graphics(&surface);preview.draw(graphics,{0,0,float(side),float(side)},false,100,actionExample&&c.pet==0&&(action==0||action==6)?std::optional<size_t>(0):std::nullopt);return bitmap;}catch(...){DeleteObject(bitmap);throw;}}
}
namespace pet {
class MenuThumbnails{
 ULONG_PTR token=0;int density=0;std::map<int,HBITMAP>cache;
 void clear(){for(auto&item:cache)DeleteObject(item.second);cache.clear();}
public:
 ~MenuThumbnails(){clear();if(token)Gdiplus::GdiplusShutdown(token);}
 HBITMAP get(const Config&pet,int dpi){if(!token){Gdiplus::GdiplusStartupInput input;if(Gdiplus::GdiplusStartup(&token,&input,nullptr)!=Gdiplus::Ok)return nullptr;}if(dpi!=density){clear();density=dpi;}int key=petIdentity(pet.pet,pet.coat,pet.activeCustom);auto found=cache.find(key);if(found!=cache.end())return found->second;HBITMAP bitmap=nullptr;try{bitmap=petThumbnail(pet,0,{},std::max(16,MulDiv(24,dpi,96)));cache.emplace(key,bitmap);return bitmap;}catch(...){if(bitmap)DeleteObject(bitmap);return nullptr;}}
};
}
