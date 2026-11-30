#pragma once
#include "core.h"
#include "platform.h"
#include "ui_refinement_logic.h"
namespace pet {
struct DesktopMenuCommands{UINT quick,profile,size,opacity,visibility,top,pass,settings,exit;};
struct ReminderMenuCommands{UINT acknowledge,snooze5,snooze10,snooze15,snoozeCustom;};
inline void appendReminderMenu(HMENU menu,const ReminderMenuCommands&ids){
 AppendMenuW(menu,MF_STRING,ids.acknowledge,tw(TextId::S114));
 AppendMenuW(menu,MF_STRING,ids.snooze5,tw(TextId::S115));AppendMenuW(menu,MF_STRING,ids.snooze10,tw(TextId::S116));AppendMenuW(menu,MF_STRING,ids.snooze15,tw(TextId::S117));AppendMenuW(menu,MF_STRING,ids.snoozeCustom,tw(TextId::S118));
 AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
}
inline std::wstring escapedMenuCaption(const std::wstring&text){std::wstring result;for(auto ch:text){result+=ch;if(ch==L'&')result+=ch;}return result;}
inline HMENU buildDesktopPetMenu(const Config&c,const DesktopMenuCommands&ids,const ReminderMenuCommands*reminder=nullptr){
 HMENU menu=CreatePopupMenu(),quick=CreatePopupMenu(),profiles=CreatePopupMenu();
 if(!menu||!quick||!profiles){if(menu)DestroyMenu(menu);if(quick)DestroyMenu(quick);if(profiles)DestroyMenu(profiles);throw std::runtime_error(tr(TextId::S060));}
 if(reminder)appendReminderMenu(menu,*reminder);
 const TextId labels[]{TextId::S122,TextId::QuickTen,TextId::QuickFifteen,TextId::S125,TextId::S126};
 for(int i=0;i<5;++i)AppendMenuW(quick,MF_STRING,ids.quick+i,tw(labels[i]));
 for(int slot=0;slot<3;++slot){auto&profile=c.profiles[size_t(slot)];AppendMenuW(profiles,MF_STRING|(profile.ready()?0:MF_GRAYED)|(c.pet==2&&c.activeCustom==slot?MF_CHECKED:0),ids.profile+slot*16,escapedMenuCaption(wide(c.profileName(slot))).c_str());}
 AppendMenuW(menu,MF_POPUP,reinterpret_cast<UINT_PTR>(quick),tw(TextId::S127));AppendMenuW(menu,MF_POPUP,reinterpret_cast<UINT_PTR>(profiles),tw(TextId::CustomPage));
 AppendMenuW(menu,MF_STRING,ids.size,tw(TextId::S148));AppendMenuW(menu,MF_STRING,ids.opacity,tw(TextId::S149));AppendMenuW(menu,MF_STRING,ids.visibility,tw(TextId::S153));AppendMenuW(menu,MF_STRING,ids.top,tw(c.top?TextId::DisableTopmost:TextId::EnableTopmost));AppendMenuW(menu,MF_STRING|(c.pass?MF_CHECKED:0),ids.pass,tw(TextId::S151));
 AppendMenuW(menu,MF_SEPARATOR,0,nullptr);AppendMenuW(menu,MF_STRING,ids.settings,tw(TextId::MoreSettings));AppendMenuW(menu,MF_SEPARATOR,0,nullptr);AppendMenuW(menu,MF_STRING,ids.exit,tw(TextId::S159));return menu;
}
}
