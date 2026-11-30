#pragma once
#include "animal_icons.h"
#include <array>
#include <memory>
namespace pet {
struct NavigationAsset{int resource;const char*file;const char*sha256;};
// Fixed page-ID mapping, independent of locale, ZIP/directory order and pet size.
inline constexpr std::array<NavigationAsset,8> navigationAssets{{
 {501,"home.png","b1785b11f08d689abf39462919db1fc1d5d696c66a69f765b2548cbeeb0e3cf0"},
 {502,"pets.png","33d8bf495d519545fa18098d339806e50674b5b0830c468650706744e6c68aa4"},
 {503,"custom.png","1299529d042c4f02da4a31dfe9c526820af7ef3c8566308e21985c5d72f937bd"},
 {504,"timer.png","648be5ba76f511df71821c3ae31564073944e4e069add74e1aae0987ccf107e4"},
 {505,"dialogue.png","e15c07a53f72d600bf77f438dd8ed0bff05d535f139ff57d8739980cb5bcc1b8"},
 {506,"appearance.png","94c9f04c92b93b6ade20e098b284ec1bf07932122a57e87cf60a382bf5d1e3f2"},
 {507,"settings.png","b1a8fdf32b106ba8292d3d9003968b14d129d7e63acad78c9afca4a588438754"},
 {508,"about.png","5d6993cc8614a6f4042ff835446c5de2301238d68a32db04a23385c841c38ac4"},
}};
class NavigationIcons{
 struct StreamRelease{void operator()(IStream*p)const{if(p)p->Release();}};
 struct Entry{std::unique_ptr<IStream,StreamRelease>stream;std::unique_ptr<Gdiplus::Bitmap>bitmap;Entry()=default;Entry(Entry&&)=default;Entry&operator=(Entry&&other)noexcept{bitmap.reset();stream.reset();stream=std::move(other.stream);bitmap=std::move(other.bitmap);return *this;}};
 std::array<Entry,8>cache;bool loaded=false;
#ifdef PET_NAVIGATION_TESTING
 unsigned loads=0,decodes=0;
#endif
 static Entry decode(const unsigned char*bytes,size_t size,const char*expected){
  Entry result;static constexpr unsigned char magic[]{137,80,78,71,13,10,26,10};
  if(!bytes||size<33||size>1024*1024||!std::equal(std::begin(magic),std::end(magic),bytes))return result;
  auto big=[&](int at){return unsigned(bytes[at])<<24|unsigned(bytes[at+1])<<16|unsigned(bytes[at+2])<<8|unsigned(bytes[at+3]);};
  if(big(16)!=96||big(20)!=96||bytes[24]!=8||bytes[25]!=6)return result;
  if(sha256(std::vector<unsigned char>(bytes,bytes+size))!=expected)return result;
  IStream*stream=nullptr;if(FAILED(CreateStreamOnHGlobal(nullptr,TRUE,&stream)))return result;result.stream.reset(stream);ULONG written=0;
  if(FAILED(stream->Write(bytes,ULONG(size),&written))||written!=size)return {};
  LARGE_INTEGER start{};if(FAILED(stream->Seek(start,STREAM_SEEK_SET,nullptr)))return {};
  result.bitmap.reset(Gdiplus::Bitmap::FromStream(stream,FALSE));
  if(!result.bitmap||result.bitmap->GetLastStatus()!=Gdiplus::Ok||result.bitmap->GetWidth()!=96||result.bitmap->GetHeight()!=96)return {};
  return result;
 }
public:
 void clear(){for(auto&entry:cache){entry.bitmap.reset();entry.stream.reset();}loaded=false;}
 void load(HMODULE module){if(loaded)return;loaded=true;
#ifdef PET_NAVIGATION_TESTING
 ++loads;
#endif
  for(size_t page=0;page<cache.size();++page)try{auto resource=FindResourceW(module,MAKEINTRESOURCEW(navigationAssets[page].resource),RT_RCDATA);if(!resource)continue;auto size=SizeofResource(module,resource);auto bytes=static_cast<const unsigned char*>(LockResource(LoadResource(module,resource)));
#ifdef PET_NAVIGATION_TESTING
 ++decodes;
#endif
   cache[page]=decode(bytes,size,navigationAssets[page].sha256);
  }catch(...){cache[page].bitmap.reset();cache[page].stream.reset();}
 }
 bool available(int page)const{return page>=0&&page<8&&cache[size_t(page)].bitmap!=nullptr;}
 void draw(HDC dc,int page,int x,int y,int side,COLORREF fallbackColor){page=std::clamp(page,0,7);if(available(page)){Gdiplus::Graphics g(dc);g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);g.SetCompositingMode(Gdiplus::CompositingModeSourceOver);Gdiplus::ImageAttributes edge;edge.SetWrapMode(Gdiplus::WrapModeTileFlipXY);if(g.DrawImage(cache[size_t(page)].bitmap.get(),Gdiplus::Rect(x,y,side,side),0,0,96,96,Gdiplus::UnitPixel,&edge)==Gdiplus::Ok)return;}drawAnimalIcon(dc,page,float(x),float(y),float(side),fallbackColor);}
#ifdef PET_NAVIGATION_TESTING
 unsigned testLoads()const{return loads;}unsigned testDecodes()const{return decodes;}
 Gdiplus::Bitmap*testBitmap(int page)const{return cache[size_t(page)].bitmap.get();}
 void testCorrupt(int page,const std::vector<unsigned char>&bytes){cache[size_t(page)]=decode(bytes.data(),bytes.size(),navigationAssets[size_t(page)].sha256);}
#endif
};
}
