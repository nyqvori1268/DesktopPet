#pragma once
#include "json.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
namespace pet {
// Append-only stable IDs; never persist a translated caption or visual order.
inline constexpr std::array<const char*,12> decorationIds{"classic","sweet-paw","love-story","shining-stars","dreamy-clouds","sweet-ribbon","retro-pixel","royal-crown","sakura-story","forest-fairy","ocean-treasure","moonlit-galaxy"};
inline int decorationIndex(const std::string&id){for(size_t i=0;i<decorationIds.size();++i)if(id==decorationIds[i])return int(i);return 0;}
inline int styleBound(const Json&j,int fallback,int low,int high){auto value=j.num(fallback);if(!std::isfinite(value))value=fallback;return int(std::clamp(value,double(low),double(high)));}
struct PanelStyle{
 std::string id="classic";bool customColors=false;unsigned background=0xffffff,border=0x888888,text=0x202a3a;int font=14,opacity=100;
 void load(const Json&j){id=decorationIds[size_t(decorationIndex(j["id"].str()))];customColors=j["customColors"].boolean();background=unsigned(styleBound(j["background"],0xffffff,0,0xffffff));border=unsigned(styleBound(j["border"],0x888888,0,0xffffff));text=unsigned(styleBound(j["text"],0x202a3a,0,0xffffff));font=styleBound(j["font"],14,10,24);opacity=styleBound(j["opacity"],100,20,100);}
 Json json()const{Json j;j["id"]=decorationIds[size_t(decorationIndex(id))];j["customColors"]=customColors;j["background"]=int(background);j["border"]=int(border);j["text"]=int(text);j["font"]=font;j["opacity"]=opacity;return j;}
 bool operator==(const PanelStyle&other)const{return std::tie(id,customColors,background,border,text,font,opacity)==std::tie(other.id,other.customColors,other.background,other.border,other.text,other.font,other.opacity);}
};
struct PetAppearance{
 PanelStyle nameplate,bubble;int seconds=4;bool synchronized=false;
 void load(const Json&j){nameplate.load(j["nameplate"]);bubble.load(j["bubble"]);seconds=styleBound(j["seconds"],4,1,30);synchronized=j["synchronized"].boolean();}
 Json json()const{Json j;j["nameplate"]=nameplate.json();j["bubble"]=bubble.json();j["seconds"]=seconds;j["synchronized"]=synchronized;return j;}
 // Synchronization changes only the IDs on an explicit user action. Personal
 // colors/font/alpha remain independent and are never silently reset.
 void select(bool speech,int index){auto id=decorationIds[size_t(std::clamp(index,0,11))];(speech?bubble:nameplate).id=id;if(synchronized)(speech?nameplate:bubble).id=id;}
 void sync(bool value,bool fromBubble=false){synchronized=value;if(value)(fromBubble?nameplate:bubble).id=(fromBubble?bubble:nameplate).id;}
};
inline int panelOpacity(int petPercent,int independent,bool bubble){return bubble?std::clamp(independent,20,100):std::clamp(petPercent,20,100)*std::clamp(independent,20,100)/100;}
struct DecorationInsets{int x,y,tail;};
inline DecorationInsets decorationInsets(int index,int dpi,bool bubble){double s=std::max(1,dpi)/96.;return {int(std::ceil((index?28:12)*s)),int(std::ceil((bubble?(index?14:10):(index?8:4))*s)),bubble?int(std::ceil(10*s)):0};}
inline int petIdentity(int species,int coat,int custom){return species==2?22+std::clamp(custom,0,2):species==0?std::clamp(coat,0,4):species==1?5+std::clamp(coat,0,4):species==3?10+std::clamp(coat,0,4):species==4?15:species==5?16+std::clamp(coat,0,2):19+std::clamp(coat,0,2);}
struct CenterLayout{int sidebar,contentWidth,columns,margin;};
inline CenterLayout centerLayout(int width,int dpi){int m=std::max(1,16*dpi/96),nav=std::max(1,180*dpi/96),available=std::max(1,width-nav-2*m);return {nav,available,std::max(1,available/std::max(1,150*dpi/96)),m};}
}
