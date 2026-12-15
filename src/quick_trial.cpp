#include "quick_trial.h"
namespace rpg {
QuickPlacement inspectBrakkTrial(const TileObservation* board){
  QuickPlacement out;out.message="Place Brakk (piece 01) and Raider (piece 10) on any two board hexes.";if(!board)return out;
  out.pieces[0]=locatePiece(board,1);out.pieces[1]=locatePiece(board,10);
  for(int t=0;t<TILE_COUNT;++t){
    if(!usableTile(board[t])){out.message="Wait for steady readings on all hexes.";return out;}
    if(board[t].match.kind==MatchKind::Known&&board[t].match.patternId!=1&&board[t].match.patternId!=10){out.message="Use only Brakk 01 and Raider piece 10. Remove other pieces.";return out;}
  }
  if(out.pieces[0].presence!=PiecePresence::Present||out.pieces[1].presence!=PiecePresence::Present){out.message="Both pieces must be unique and recognized with certain facing.";return out;}
  out.ready=true;out.message="Brakk and Raider recognized. Ready to start.";return out;
}
CombatError startBrakkTrial(GameSession& game,CombatTrial& trial,const char* key,uint32_t generation,
                           const TileObservation* board,uint32_t seed,uint32_t now,BrakkProfile profile,bool restart){
  if(!profile.valid())return CombatError::Invalid;
  if(generation!=game.generation())return CombatError::Stale;
  if(trial.engine().view().phase==CombatPhase::Playing&&!restart)return CombatError::Locked;
  const auto placement=inspectBrakkTrial(board);if(!placement.ready)return CombatError::NotReady;
  GameSession next=game;
  if(next.controllerCount()&&(next.controllerCount()!=1||next.controllerFor(key)!=1))return CombatError::NotHost;
  if(!next.controllerCount()&&next.joinPosition(key,1,next.generation())!=SessionError::Ok)return CombatError::NotOwner;
  if(next.heroCount()||next.lobbyStage())if(next.resetParty(1,next.generation(),next.lobbyRevision())!=SessionError::Ok)return CombatError::NotReady;
  if(next.setPlayers(1,next.generation(),next.lobbyRevision(),1)!=SessionError::Ok||
     next.beginCharacters(1,next.generation(),next.lobbyRevision())!=SessionError::Ok||
     next.chooseCharacter(1,next.generation(),next.lobbyRevision(),1)!=SessionError::Ok||
     next.confirmCharacters(1,next.generation(),next.lobbyRevision())!=SessionError::Ok||
     next.finalizeParty(1,next.generation(),next.lobbyRevision())!=SessionError::Ok)return CombatError::Invalid;
  next.observe(board);trial.configureEncounter(profile.progression?brakkMinionEncounter():rpg::brakkEncounter());trial.update(next,board,now);
  const auto enemy=trial.enemyId(0);
  auto error=trial.bindStart(next,1,next.generation(),trial.engine().view().revision,enemy);
  if(error==CombatError::Ok)error=trial.bindConfirm(next,1,next.generation(),trial.engine().view().revision,enemy,placement.pieces[1].tile,10,board);
  if(error==CombatError::Ok)error=trial.start(next,1,next.generation(),trial.engine().view().revision,seed,board,now,profile);
  if(error==CombatError::Ok)game=next;
  return error;
}
QuickPlacement inspectQuickTrial(const TileObservation* board){
  QuickPlacement out;if(!board)return out;
  const uint8_t patterns[3]={1,3,10};
  for(int n=0;n<3;++n)out.pieces[n]=locatePiece(board,patterns[n]);
  for(int t=0;t<TILE_COUNT;++t){
    if(!usableTile(board[t])){out.message="Wait for steady readings on all hexes.";return out;}
    if(board[t].match.kind==MatchKind::Known&&board[t].match.patternId!=1&&board[t].match.patternId!=3&&board[t].match.patternId!=10){out.message="Use only Brakk 01, Veyra 03 and Solar Arcanist 10.";return out;}
  }
  for(const auto& sight:out.pieces)if(sight.presence!=PiecePresence::Present){out.message="Place the three pieces; duplicated or uncertain readings cannot start.";return out;}
  out.ready=true;out.message="All three pieces recognized. Ready to start.";return out;
}
CombatError startQuickTrial(GameSession& game,CombatTrial& trial,const char* key,uint32_t generation,
                           const TileObservation* board,uint32_t seed,uint32_t now){
  if(generation!=game.generation())return CombatError::Stale;
  if(trial.engine().view().phase==CombatPhase::Playing)return CombatError::Locked;
  if(!inspectQuickTrial(board).ready)return CombatError::NotReady;
  GameSession next=game;
  if(next.controllerCount()&&(next.controllerCount()!=1||next.controllerFor(key)!=1))return CombatError::NotHost;
  if(!next.controllerCount()&&next.joinPosition(key,1,next.generation())!=SessionError::Ok)return CombatError::NotOwner;
  if(next.heroCount()||next.lobbyStage())if(next.resetParty(1,next.generation(),next.lobbyRevision())!=SessionError::Ok)return CombatError::NotReady;
  if(next.setPlayers(1,next.generation(),next.lobbyRevision(),1)!=SessionError::Ok||
     next.beginCharacters(1,next.generation(),next.lobbyRevision())!=SessionError::Ok||
     next.chooseCharacter(1,next.generation(),next.lobbyRevision(),1)!=SessionError::Ok||
     next.chooseCharacter(1,next.generation(),next.lobbyRevision(),2)!=SessionError::Ok||
     next.confirmCharacters(1,next.generation(),next.lobbyRevision())!=SessionError::Ok||
     next.finalizeParty(1,next.generation(),next.lobbyRevision())!=SessionError::Ok)return CombatError::Invalid;
  next.observe(board);
  trial.configureEncounter(solarBossEncounter());trial.update(next,board,now);
  const auto enemy=trial.enemyId(0);const auto placement=inspectQuickTrial(board);
  auto e=trial.bindStart(next,1,next.generation(),trial.engine().view().revision,enemy);
  if(e==CombatError::Ok)e=trial.bindConfirm(next,1,next.generation(),trial.engine().view().revision,enemy,placement.pieces[2].tile,10,board);
  if(e==CombatError::Ok)e=trial.start(next,1,next.generation(),trial.engine().view().revision,seed,board,now);
  if(e==CombatError::Ok)game=next;
  return e;
}
}
