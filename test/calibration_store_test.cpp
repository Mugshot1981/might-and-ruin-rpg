#include "calibration_store.h"
#include "kalibratie.h"
#include "Preferences.h"
#include <assert.h>
#include <iostream>

static void fill(uint32_t version) {
  fake_nvs::state()=fake_nvs::Storage();
  float bases[37][3];
  int patterns[12][6][3] = {};
  bool ready[12] = {};
  for(int t=0;t<37;++t)for(int s=0;s<3;++s)bases[t][s]=1800;
  for(int p=0;p<12;++p)for(int d=0;d<6;++d)patterns[p][d][0]=200+p*50+d*10;
  ready[0]=ready[5]=true;
  fake_nvs::put("base",bases);
  fake_nvs::put("ver",version);
  fake_nvs::put("baseok",true);
  fake_nvs::put("pattern",patterns);
  fake_nvs::put("ready",ready);
  if(version==3) {
    fake_nvs::state().keys["pattern"].resize(sizeof(int)*6*6*3);
    fake_nvs::state().keys["ready"].resize(6);
  }
}
int main() {
  fill(4);
  const auto original=fake_nvs::state().keys;
  assert(rpg::loadPhysicalCalibration());
  assert(baselineGereed && baseline[36][2]==1800);
  assert(rpg::calibrationStatus().patterns==2 && rpg::calibrationStatus().version==4);
  assert(rpg::physicalCalibration().ready[5]);
  assert(fake_nvs::state().keys==original);
  assert(fake_nvs::state().readOnly.size()==1 && fake_nvs::state().readOnly[0]);
  assert(fake_nvs::state().namespaces[0]=="hexcal37");
  fill(3);
  assert(rpg::loadPhysicalCalibration());
  assert(rpg::physicalCalibration().ready[5] && !rpg::physicalCalibration().ready[6]);
  fill(999);
  assert(!rpg::loadPhysicalCalibration() && !baselineGereed);
  fill(4); fake_nvs::state().keys["pattern"].pop_back();
  assert(!rpg::loadPhysicalCalibration() && !baselineGereed);
  fill(4); fake_nvs::state().shortRead=true;
  assert(!rpg::loadPhysicalCalibration() && !baselineGereed);
  fill(4); fake_nvs::state().exists=false;
  assert(!rpg::loadPhysicalCalibration());
  for(bool readOnly:fake_nvs::state().readOnly) assert(readOnly);
  std::cout << "Calibration storage: all checks passed\n";
}
