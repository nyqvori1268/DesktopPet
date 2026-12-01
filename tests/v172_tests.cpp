#include "nameplate_layout.h"
#include "appearance_logic.h"
#include "ui_refinement_logic.h"
#include "core.h"
#include "center_logic.h"
#include <iostream>
using namespace pet;
static unsigned checks=0;
static void require(bool ok,const char*why){++checks;if(!ok)throw std::runtime_error(why);}
int main(){try{for(bool top:{false,true}){require(desktopTopmost(top,false)==top&&!desktopTopmost(top,true),"settings temporarily demotes desktop band without changing configured choice");}

 // Apply-only controls keep a fixed normalized preview and bounded row width.
 require(centerPetScale==100&&centerPetOpacity==100,"center preview ignores desktop size and opacity");
 for(int available:{1,160,320,480,1200})require(boundedPetSliderWidth(available)==std::min(320,available),"pet sliders stay bounded and shrink in narrow windows");
 // Measured preview behavior replaces the old fixed-showcase/offset contract.
 for(int dpi:{96,120,144,192,288,384})for(int scale:{50,75,100,150,200,300})for(int mask=0;mask<4;++mask)for(bool longText:{false,true})for(auto contour:{std::pair<int,int>{80,80},{40,80},{80,32}}){
  float d=float(dpi)/96;auto pet=previewPetSize(previewPetExtent(scale,dpi),contour.first,contour.second);pet.w*=1.02f;pet.h*=1.02f;PreviewSize bubble=mask&1?PreviewSize{180*d,(longText?180.f:48.f)*d}:PreviewSize{};PreviewSize name=mask&2?PreviewSize{(longText?210.f:96.f)*d,32*d}:PreviewSize{};
  float width=268*d,height=preferredPreviewHeight(width,600*d,pet,bubble,name,d);auto group=layoutPreviewGroup(width,height,pet,bubble,name,8*d,8*d);auto box=group.bounds;
  require(std::abs(box.x+box.w/2-width/2)<.01f*d&&std::abs(box.y+box.h/2-height/2)<.01f*d,"actual preview group horizontally and vertically centered");
  require(box.x>=8*d-.01f&&box.y>=8*d-.01f&&box.x+box.w<=width-8*d+.01f&&box.y+box.h<=height-8*d+.01f,"whole group fits without clipping");
  require(group.pet.w>0&&std::abs(group.pet.w/group.pet.h-float(contour.first)/contour.second)<.0001f,"visible alpha contour aspect ratio retained");
  if(mask&1)require(std::abs(group.pet.y-group.bubble.y-group.bubble.h-8*d*group.zoom)<.02f*d,"bubble-pet gap comes from measured edges");else require(group.bubble.w==0&&group.bubble.h==0,"hidden bubble reserves no region");
  if(mask&2)require(std::abs(group.nameplate.y-group.pet.y-group.pet.h-8*d*group.zoom)<.02f*d,"pet-nameplate gap comes from measured edges");else require(group.nameplate.w==0&&group.nameplate.h==0,"hidden nameplate reserves no region");
  require(group.zoom<=1&&group.zoom>0,"presentation scale bounded and separate from saved settings");
  if(scale==100&&mask==3&&!longText&&contour.first==80&&contour.second==80)require(std::abs(height/d-232)<.01f&&group.zoom==1,"normal scene uses232-DIP preview without shrinking text");
  if(scale==100&&mask==0)require(height<232*d,"hiding both decorations reduces required preview space");
  if(longText&&(mask&1))require(height>preferredPreviewHeight(width,600*d,pet,PreviewSize{180*d,48*d},name,d),"long text expands required preview space relative to short text");
 }
 require(!previewVisible(previewPetSize(96,0,0)),"missing/empty alpha contour has no phantom pet box");
 const char*disabled[]{"取消置頂","Disable Always on Top","最前面表示を解除"};const char*enabled[]{"保持置頂","Enable Always on Top","常に最前面に表示"};
 for(int locale=0;locale<3;++locale){require(std::string(tr(TextId::DisableTopmost,Language(locale)))==disabled[locale],"exact disabled topmost caption in all3 languages");require(std::string(tr(TextId::EnableTopmost,Language(locale)))==enabled[locale],"exact enabled topmost caption in all3 languages");}
 for(bool before:{false,true})for(bool local:{false,true})for(bool external:{false,true}){Config base,draft,live;base.top=before;draft=base;draft.top=local;draft.scale=175;live=base;live.top=external;live.pass=true;live.x=-1000;live.enableTimerModes();live.timers.at(Mode::Countdown).start(now());auto timers=live.timers.json().dump();syncCenterTopmost(base,draft,external);require(base.top==external&&draft.top==(local==before?external:local),"rebase untouched topmost and preserve explicit draft");require(draft.scale==175,"external topmost keeps unrelated draft");auto merged=mergeCenterSettings(base,draft,live);require(merged.top==draft.top&&merged.scale==175&&merged.pass&&merged.x==-1000&&merged.timers.json().dump()==timers,"apply never stale-copies topmost,position,pass-through or timers");Config restarted;require(restarted.load(merged.json(),true)==ConfigLoadStatus::Success&&restarted.top==merged.top,"both topmost states persist across schema2 restart/update");}
 for(int dpi:{96,120,144,192,288,384})for(int font:{10,14,18,24})for(int style=0;style<12;++style){
  auto baseline=nameplateMetrics(dpi,0,font);auto ornament=decorationInsets(style,dpi,false),speech=decorationInsets(style,dpi,true);
  for(int scale:{50,75,100,150,200,300}){
   Config c;c.scale=scale;c.appearance().nameplate.font=font;c.appearance().bubble.font=font;
   auto m=nameplateMetrics(dpi,0,c.appearance().nameplate.font);require(m.font==uiPixels(font,dpi),"configured DIP font uses DPI, never pet scale or old 10-DIP minimum");
   require(m.font==baseline.font&&m.padX==baseline.padX&&m.padY==baseline.padY&&m.diameter==baseline.diameter,"font/padding/frame geometry invariant across pet scale");
   auto textBox=nameplateSize(12.5*m.font,1.4*m.font,m);auto original=nameplateSize(12.5*baseline.font,1.4*baseline.font,baseline);require(textBox.w==original.w&&textBox.h==original.h,"measured text box independent of pet scale");
   require(decorationInsets(style,dpi,false).y==ornament.y&&decorationInsets(style,dpi,true).y==speech.y,"all24 ornament insets independent of pet scale");
   if(style)require(ornament.y==int(std::ceil(8*dpi/96.)),"v171 compact vertical padding preserved");
   require(previewPetExtent(scale,dpi)==float(scale*dpi)/100,"preview body alone follows percent and DPI before fixed showcase zoom");
   require(c.appearance().nameplate.font==font&&c.appearance().bubble.font==font,"scaling calculations do not rewrite user font values");
   for(const char*name:{"A","WWWWWWWWWWWW","貓","中文日文混合","あ","あいうえおか"})require(petNameMetrics(name).valid,"short and longest legal multilingual names");
   for(auto body:{UiRect{-1500,-800,48*scale/100,96*scale/100},UiRect{-800,-300,96*scale/100,72*scale/100}}){UiRect work{-1920,-1080,1920,1040};auto target=accessoryPlacement(body,work,textBox.w,textBox.h,uiPixels(5,dpi));if(target)require(contains(work,*target)&&!overlaps(body,*target),"independent frame safely placed on negative-coordinate monitor");}
  }
 }
 Config configured;configured.enableTimerModes();configured.timers.at(Mode::Countdown).start(now());
 for(int i=0;i<25;++i){auto&a=configured.appearances[size_t(i)];a.nameplate.font=10+i%15;a.bubble.font=24-i%15;a.nameplate.id=decorationIds[size_t(i%12)];a.bubble.id=decorationIds[size_t((i+3)%12)];a.nameplate.customColors=true;a.nameplate.background=unsigned(i*100);}
 auto appearance=configured.json()["appearances"].dump(),timers=configured.timers.json().dump();
 for(int scale:{50,75,100,150,200,300}){configured.scale=scale;auto json=configured.json();require(json["schema"].num()==2&&json["appearances"].dump()==appearance,"all25 fonts/styles/colors preserved, no schema change");Config loaded;require(loaded.load(json,true)==ConfigLoadStatus::Success,"existing schema2 upgrade remains supported");for(int i=0;i<25;++i)require(loaded.appearances[size_t(i)].json().dump()==configured.appearances[size_t(i)].json().dump(),"round-trip preserves independent per-pet appearance");require(configured.timers.json().dump()==timers,"text scaling does not modify timers");}
 auto legacy=configured.json();legacy["schema"]=1;Config upgraded;require(upgraded.load(legacy,true)==ConfigLoadStatus::Success&&upgraded.schema==2,"v160 schema1 upgrade gate remains supported");
 std::cout<<"PASS "<<checks<<" independent fonts/24 styles/6 scales/6 DPI/4 fonts,25-profile persistence and safe placement\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<" after "<<checks<<"\n";return 1;}}
