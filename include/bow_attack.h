#pragma once
#include "combat_rules.h"
namespace rpg {
constexpr uint32_t BOW_TIMING_MS=2400;
constexpr uint32_t BOW_TRACE_STEP_MS=260;
int bowTimingError(int32_t elapsed);
// Conservative straight supercover: both cells must be clear when the ray lies on an edge.
uint64_t bowLine(const CombatGeometry& map,const TileObservation* board,int from,int to);
}
