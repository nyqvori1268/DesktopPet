#include "core.h"
#include "settings_logic.h"
#include <iostream>
#include <filesystem>
#include <fstream>
using namespace pet;
static unsigned checks=0;
static void check(bool value){++checks;if(!value)throw std::runtime_error("v155 settings regression");}
int main(){try{
 Config original;original.rename("MyName");original.enableTimerModes();original.timers.at(Mode::Interval).start(1000);const auto saved=original.json().dump();
 for(auto schema:{Json(3),Json(99),Json(0),Json(-1)}){auto future=original.json();future["schema"]=schema;auto bytes=future.dump();Config c=original;check(c.load(future,true)==ConfigLoadStatus::Unsupported);check(!c.settingsWritable&&c.name=="MyName"&&c.json().dump()==saved&&future.dump()==bytes);check(c.load(original.json(),true)==ConfigLoadStatus::Success&&!c.settingsWritable);}
 for(auto bad:{Json("2"),Json(true),Json(1.5)}){auto j=original.json();j["schema"]=bad;Config c=original;check(c.load(j,true)==ConfigLoadStatus::Corrupt&&c.json().dump()==saved);}
 Config c;check(c.load(Json{},false)==ConfigLoadStatus::Missing);check(c.load(Json::Array{},false)==ConfigLoadStatus::Corrupt);
 for(bool restore:{false,true}){Config migrated;check(migrated.load(Json::parse(saved),restore)==ConfigLoadStatus::Success&&migrated.settingsWritable);check(migrated.effectiveName()=="MyName");if(restore)check(migrated.json().dump()==saved);}
 for(int language=0;language<3;++language)check(*tr(TextId::SettingsProtected,Language(language)));
 for(bool a:{false,true})for(bool b:{false,true})for(bool writable:{false,true})for(bool newer:{false,true}){auto choice=chooseSettings(a,b,writable,newer);check(choice.write==(writable?SettingsFile::Portable:SettingsFile::Local));}
 std::cout<<"PASS "<<checks<<" v155 schema statuses, sticky protection, old settings/timers and source selection checks\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<"\n";return 1;}}
