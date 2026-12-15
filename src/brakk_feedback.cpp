#include "combat_feedback.h"
#include "brakk_rules.h"
#include "bow_attack.h"
#include <algorithm>
#include <cmath>
namespace rpg {
namespace {
constexpr float BRAKK_PI=3.14159265359f;
const int ledForDirection[6]={0,5,4,3,2,1};
float clamp(float v){return std::max(0.0f,std::min(1.0f,v));}
float soft(float v){v=clamp(v);return v*v*(3-2*v);}
float bell(float value,float centre,float width){return soft(1-std::fabs(value-centre)/width);}
ExecutionColor color(uint8_t r,uint8_t g,uint8_t b){ExecutionColor c;c.red=r;c.green=g;c.blue=b;return c;}
ExecutionColor mix(ExecutionColor a,ExecutionColor b,float t){t=clamp(t);return color(uint8_t(a.red+(b.red-a.red)*t),uint8_t(a.green+(b.green-a.green)*t),uint8_t(a.blue+(b.blue-a.blue)*t));}
void pixel(BoardOverlay& out,int tile,int led,ExecutionColor c,float gain=1){
  if(tile<0||tile>=TILE_COUNT||led<0||led>=6)return;
  auto& value=out.tiles[tile];value.active=value.individual=true;
  gain=clamp(gain);auto& p=value.leds[led];p.red=uint8_t(c.red*gain);p.green=uint8_t(c.green*gain);p.blue=uint8_t(c.blue*gain);
}
void paint(BoardOverlay& out,int tile,ExecutionColor c,int facing=-1){
  for(int led=0;led<6;++led)pixel(out,tile,led,c);
  if(tile<0||tile>=TILE_COUNT)return;
  out.tiles[tile].facing=facing;
  if(facing>=0&&facing<6)pixel(out,tile,ledForDirection[facing],color(190,205,190));
}
struct Point {float x,y;};
Point centre(const CombatGeometry& g,int tile){return {float(g.x[tile])*.8660254f,float(g.y[tile])*.5f};}
Point point(const CombatGeometry& g,int tile,int d){auto p=centre(g,tile);p.x+=g.dx[d]*.8660254f*.47f;p.y+=g.dy[d]*.5f*.47f;return p;}
float radius(Point a,Point b){const float x=a.x-b.x,y=a.y-b.y;return std::sqrt(x*x+y*y);}
float angleError(float a,float b){float d=std::fmod(std::fabs(a-b),2.0f*BRAKK_PI);return std::min(d,2.0f*BRAKK_PI-d);}
// All pixels on a target retain its authoritative grade hue. Brightness traces
// the sweep; cosmetic per-pixel colours never imply a different damage result.
void timingTile(BoardOverlay& out,int tile,int error,float phase,const CombatGeometry& g,int origin){
  const auto hue=executionColor(error);const auto a=centre(g,origin);
  for(int d=0;d<6;++d){const auto p=point(g,tile,d);const float angle=std::atan2(p.x-a.x,-(p.y-a.y));
    const float sweep=bell(angleError(angle,phase),0,1.35f);
    const float gain=error<=90?1.0f:error<=400?.30f+.70f*sweep:.10f+.55f*sweep;
    pixel(out,tile,ledForDirection[d],hue,gain);
  }
}
void impact(const CombatEngine& engine,BoardOverlay& out,const SkillEffect& effect,uint32_t age){
  if(effect.origin<0||effect.origin>=TILE_COUNT)return;
  const auto& tags=engine.view().skills.talents;
  const auto talent=tags.effectId==effect.sequence?tags.effectTalent:0;
  if(talent==static_cast<uint8_t>(Talent::Aftershock)){
    const auto& g=engine.geometry();
    for(int tile=0;tile<TILE_COUNT;++tile)if((effect.area&(uint64_t(1)<<tile))&&engine.certainTile(tile)){
      const int distance=skillDistance(g,effect.origin,tile);
      const float first=bell(float(age),float(distance-1)*110+100,210),second=.65f*bell(float(age),float(distance-1)*110+460,290);
      const float pulse=clamp(first+second);
      for(int d=0;d<6;++d)pixel(out,tile,ledForDirection[d],mix(color(12,55,120),color(225,250,195),pulse),pulse);
      for(int d=0;d<6;++d){const int side=skillStep(g,tile,d);if(side>=0&&engine.certainTile(side)&&!(effect.area&(uint64_t(1)<<side)))pixel(out,side,ledForDirection[(d+3)%6],color(55,150,235),pulse*.35f);}
    }
    return;
  }
  if(talent==static_cast<uint8_t>(Talent::Upheaval)){
    const auto& g=engine.geometry();const float fade=1-soft((float(age)-80)/760.0f);
    for(int tile=0;tile<TILE_COUNT;++tile)if((effect.area&(uint64_t(1)<<tile))&&engine.certainTile(tile)){
      const int distance=skillDistance(g,effect.origin,tile);const float head=bell(float(age),distance*120.0f+75,220);
      for(int d=0;d<6;++d)pixel(out,tile,ledForDirection[d],mix(color(15,65,155),color(205,250,245),head),fade*(.35f+.65f*head));
      if(distance)for(int d=0;d<6;++d){const int side=skillStep(g,tile,d);if(side>=0&&engine.certainTile(side)&&!(effect.area&(uint64_t(1)<<side)))pixel(out,side,ledForDirection[(d+3)%6],color(225,155,60),head*.45f);}
    }
    return;
  }
  if(effect.skill==Skill::Breach){
    const auto& g=engine.geometry();const int landing=engine.view().units[effect.actor-1].tile;
    uint8_t rank[TILE_COUNT],queue[TILE_COUNT];for(auto& v:rank)v=255;int first=0,last=0;queue[last++]=effect.origin;rank[effect.origin]=0;
    while(first<last){const int from=queue[first++];for(int d=0;d<6;++d){const int to=skillStep(g,from,d);if(to>=0&&(effect.area&(uint64_t(1)<<to))&&rank[to]==255){rank[to]=rank[from]+1;queue[last++]=to;}}}
    const int steps=rank[landing];const float head=float(age)/105;
    for(int t=0;t<TILE_COUNT;++t)if((effect.area&(uint64_t(1)<<t))&&engine.certainTile(t)){
      const float distance=rank[t],tail=bell(distance,head,1.5f);
      for(int d=0;d<6;++d)pixel(out,t,ledForDirection[d],mix(color(25,35,135),color(180,245,255),tail),tail);
    }
    const float arrival=float(age)-steps*105;
    if(arrival>=0){
      const float burst=1-soft((arrival-60)/500);
      for(int d=0;d<6;++d)pixel(out,landing,ledForDirection[d],mix(color(35,110,220),color(235,250,255),burst),burst);
      for(int d=0;d<6;++d){const int side=skillStep(g,landing,d);
        if(side>=0&&engine.certainTile(side))pixel(out,side,ledForDirection[(d+3)%6],color(110,200,255),.8f*bell(arrival,170,230));
      }
    }
    return;
  }
  if(effect.ranged){
    const float fade=1-soft(float(age-80)/700);const auto hue=effect.quality==4?color(60,255,90):effect.quality?color(245,195,90):color(170,5,0);
    for(int t=0;t<TILE_COUNT;++t)if((effect.area&(uint64_t(1)<<t))&&engine.certainTile(t))for(int d=0;d<6;++d)pixel(out,t,ledForDirection[d],hue,fade);
    return;
  }
  const auto& g=engine.geometry();const auto a=centre(g,effect.origin);const bool crack=effect.skill==Skill::Faultline,crit=effect.quality==4;
  for(int t=0;t<TILE_COUNT;++t)if((effect.area&(uint64_t(1)<<t))&&engine.certainTile(t)){
    const auto b=centre(g,t);const int distance=skillDistance(g,effect.origin,t);
    const int arrival=crack?std::max(0,distance-1)*110:0;
    const int local=int(age)-arrival;if(local<0)continue;
    const float fade=1-soft(float(local-100)/850);
    const auto shadow=crack?color(3,10,40):color(40,5,12),body=crack?color(15,100,220):color(215,75,10),edge=crack?color(45,235,255):color(255,185,45),peak=color(245,255,225);
    float dx=b.x-a.x,dy=b.y-a.y,length=std::max(.01f,radius(a,b));dx/=length;dy/=length;
    for(int d=0;d<6;++d){const auto p=point(g,t,d);const float x=p.x-b.x,y=p.y-b.y;
      const float across=x*(dx*.7f-dy*.7f)+y*(dy*.7f+dx*.7f);
      const float slash=bell(across,float(local)*.006f-.55f,.34f)*(1-soft(float(local-170)/160));
      const bool seam=d==skillDirection(g,effect.origin,t)||d==(skillDirection(g,effect.origin,t)+3)%6;
      const float texture=.5f+.5f*std::sin(float(local)*.014f+t*2+d*1.7f);
      auto c=mix(shadow,body,texture);c=mix(c,edge,crack&&seam?.85f:slash*.85f);
      if(local<75)c=peak;else if(!crack&&slash>.65f)c=peak;
      if(crit&&local>=75)c=mix(c,color(110,255,150),.25f);
      pixel(out,t,ledForDirection[d],c,fade*(crack&&seam?1:.72f));
    }
    // Low peripheral fragments carry impact without marking extra hit hexes.
    for(int direction=0;direction<6;++direction){const int side=skillStep(g,t,direction);
      if(side<0||!engine.certainTile(side)||(effect.area&(uint64_t(1)<<side)))continue;
      const int spread=int(age)-70-direction*13;
      if(spread<0||spread>650)continue;
      const float level=(crit?.75f:.40f)*bell(float(spread),110,420);
      const int seam=(direction+3)%6;
      pixel(out,side,ledForDirection[seam],mix(body,edge,crit?.75f:.35f),level);
      pixel(out,side,ledForDirection[(seam+1)%6],body,level*.35f);
    }
  }
}
}
bool brakkSkillFeedback(const CombatEngine& engine,BoardOverlay& out){
  const auto& s=engine.view();const auto& k=s.skills;const auto now=engine.now();const auto& g=engine.geometry();out.hideKnown=true;
  if(s.block==CombatBlock::Restore||s.block==CombatBlock::Sensors||s.block==CombatBlock::Remove){
    if(s.block==CombatBlock::Remove&&k.effect.sequence&&uint32_t(now-k.effect.started)<400){impact(engine,out,k.effect,uint32_t(now-k.effect.started));return true;}
    for(const auto& u:s.units)if(u.id&&(!s.blockedActor||u.id==s.blockedActor))paint(out,u.tile,color(150,0,90),u.facing);
    return true;
  }
  for(const auto& u:s.units)if(u.id&&u.hp&&engine.certainTile(u.tile))paint(out,u.tile,u.id==s.active?color(95,75,35):u.team==CombatTeam::Enemy?color(60,12,10):color(6,25,40),u.facing);
  const auto& talents=k.talents;
  for(uint8_t actor=0;actor<COMBAT_MAX_UNITS;++actor)if(talents.echoes[actor].area){
    for(int tile=0;tile<TILE_COUNT;++tile)if((talents.echoes[actor].area&(uint64_t(1)<<tile))&&engine.certainTile(tile)){
      bool occupied=false;for(const auto& unit:s.units)if(unit.id&&unit.hp&&unit.tile==tile)occupied=true;
      if(!occupied){pixel(out,tile,(now/260)%6,color(30,105,170),.55f);pixel(out,tile,(now/260+3)%6,color(80,130,175),.3f);}
    }
  }
  for(const auto& unit:s.units)if(unit.id&&unit.hp&&engine.certainTile(unit.tile)){
    const int face=ledForDirection[unit.facing];
    if(talents.fractures[unit.id-1].owner)for(int d=0;d<6;++d)if(d!=face&&(d+int(now/180))%3==0)pixel(out,unit.tile,d,color(245,125,35),.6f);
    if(talents.guards[unit.id-1])for(int d=0;d<6;++d)if(d!=face&&(d+int(now/200))%3==0)pixel(out,unit.tile,d,color(70,170,235),.7f);
  }
  if(k.run.ranged&&(k.run.phase==SkillPhase::Aim||k.run.phase==SkillPhase::Timing)){
    const auto& run=k.run;const auto& actor=s.units[run.actor-1];
    if(run.phase==SkillPhase::Aim){
      const auto fan=engine.bowArea(actor.id),targets=engine.bowTargets(actor.id);
      for(int tile=0;tile<TILE_COUNT;++tile)if((fan&(uint64_t(1)<<tile))&&engine.certainTile(tile)){
        if(targets&(uint64_t(1)<<tile))paint(out,tile,color(85,210,220));
        else paint(out,tile,color(20,65,90));
      }
      if(run.target)paint(out,s.units[run.target-1].tile,color(170,200,215));
    }else{
      const int32_t elapsed=static_cast<int32_t>(now-run.starts);
      if(elapsed<0){const int stage=run.steps-1-int(uint32_t(-elapsed-1)/BOW_TRACE_STEP_MS);
        const auto& target=s.units[run.target-1];
        for(int tile=0;tile<TILE_COUNT;++tile)if((run.route&(uint64_t(1)<<tile))&&engine.certainTile(tile)){
          const int along=skillDistance(g,target.tile,tile);paint(out,tile,along==stage?color(230,235,180):color(15,35,45));
        }
      }else paint(out,actor.tile,executionColor(bowTimingError(elapsed)));
    }
    return true;
  }
  if(s.pending.active()){
    const auto& u=s.units[s.pending.actor-1];paint(out,u.tile,color(155,35,15),u.facing);
    paint(out,s.pending.to,color(120,190,230),s.pending.facing);return true;
  }
  if(k.motion.talent==static_cast<uint8_t>(Talent::Upheaval)){
    const auto motion=k.motion;
    if(k.effect.skill==Skill::Faultline&&uint32_t(now-k.effect.started)<420){impact(engine,out,k.effect,uint32_t(now-k.effect.started));return true;}
    paint(out,motion.from,color(45,70,130),s.units[motion.actor-1].facing);
    if(engine.certainTile(motion.to)){
      const float pulse=.55f+.45f*std::sin(float(now)*.009f);
      paint(out,motion.to,mix(color(35,100,190),color(190,245,255),pulse),motion.facing);
    }
    return true;
  }
  if(talents.shockActor){
    const auto echo=talents.echoes[talents.shockActor-1];const float progress=clamp(1.0f-float(static_cast<int32_t>(talents.shockStarts-now))/900.0f);
    for(int tile=0;tile<TILE_COUNT;++tile)if((echo.area&(uint64_t(1)<<tile))&&engine.certainTile(tile))
      for(int d=0;d<6;++d)pixel(out,tile,ledForDirection[d],mix(color(12,40,120),color(150,235,255),progress),.3f+.7f*progress);
    return true;
  }
  if(k.intent.step!=BossStep::None){
    const uint32_t remaining=k.intent.until-now,age=remaining<1800?1800-remaining:1800;
    const auto& actor=s.units[k.intent.actor-1];const float progress=soft(float(age)/1800);
    for(int t=0;t<TILE_COUNT;++t)if((k.intent.area&(uint64_t(1)<<t))&&engine.certainTile(t))
      for(int d=0;d<6;++d)pixel(out,t,ledForDirection[d],mix(color(60,20,5),color(255,170,45),progress),.45f+.55f*bell(float(d),float((age/90)%6),2));
    for(int d=0;d<6;++d)pixel(out,actor.tile,ledForDirection[d],mix(color(90,20,5),color(250,220,130),progress),.25f+.75f*progress);
    return true;
  }
  if(k.run.phase==SkillPhase::Breach){
    uint8_t costs[TILE_COUNT]={};engine.moves(costs);
    for(int t=0;t<TILE_COUNT;++t)if(costs[t]&&engine.certainTile(t))
      for(int d=0;d<6;++d)pixel(out,t,ledForDirection[d],mix(color(30,100,190),color(200,245,255),.5f+.5f*std::sin(float(now)*.009f-d*.65f)),.8f);
    return true;
  }
  if(s.block==CombatBlock::Moving){uint8_t costs[TILE_COUNT]={};engine.moves(costs);for(int t=0;t<TILE_COUNT;++t)if(costs[t])paint(out,t,costs[t]==1?color(20,130,165):color(115,170,220));}
  if(k.run.phase==SkillPhase::Preview||k.run.phase==SkillPhase::Timing){
    const auto run=k.run;const auto& actor=s.units[run.actor-1];const int32_t elapsed=static_cast<int32_t>(now-run.starts);
    if(run.phase==SkillPhase::Preview||elapsed<0){
      for(int t=0;t<TILE_COUNT;++t)if((run.area&(uint64_t(1)<<t))&&engine.certainTile(t)){
        const int to=skillDirection(g,actor.tile,t);
        for(int d=0;d<6;++d)pixel(out,t,ledForDirection[d],mix(color(55,20,95),color(175,150,235),float((now/80+d)%6)/5),d==to||d==(to+3)%6?1:.38f);
      }
    }else if(elapsed>=static_cast<int32_t>(brakkTimingDuration(run.skill))){
      for(int t=0;t<TILE_COUNT;++t)if((run.area&(uint64_t(1)<<t))&&engine.certainTile(t))paint(out,t,executionColor(1200));
    }else if(run.skill==Skill::Sword){
      const float phase=(run.facing+float(elapsed%2400)/400-.5f)*BRAKK_PI/3.0f;
      for(int d=0;d<6;++d){const int t=skillStep(g,actor.tile,d);if(t>=0&&engine.certainTile(t))timingTile(out,t,swirlError(d,run.facing,elapsed),phase,g,actor.tile);}
    }else{
      int t=actor.tile;const float head=.5f+float(elapsed%1200)/400;
      for(uint8_t i=0;i<3;++i){t=skillStep(g,t,actor.facing);if(t<0)break;if(!engine.certainTile(t))continue;
        const int error=faultlineError(i,elapsed);const auto hue=executionColor(error);
        for(int d=0;d<6;++d){
          const float along=float(i+1)+(d==actor.facing?.42f:d==(actor.facing+3)%6?-.42f:0);
          const float gain=error<=90?1.0f:.22f+.78f*bell(along,head,.95f);
          pixel(out,t,ledForDirection[d],hue,gain);
        }
      }
    }
    return true;
  }
  const auto view=engine.rangeView();
  if(view.actor){
    for(int tile=0;tile<TILE_COUNT;++tile)if((view.area&(uint64_t(1)<<tile))&&engine.certainTile(tile))
      paint(out,tile,(view.targets&(uint64_t(1)<<tile))?color(235,35,25):color(100,185,235));
    return true;
  }
  const uint32_t age=now-k.effect.started;
  if(k.effect.sequence&&age<1000)impact(engine,out,k.effect,age);
  return true;
}
}
