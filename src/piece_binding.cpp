#include "piece_binding.h"
namespace rpg {
bool knownPiece(const TileObservation& t) {
  return t.fresh && t.calibrationReady && t.observed && !t.settling && t.match.kind==MatchKind::Known &&
    t.match.patternId>=1 && t.match.patternId<=PATTERN_COUNT && t.match.facing>=0 && t.match.facing<6;
}
PieceSighting locatePiece(const TileObservation board[TILE_COUNT],uint8_t pattern) {
  PieceSighting result;if(!pattern)return result;
  uint8_t matches=0;bool incomplete=!board,doubtful=false;
  if(board)for(uint8_t t=0;t<TILE_COUNT;++t) {
    incomplete=incomplete || !board[t].fresh || !board[t].calibrationReady;
    if(board[t].observed && board[t].match.kind==MatchKind::Known && board[t].match.patternId==pattern) {
      if(knownPiece(board[t])) {++matches;result.tile=t;result.facing=board[t].match.facing;}
      else doubtful=true;
    }
  }
  if(matches>1)result.presence=PiecePresence::Duplicate;
  else if(doubtful || (!matches && incomplete))result.presence=PiecePresence::Uncertain;
  else if(matches==1)result.presence=PiecePresence::Present;
  else result.presence=PiecePresence::Missing;
  if(result.presence!=PiecePresence::Present)result.tile=result.facing=-1;
  return result;
}
}
