#include "migration_logic.h"
#include <iostream>
using namespace pet;
static int checks=0;
static void check(bool value){++checks;if(!value)throw std::runtime_error("migration security regression");}
struct Disk{
 bool present=false,busy=false,published=false,staged=false,aborted=false,changed=false;int step=0,fail=0;std::string original;Json document;Config imported;
 Disk(){Config c;c.rename("名🐾");c.enableTimerModes();c.timers.at(Mode::Interval).interval=1800;c.timers.at(Mode::Interval).start(1000);c.profiles[1].files["idle"]=std::string(64,'a')+".gif";document=c.json();original=document.dump();}
 void point(){if(++step==fail)throw std::runtime_error("power loss / IO failure");}
 bool exists(){return present;}bool lockSource(){return !busy;}
 Json readConfig(){point();return document;}
 void begin(){point();staged=true;}
 void copyAsset(const std::string&){point();}
 void writeConfig(const std::string&text){point();check(imported.load(Json::parse(text),true)==ConfigLoadStatus::Success);}
 void verifySource(){point();if(changed)throw std::runtime_error("source changed");}
 void commit(){point();published=true;staged=false;}
 void abort(){aborted=true;staged=false;}
};
int main(){try{
 for(int cut=0;cut<10;++cut){Disk d;d.fail=cut;auto result=importProfile(d);check(d.document.dump()==d.original);check(!d.staged);if(result==MigrationResult::Imported){check(d.published&&d.imported.name=="名🐾"&&!d.imported.startup);check(d.imported.timers.at(Mode::Interval).running);}else check(!d.published);}
 Disk existing;existing.present=true;check(importProfile(existing)==MigrationResult::Exists&&existing.step==0);
 Disk busy;busy.busy=true;check(importProfile(busy)==MigrationResult::Busy&&busy.step==0);
 for(int schema:{0,3,99}){Disk d;d.document["schema"]=schema;auto bytes=d.document.dump();check(importProfile(d)==MigrationResult::Unsupported);check(d.document.dump()==bytes&&!d.staged&&!d.published);}
 Disk corrupt;corrupt.document=Json{};check(importProfile(corrupt)==MigrationResult::Corrupt&&!corrupt.published);
 Disk race;race.changed=true;check(importProfile(race)==MigrationResult::Failed&&!race.published&&race.aborted);
 for(int state=0;state<5;++state){check(startupEnabled(state)==(state==2||state==4));check(startupMayEnable(state)==(state==0));}
 Config c;check(migrationAssets(c).empty());for(auto name:{"../DesktopPet.exe","config.json","trust.json","Updater.exe"})check(!customFileName(name));
 std::cout<<"PASS "<<checks<<" Store migration fault, no-overwrite, schema, source race, timers and StartupTask checks\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<" after "<<checks<<"\n";return 1;}}
