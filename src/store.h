#pragma once
#include "platform.h"
#include "migration_logic.h"
namespace pet {
inline constexpr UINT StartupResult=WM_APP+40;
class StoreApartment{public:StoreApartment();~StoreApartment();StoreApartment(const StoreApartment&)=delete;StoreApartment&operator=(const StoreApartment&)=delete;};
fs::path storeLocalFolder();
fs::path legacyDataFolder();
bool prepareStoreData(HINSTANCE instance);
MigrationResult migrateData(const fs::path&source,const fs::path&assets,const fs::path&destination);
void requestStartup(bool enabled,HWND notify);
void requestStartupState(HWND notify,bool preferences=false);
void openStore(HWND owner);
void openPrivacy(HWND owner);
// Shared native data IO: fixed filenames, no reparse/hardlink traversal.
class DataPathLock{
 std::vector<HANDLE>handles;
public:
 explicit DataPathLock(const fs::path&directory);
 ~DataPathLock();
 DataPathLock(const DataPathLock&)=delete;DataPathLock&operator=(const DataPathLock&)=delete;
};
std::vector<unsigned char>readDataFile(const fs::path&path,size_t limit=16*1024*1024);
}
