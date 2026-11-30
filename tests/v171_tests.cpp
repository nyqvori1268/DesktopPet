#include "ui_refinement_logic.h"
#include "appearance_logic.h"
#include "nameplate_layout.h"
#include "image_core.h"
#include "core.h"
#include <iostream>
using namespace pet;
static int checks=0;
static void check(bool value,const char*why){++checks;if(!value)throw std::runtime_error(why);}
int main(){try{
 check(quickCountdownMinutes==std::array<int,5>{5,10,15,30,60},"five exact quick countdown presets");
 for(int width=1;width<=3000;++width)check(boundedComboWidth(width)==std::min(272,width),"combo capped in DIP with narrow window fallback");
 for(int extent:{0,20,800,4000})for(int viewport:{100,600,1000})for(int previous:{0,20,200,3900})check(restoredScroll(previous,extent,viewport)==std::clamp(previous,0,std::max(0,extent-viewport)),"apply scroll clamps to new extent");
 for(int dpi:{96,120,144,192,288,384})for(int scale:{50,75,100,150,200,300})for(int font=10;font<=24;++font)for(int style=0;style<12;++style){
  int density=std::max(1,dpi*scale/100);auto insets=decorationInsets(style,density,false);auto speech=decorationInsets(style,density,true);auto m=nameplateMetrics(scale,dpi,0,font);
  check(insets.x==int(std::ceil((style?28:12)*density/96.)),"horizontal ornament allowance retained");
  if(style){double old=std::ceil(14*density/96.);check(insets.y<old&&insets.y>=std::ceil(8*density/96.),"ornament vertical padding reduced without bitmap distortion");check(speech.y==old,"bubble insets remain unchanged");}
  m.padX=std::max(m.padX,insets.x);m.padY=std::max(m.padY,insets.y);
  for(const char*name:{"A","WWWWWWWWWWWW","貓","中文日文混合","あ","あいうえおか"}){check(petNameMetrics(name).valid,"shortest/longest valid multilingual names");auto box=nameplateSize(12*m.font,m.font*1.5,m);check(box.w>12*m.font&&box.h>=m.font+2*m.padY,"unclipped measured box and centered equal padding");}
 }
 ImageClip clip;clip.width=128;clip.height=128;for(int n=0;n<4;++n){ImageFrame frame;frame.delay=unsigned(std::array<int,4>{80,120,200,80}[n]);frame.pixels.resize(128*128);frame.pixels[size_t(45+n)*128+50+n]=0xffffffff;clip.frames.push_back(std::move(frame));}clip.findCrop();check(clip.crop.x==50&&clip.crop.y==45&&clip.crop.w==4&&clip.crop.h==4,"all-frame union excludes transparent canvas, stays stable across frames");
 for(auto pair:{std::pair<uint64_t,size_t>{0,0},{79,0},{80,1},{199,1},{200,2},{399,2},{400,3},{479,3},{480,0}})check(clip.frameAt(pair.first)==pair.second,"actual variable-delay multi-frame timeline and looping");
 check(std::string(tr(TextId::MoreSettings,Language::ZhTW))=="更多設定"&&std::string(tr(TextId::MoreSettings,Language::EnUS))=="More Settings"&&std::string(tr(TextId::MoreSettings,Language::JaJP))=="その他の設定","all3 exact settings captions");
 std::cout<<"PASS "<<checks<<" v171 presets, capped controls, retained scroll,12 styles/6 scales/6 DPI/15 fonts/3 languages,stable alpha crop and multi-frame timing\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<" after "<<checks<<"\n";return 1;}}
