#include "combat_feedback.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>
namespace rpg {
namespace {
void mark(BoardOverlay& out,int tile,uint8_t r,uint8_t g,uint8_t b,int facing=-1){
  if(tile<0||tile>=TILE_COUNT)return;
  auto& p=out.tiles[tile];p.active=true;p.individual=false;p.red=r;p.green=g;p.blue=b;p.facing=facing;
}
void dot(BoardOverlay& out,int tile,int led,uint8_t r,uint8_t g,uint8_t b){
  if(tile<0||tile>=TILE_COUNT||led<0||led>=6)return;
  auto& p=out.tiles[tile];if(!p.individual)for(auto& c:p.leds)c=BoardColor();
  p.active=true;p.individual=true;p.leds[led].red=r;p.leds[led].green=g;p.leds[led].blue=b;
}
void hp(BoardOverlay& out,int tile,uint32_t health){
  for(int i=0;i<6;++i){const auto level=healthLevel(health,i);dot(out,tile,i,level==1||level==2?150:level==3?15:0,level==1?0:level==2?70:level==3?145:0,0);}
}
void gradient(BoardOverlay& out,int tile,int error,uint32_t now){
  error=std::min(1200,std::abs(error));
  // Continuous red -> orange -> green; the 140ms crit centre is distinctly luminous.
  const float value=std::max(0.0f,1.0f-float(error)/700.0f);
  const float green=std::min(1.0f,value*1.6f),red=std::min(1.0f,(1.0f-value)*1.8f);
  const float power=error<=70?1.0f:0.42f+value*0.34f;
  for(int led=0;led<6;++led){
    const float shimmer=led==int((now/70)%6)?1.0f:0.83f;
    dot(out,tile,led,uint8_t(255*red*power*shimmer),uint8_t(255*green*power*shimmer),error<=70?35:0);
  }
}
uint64_t streamPath(const CombatGeometry& g,int from,int to){
  uint64_t path=uint64_t(1)<<from;int current=from;
  for(int n=0;n<TILE_COUNT&&current!=to;++n){int next=-1;
    for(int d=0;d<6;++d){int t=skillStep(g,current,d);if(t>=0&&skillDistance(g,t,to)<skillDistance(g,current,to)){next=t;break;}}
    if(next<0)break;
    path|=uint64_t(1)<<next;current=next;
  }return path;
}
}
bool trialSkillFeedback(const CombatEngine& engine,BoardOverlay& out){
  const auto& s=engine.view();const auto& k=s.skills;if(!k.enabled)return false;
  if(weaponRules(s.ruleset))return brakkSkillFeedback(engine,out);
  out.hideKnown=true;const uint32_t now=engine.now();
  if(s.block==CombatBlock::Restore||s.block==CombatBlock::Sensors||s.block==CombatBlock::Remove){
    for(const auto& u:s.units)if(u.id&&(!s.blockedActor||u.id==s.blockedActor))mark(out,u.tile,150,0,90,u.facing);
    return true;
  }
  if(k.health){for(const auto& u:s.units)if(u.id)hp(out,u.tile,u.hp);return true;}
  for(int t=0;t<TILE_COUNT;++t)if(k.fire[t].owner&&engine.certainTile(t)){
    for(int led=0;led<6;++led){const int flame=(now/70+t*13+led*19)%120;dot(out,t,led,150+flame/2,15+flame/2,0);}
  }
  for(const auto& spark:k.sparks)if(spark.tile>=0&&engine.certainTile(spark.tile)){
    if(k.fire[spark.tile].owner&&now%1000<600)continue;
    for(int i=0;i<6;++i)dot(out,spark.tile,i,0,0,0);
    dot(out,spark.tile,(now/220)%6,30,150,65);dot(out,spark.tile,(now/220+3)%6,15,65,30);
  }
  for(const auto& u:s.units)if(combatPresent(u)){
    if(!out.tiles[u.tile].active)mark(out,u.tile,u.id==s.active?80:u.team==CombatTeam::Enemy?55:5,u.id==s.active?65:10,u.team==CombatTeam::Party?35:5,u.facing);
    else out.tiles[u.tile].facing=u.facing;
  }
  if(s.phase!=CombatPhase::Playing){
    if(k.effect.sequence&&uint32_t(now-k.effect.started)<850)
      for(int t=0;t<TILE_COUNT;++t)if((k.effect.area&(uint64_t(1)<<t))&&engine.certainTile(t))mark(out,t,210,165,100);
    return true;
  }
  if(k.sunrayActor){
    const auto& boss=s.units[k.sunrayActor-1];
    for(int t=0;t<TILE_COUNT;++t)if(engine.certainTile(t)){
      const auto zone=sunrayZone(engine.geometry(),boss.tile,k.sunrayFacing,t);
      if(zone==2)mark(out,t,145+(now/150)%55,75,10);
      else if(zone==1){for(int i=0;i<6;++i)dot(out,t,i,0,0,0);dot(out,t,0,110,45,0);dot(out,t,3,110,45,0);}
    }
  }
  if(k.motion.actor){
    mark(out,k.motion.from,130,25,10,s.units[k.motion.actor-1].facing);
    mark(out,k.motion.to,190,80,10,k.motion.facing);
    const auto age=uint32_t(now-k.effect.started);
    if(k.motion.skill==Skill::Push&&age<850){
      const auto& caster=s.units[k.motion.caster-1];const auto path=streamPath(engine.geometry(),caster.tile,k.motion.to);
      const int head=std::min(2,int(age/220));
      for(int t=0;t<TILE_COUNT;++t)if((path&(uint64_t(1)<<t))&&engine.certainTile(t)&&skillDistance(engine.geometry(),caster.tile,t)==head)mark(out,t,65,160,230);
    }
    return true;
  }
  if(k.intent.step!=BossStep::None){
    const uint32_t left=k.intent.until-now;
    const uint32_t age=left<=1800?1800-left:1800;
    const auto& boss=s.units[k.intent.actor-1];
    const int radius=age<1200?0:1+int((age-1200)/200);
    for(int t=0;t<TILE_COUNT;++t)if((k.intent.area&(uint64_t(1)<<t))&&engine.certainTile(t)){
      const int distance=skillDistance(engine.geometry(),boss.tile,t);
      if(radius==0)mark(out,t,60,35,5);
      else if(distance<=radius)mark(out,t,210,90+int(age%110),15);
    }
    mark(out,boss.tile,120+age%100,80+age%60,15,boss.facing);return true;
  }
  uint8_t costs[TILE_COUNT]={};
  if(s.block==CombatBlock::Moving||k.run.phase==SkillPhase::Leap){
    engine.moves(costs);for(int t=0;t<TILE_COUNT;++t)if(costs[t])mark(out,t,costs[t]==1?15:125,costs[t]==1?100:75,35);
  }
  const auto run=k.run;
  if(run.phase==SkillPhase::Preview){
    for(int t=0;t<TILE_COUNT;++t)if((run.area&(uint64_t(1)<<t))&&engine.certainTile(t)){
      if(run.skill==Skill::Sparks)mark(out,t,30,150,70);
      else if(run.skill==Skill::Leap)mark(out,t,15,100,140);
      else mark(out,t,100,85,155);
    }
  }else if(run.phase==SkillPhase::Timing){
    const auto& actor=s.units[run.actor-1];const int32_t elapsed=static_cast<int32_t>(now-run.starts);
    if(elapsed<0){
      if(run.skill==Skill::Sparks&&run.target){
        const int to=s.units[run.target-1].tile;const auto path=streamPath(engine.geometry(),actor.tile,to);
        const int distance=skillDistance(engine.geometry(),actor.tile,to),head=(elapsed+1200)*(distance+1)/1200;
        for(int t=0;t<TILE_COUNT;++t)if((path&(uint64_t(1)<<t))&&engine.certainTile(t)){
          const int d=skillDistance(engine.geometry(),actor.tile,t);mark(out,t,10,d==head?240:65,d==head?120:70);
          dot(out,t,(now/65)%6,90,255,190);
        }
      }else for(int d=0;d<6;++d){const int t=skillStep(engine.geometry(),actor.tile,d);if(t>=0&&engine.certainTile(t))mark(out,t,50,45,20);}
    }else if(run.skill==Skill::Sword){
      for(int d=0;d<6;++d){const int t=skillStep(engine.geometry(),actor.tile,d);if(t>=0&&engine.certainTile(t))gradient(out,t,swirlError(d,run.facing,elapsed),now);}
    }else if(run.skill==Skill::Sparks){
      if(run.target)gradient(out,s.units[run.target-1].tile,std::abs(elapsed%1400-700),now);
    }else{
      const int direction=timingDirection(run.facing,elapsed);const auto area=skillCone(engine.geometry(),actor.tile,direction,3);
      const int error=swirlError(direction,run.facing,elapsed);
      for(int t=0;t<TILE_COUNT;++t)if((area&(uint64_t(1)<<t))&&engine.certainTile(t))gradient(out,t,error,now);
    }
    return true;
  }
  if(k.effect.sequence&&uint32_t(now-k.effect.started)<skillResultDuration(s.ruleset)&&!(k.effect.skill==Skill::Sunray&&k.sunrayActor)){
    const bool pulse=((now-k.effect.started)/110)%2==0;
    int maximum=0;
    if(k.effect.skill==Skill::Bolt||k.effect.skill==Skill::Push||k.effect.skill==Skill::Lightstep)
      for(int t=0;t<TILE_COUNT;++t)if(k.effect.area&(uint64_t(1)<<t))maximum=std::max(maximum,skillDistance(engine.geometry(),k.effect.origin,t));
    for(int t=0;t<TILE_COUNT;++t)if((k.effect.area&(uint64_t(1)<<t))&&engine.certainTile(t)){
      if(maximum){const int step=std::min(maximum,int((now-k.effect.started)*(maximum+1)/600));if(skillDistance(engine.geometry(),k.effect.origin,t)!=step)continue;}
      if(k.effect.quality==4){
        const int radius=int((now-k.effect.started)/180);
        mark(out,t,65,255,100);
        for(int d=0;d<6;++d){const int outer=skillStep(engine.geometry(),t,d);if(outer>=0&&engine.certainTile(outer)&&radius<4)mark(out,outer,pulse?220:55,pulse?230:120,60);}
      }
      else if(k.effect.skill==Skill::Sparks)mark(out,t,pulse?65:15,pulse?230:90,80);
      else if(k.effect.skill==Skill::Leap)mark(out,t,pulse?190:100,45,0);
      else mark(out,t,pulse?210:95,pulse?195:65,pulse?150:30);
    }
  }
  return true;
}
}
