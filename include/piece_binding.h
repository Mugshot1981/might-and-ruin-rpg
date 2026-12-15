#pragma once
#include "physical_core.h"
namespace rpg {
enum class PiecePresence : uint8_t {Unbound,Present,Missing,Uncertain,Duplicate};
struct PieceSighting {
  PiecePresence presence=PiecePresence::Unbound;
  int8_t tile=-1,facing=-1;
};
bool knownPiece(const TileObservation& tile);
PieceSighting locatePiece(const TileObservation board[TILE_COUNT],uint8_t pattern);
}
