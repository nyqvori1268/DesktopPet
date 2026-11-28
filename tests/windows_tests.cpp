#include "platform.h"
#include "custom_pet.h"
#include "ocean.h"
#include "renewed_pet.h"
#include <bcrypt.h>
#include <iostream>
using namespace pet;
static void require(bool value,const char*text){if(!value)throw std::runtime_error(text);}
int wmain(int argc,wchar_t**argv){try{
 require(secureDllLoading(),"System32 DLL policy");
 if(argc==3&&std::wstring(argv[1])==L"--renewed-resources"){
  HMODULE module=LoadLibraryExW(argv[2],nullptr,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE);require(module!=nullptr,"built DesktopPet loads as data only");
  try{for(int pet:{0,1,3,4})for(int coat=0;coat<builtinCoats(pet);++coat){int index=renewedAppearance(pet,coat);auto resource=FindResourceW(module,MAKEINTRESOURCEW(301+index),RT_RCDATA);require(resource!=nullptr,"all sixteen original coat IDs have renewed resources");auto loaded=LoadResource(module,resource);auto bytes=static_cast<const unsigned char*>(LockResource(loaded));auto size=SizeofResource(module,resource);require(bytes&&size,"renewed resource bytes available");std::vector<unsigned char>data(bytes,bytes+size);RenewedPet art;art.select(pet,coat,data);require(art.clip().frames.size()==size_t(pet==0?30:6),"native poses and corrected cat clips available");auto original=readBytes(fs::path(PET_TEST_FIXTURES).parent_path().parent_path()/L"assets"/L"renewed"/(L"pet-"+std::to_wstring(pet)+L"-"+std::to_wstring(coat)+L".ocp"));require(sha256(data)==sha256(original),"embedded art matches the selected coat source exactly");}}
  catch(...){FreeLibrary(module);throw;}FreeLibrary(module);std::cout<<"PASS sixteen embedded renewed appearances, original coat IDs and native poses\n";return 0;
 }

 if(argc==3&&std::wstring(argv[1])==L"--dll-policy"){
  auto dir=fs::temp_directory_path()/L"DesktopPet-store-tests"/wide(randomId());fs::create_directories(dir);auto name=L"DesktopPetProbe-"+wide(randomId())+L".dll";auto file=dir/name;fs::copy_file(argv[2],file);auto previous=fs::current_path();
  try{HMODULE module=LoadLibraryExW(file.c_str(),nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);require(module!=nullptr,"absolute benign fixture DLL is valid");auto probe=reinterpret_cast<int(*)()>(GetProcAddress(module,"DesktopPetProbe"));require(probe&&probe()==130,"benign fixture export callable");FreeLibrary(module);fs::current_path(dir);module=LoadLibraryW(name.c_str());if(module)FreeLibrary(module);require(!module,"current-directory DLL planting is blocked by actual loader policy");fs::current_path(previous);fs::remove_all(dir);}catch(...){fs::current_path(previous);std::error_code ec;fs::remove_all(dir,ec);throw;}std::cout<<"PASS valid absolute test DLL loads but current-directory planting is refused\n";return 0;
 }



 if(argc==3&&std::wstring(argv[1])==L"--ocean-resources"){
  HMODULE module=LoadLibraryExW(argv[2],nullptr,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE);require(module!=nullptr,"built DesktopPet loads as data only");
  try{for(int i=0;i<6;++i){auto resource=FindResourceW(module,MAKEINTRESOURCEW(201+i),RT_RCDATA);require(resource!=nullptr,"all six marine resources linked into executable");auto loaded=LoadResource(module,resource);auto bytes=static_cast<const unsigned char*>(LockResource(loaded));auto size=SizeofResource(module,resource);require(bytes&&size,"resource bytes available");std::vector<unsigned char>data(bytes,bytes+size);auto clip=decodeOcean(data);require(clip.width==128&&clip.height==128&&clip.frames.size()==120,"embedded expanded marine decoding");auto original=readBytes(fs::path(PET_TEST_FIXTURES).parent_path().parent_path()/L"assets"/L"ocean"/(L"marine-"+std::to_wstring(i)+L".ocp"));require(sha256(data)==sha256(original),"resource exactly matches verified source asset");}}
  catch(...){FreeLibrary(module);throw;}FreeLibrary(module);std::cout<<"PASS six embedded ocean resources, exact payloads and native decoding\n";return 0;
 }






 for(int lang=0;lang<3;++lang){setUILanguage(Language(lang));require(utf8(tw(TextId::Close))==tr(TextId::Close,Language(lang)),"native cached translations switch immediately");require(std::wstring(uiFontName()).size()>0,"locale font selected");}setUILanguage(Language::ZhTW);
 auto fixtures=fs::path(wide(PET_TEST_FIXTURES));auto alpha=decodeCustom(fixtures/L"alpha.png");
 require(alpha.width==7&&alpha.height==9&&alpha.frames.size()==1,"native PNG alpha crop");require(alpha.frames[0].pixels[0]==0x80800000,"native PNG premultiplied alpha");
 auto animation=decodeCustom(fixtures/L"disposal.gif");auto expected=Json::parse(readText(fixtures/L"disposal.json"));
 require(animation.width==int(expected["width"].num())&&animation.height==int(expected["height"].num()),"GIF stable crop");
 require(animation.frames.size()==expected["frames"].items().size(),"native GIF frame count");
 for(size_t i=0;i<animation.frames.size();++i){auto&frame=animation.frames[i];auto&pixels=expected["frames"].items()[i].items();require(frame.delay==unsigned(expected["delays"].items()[i].num()),"native GIF timing");require(frame.pixels.size()==pixels.size(),"GIF composite size");for(size_t p=0;p<pixels.size();++p)require(frame.pixels[p]==uint32_t(pixels[p].num()),"GIF partial-frame transparency/disposal composition");}
 std::cout<<"PASS native PNG/GIF alpha, crop, timing, disposal fixtures\n";
 std::vector<unsigned char> abc={'a','b','c'};require(sha256(abc)=="ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad","SHA256 reference");

 auto dir=fs::temp_directory_path()/L"DesktopPet-store-tests"/wide(randomId());try{fs::create_directories(dir);Config c;writeText(dir/L"config.json",c.json().dump());c.name="原子寫入測試";saveConfig(dir/L"config.json",c);Config loaded;loaded.load(Json::parse(readText(dir/L"config.json")),false);require(loaded.name==c.name,"UTF8 atomic configuration");require(wide(utf8(L"小橘🐱"))==L"小橘🐱","UTF8 conversion");fs::remove_all(dir);}catch(...){std::error_code ec;fs::remove_all(dir,ec);throw;}
 std::cout<<"PASS Windows SHA256 / atomic config / UTF8\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL: "<<e.what()<<"\n";return 1;}}
