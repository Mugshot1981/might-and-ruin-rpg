#include "game_session.h"
#include <cassert>
#include <iostream>

using namespace rpg;
static const char* keys[]={
  "00000000000000000000000000000001","00000000000000000000000000000002",
  "00000000000000000000000000000003","00000000000000000000000000000004",
  "00000000000000000000000000000005"
};
static void emptyBoard(TileObservation board[TILE_COUNT]) {
  for(uint8_t t=0;t<TILE_COUNT;++t) {
    board[t]=TileObservation();
    board[t].fresh=board[t].calibrationReady=board[t].observed=true;
  }
}
static void place(TileObservation board[TILE_COUNT],uint8_t tile,uint8_t pattern,int8_t facing) {
  board[tile].match.kind=MatchKind::Known;
  board[tile].match.patternId=pattern;
  board[tile].match.facing=facing;
}

int main() {
  rpg::GameSession session;
  uint8_t controller=0;
  const auto result=session.join("00000000000000000000000000000001",controller);
  if(result!=rpg::SessionError::Ok || controller!=1) {
    std::cerr << "A new phone must join as controller 1\n";
    return 1;
  }
  assert(session.controllerCount()==1);
  assert(session.controllerFor(keys[0])==1);
  assert(session.join(keys[0],controller)==SessionError::Ok && controller==1);
  assert(session.controllerCount()==1);
  for(const char* invalid:{"", "1", "00000000000000000000000000000000",
                           "0000000000000000000000000000000G"})
    assert(session.join(invalid,controller)==SessionError::InvalidClient && controller==0);
  for(uint8_t i=1;i<4;++i)
    assert(session.join(keys[i],controller)==SessionError::Ok && controller==i+1);
  assert(session.join(keys[4],controller)==SessionError::Full && controller==0);
  assert(session.join(keys[0],controller)==SessionError::Ok && controller==1);
  assert(session.create(0,0,2)==SessionError::UnknownController);
  assert(session.create(1,0,0)==SessionError::InvalidCount);
  assert(session.create(1,0,5)==SessionError::InvalidCount);
  assert(session.heroCount()==0 && session.generation()==0);
  for(uint8_t n=1;n<=4;++n) {
    assert(session.create(1,session.generation(),n)==SessionError::Ok);
    assert(session.heroCount()==n && session.host()==1);
    for(uint8_t h=1;h<=n;++h) {
      assert(session.hero(h)->id==h && session.hero(h)->controller==0);
      assert(session.claim(1,session.generation(),h)==SessionError::Ok);
    }
  }
  const uint32_t generation=session.generation();
  assert(session.create(2,generation,2)==SessionError::NotHost);
  assert(session.create(1,generation-1,2)==SessionError::StaleSession);
  assert(session.claim(2,generation,1)==SessionError::Taken);
  assert(session.claim(1,generation-1,1)==SessionError::StaleSession);
  assert(session.release(2,generation,1)==SessionError::NotOwner);
  assert(session.claim(1,generation,0)==SessionError::InvalidHero);
  assert(session.claim(1,generation,5)==SessionError::InvalidHero);
  assert(session.beginBinding(2,generation,1)==SessionError::NotOwner);
  assert(session.beginBinding(1,generation,1)==SessionError::Ok);
  assert(session.beginBinding(1,generation,2)==SessionError::BindingBusy);
  assert(session.beginBinding(1,generation,1)==SessionError::Ok);
  TileObservation board[TILE_COUNT];
  emptyBoard(board);place(board,0,1,0);
  assert(session.confirmBinding(1,generation,2,0,1,board)==SessionError::NoBinding);
  assert(session.confirmBinding(1,generation,1,37,1,board)==SessionError::InvalidTile);
  assert(session.confirmBinding(1,generation,1,0,2,board)==SessionError::NotRecognized);
  board[0].settling=true;
  assert(session.confirmBinding(1,generation,1,0,1,board)==SessionError::NotRecognized);
  board[0].settling=false;
  place(board,1,1,3);
  assert(session.confirmBinding(1,generation,1,0,1,board)==SessionError::DuplicatePattern);
  emptyBoard(board);place(board,0,1,0);
  assert(session.confirmBinding(1,generation,1,0,1,board)==SessionError::Ok);
  assert(session.bindingHero()==0 && session.hero(1)->pattern==1);
  assert(session.hero(1)->presence==HeroPresence::Present && session.hero(1)->tile==0);
  assert(session.beginBinding(1,generation,2)==SessionError::Ok);
  assert(session.confirmBinding(1,generation,2,0,1,board)==SessionError::PatternInUse);
  assert(session.cancelBinding(2,generation,2)==SessionError::NotOwner);
  assert(session.cancelBinding(1,generation,1)==SessionError::NoBinding);
  assert(session.cancelBinding(1,generation,2)==SessionError::Ok);
  assert(session.bindingHero()==0);
  for(int8_t direction=0;direction<6;++direction) {
    board[0].match.facing=direction;session.observe(board);
    assert(session.hero(1)->facing==direction && session.hero(1)->controller==1);
  }
  emptyBoard(board);session.observe(board);
  assert(session.hero(1)->presence==HeroPresence::Missing && session.hero(1)->tile==-1);
  assert(session.hero(1)->lastTile==0 && session.hero(1)->lastFacing==5);
  place(board,36,1,4);session.observe(board);
  assert(session.hero(1)->tile==36 && session.hero(1)->facing==4);
  assert(session.hero(1)->controller==1 && session.hero(1)->pattern==1);
  board[36].fresh=false;session.observe(board);
  assert(session.hero(1)->presence==HeroPresence::Uncertain && session.hero(1)->tile==-1);
  board[36].fresh=true;board[36].settling=true;session.observe(board);
  assert(session.hero(1)->presence==HeroPresence::Uncertain);
  board[36].settling=false;place(board,2,1,2);session.observe(board);
  assert(session.hero(1)->presence==HeroPresence::Duplicate && session.hero(1)->tile==-1);
  emptyBoard(board);place(board,2,1,2);session.observe(board);
  assert(session.hero(1)->presence==HeroPresence::Present && session.hero(1)->tile==2);
  assert(session.release(1,generation,1)==SessionError::Ok);
  assert(session.hero(1)->pattern==1 && session.hero(1)->controller==0);
  assert(session.claim(2,generation,1)==SessionError::Ok);
  assert(session.unbind(1,generation,1)==SessionError::NotOwner);
  assert(session.unbind(2,generation,1)==SessionError::Ok);
  assert(session.hero(1)->pattern==0 && session.hero(1)->lastTile==-1);
  assert(session.hero(1)->presence==HeroPresence::Unbound);
  assert(session.beginBinding(2,generation,1)==SessionError::Ok);
  assert(session.cancelBinding(1,generation,1)==SessionError::Ok); // session creator can recover setup
  assert(session.create(1,generation,2)==SessionError::Ok);
  assert(session.generation()!=generation && session.heroCount()==2);
  assert(session.hero(1)->pattern==0 && session.hero(1)->controller==0);
  assert(session.claim(2,generation,1)==SessionError::StaleSession);
  assert(session.controllerFor(keys[1])==2); // same phones survive a new session
  session=GameSession(); // reboot: all server-side session state is gone
  assert(session.heroCount()==0 && session.controllerCount()==0 && session.generation()==0);
  assert(session.controllerFor(keys[0])==0);
  std::cout << "Game session: phone ownership, sequential pairing and live identity checks passed\n";
}
