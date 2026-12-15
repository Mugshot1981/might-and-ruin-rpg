#include "sd_service.h"
#include <cassert>
#include <iostream>
#include <vector>
FakeSD SD;
static std::string bytes(const char* p){return fake_sd::disk().nodes.at(p)->bytes;}
static bool collect(void* ctx,const rpg::SdEntry& e){static_cast<std::vector<rpg::SdEntry>*>(ctx)->push_back(e);return true;}
int main(){
 using namespace rpg;std::string path;
 assert(sdPath("/rpg/images/cards",path)&&path=="/rpg/images/cards");
 for(const char* p:{"/assets","/rpg2","/rpg/../assets","/rpg/%2e%2e","/rpg/a\\b","/rpg//a","/rpg/.mr-part","/rpg/hidden. ","/rpg/a?b"})assert(!sdPath(p,path));
 assert(sdPath("/rpg/",path)&&path=="/rpg");assert(sdName("Wooden stick (1).png"));
 fake_sd::disk()=fake_sd::Disk();SdService s;assert(s.begin());assert(s.ready());
 assert(s.mkdir("/rpg/images","cards")==SdError::Ok);assert(s.mkdir("/assets","x")==SdError::Invalid);
 const uint8_t data[]={0,1,2,255,0,17};const uint32_t crc=sdCrc32(0xffffffff,data,sizeof(data))^0xffffffff;
 assert(s.beginUpload("/rpg/images/cards","test.bin",sizeof(data),1,7,100)==SdError::Ok);
 assert(s.busy());assert(s.mkdir("/rpg","audio")==SdError::Busy);
 assert(s.writeChunk(2,7,0,data,3,200)!=SdError::Ok);assert(s.received()==0);
 assert(s.writeChunk(1,7,0,data,3,200)==SdError::Ok);assert(s.writeChunk(1,7,0,data,3,200)==SdError::Offset);assert(s.received()==3);
 assert(s.writeChunk(1,7,3,data+3,3,300)==SdError::Ok);assert(s.finishUpload(1,7,crc)==SdError::Ok);
 assert(bytes("/rpg/images/cards/test.bin")==std::string(reinterpret_cast<const char*>(data),sizeof(data)));
 const std::string old=bytes("/rpg/images/cards/test.bin");
 assert(s.beginUpload("/rpg/images/cards","test.bin",6,1,8,400)==SdError::Ok);assert(s.writeChunk(1,8,0,data,3,500)==SdError::Ok);
 assert(s.finishUpload(1,8,crc)==SdError::Integrity);assert(bytes("/rpg/images/cards/test.bin")==old);assert(!s.busy());
 assert(s.beginUpload("/rpg/images/cards","test.bin",6,1,9,600)==SdError::Ok);assert(s.writeChunk(1,9,0,data,6,700)==SdError::Ok);
 assert(s.finishUpload(1,9,crc+1)==SdError::Integrity);assert(bytes("/rpg/images/cards/test.bin")==old);
 assert(s.beginUpload("/rpg/images/cards","test.bin",6,1,10,800)==SdError::Ok);s.tick(61000);assert(!s.busy());assert(bytes("/rpg/images/cards/test.bin")==old);
 assert(s.beginUpload("/rpg/images/cards","test.bin",6,1,11,62000)==SdError::Ok);fake_sd::disk().failWrite=true;
 assert(s.writeChunk(1,11,0,data,6,62001)==SdError::Io);fake_sd::disk().failWrite=false;assert(!s.busy());assert(bytes("/rpg/images/cards/test.bin")==old);
 std::vector<SdEntry> entries;SdListing listing;assert(s.list("/rpg/images/cards",0,listing,&entries,collect)==SdError::Ok);assert(entries.size()==1&&entries[0].name=="test.bin");
 assert(!s.openRead("/assets/wargame.png"));assert(s.openRead("/rpg/images/cards/test.bin"));
 // Recover an interrupted publication with the original file already moved aside.
 assert(SD.rename("/rpg/images/cards/test.bin","/rpg/.mr-backup"));
 {auto f=SD.open("/rpg/.mr-target",FILE_WRITE);f.write(reinterpret_cast<const uint8_t*>("/rpg/images/cards/test.bin"),sizeof("/rpg/images/cards/test.bin")-1);f.close();}
 SdService reboot;assert(reboot.begin());assert(bytes("/rpg/images/cards/test.bin")==old);
 // The last rename fails after moving the old file: recovery must put the old bytes back.
 assert(reboot.beginUpload("/rpg/images/cards","test.bin",6,1,20,70000)==SdError::Ok);
 assert(reboot.writeChunk(1,20,0,data,6,70001)==SdError::Ok);
 fake_sd::disk().failRenameAt=fake_sd::disk().renameCalls+2;
 assert(reboot.finishUpload(1,20,crc)==SdError::Io);assert(bytes("/rpg/images/cards/test.bin")==old);assert(reboot.ready());
 fake_sd::disk().failRenameAt=0;
 // A reboot after successful publication keeps the new target and removes the old backup.
 {auto f=SD.open("/rpg/.mr-backup",FILE_WRITE);f.write(data,3);f.close();
  f=SD.open("/rpg/.mr-target",FILE_WRITE);const char* target="/rpg/images/cards/test.bin";f.write(reinterpret_cast<const uint8_t*>(target),std::strlen(target));f.close();}
 SdService published;assert(published.begin());assert(bytes("/rpg/images/cards/test.bin")==old&&!SD.exists("/rpg/.mr-backup"));
 assert(published.mkdir("/rpg","many")==SdError::Ok);
 for(int i=0;i<57;++i)assert(published.mkdir("/rpg/many",("folder-"+std::to_string(i)).c_str())==SdError::Ok);
 entries.clear();assert(published.list("/rpg/many",0,listing,&entries,collect)==SdError::Ok);assert(entries.size()==50&&listing.more&&listing.next==50);
 entries.clear();assert(published.list("/rpg/many",50,listing,&entries,collect)==SdError::Ok);assert(entries.size()==7&&!listing.more);
 fake_sd::disk().capacity=SD.usedBytes()+4096;assert(published.beginUpload("/rpg","large.bin",1,1,21,0)==SdError::NoSpace);assert(!published.busy());
 fake_sd::disk().present=false;SdService absent;assert(!absent.begin());assert(absent.mkdir("/rpg","x")==SdError::Unavailable);
 std::cout<<"SD service: confined paths, folders, binary chunks, wrong-owner/offset rejection, CRC/size, interruption, I/O failure and recovery passed\n";
}
