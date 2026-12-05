#pragma once
#include <Arduino.h>

// Zone- en aansluitindexen zijn nulgebaseerd; tegels zijn T01-T37.
constexpr byte ZONE_TEGELS[7] = {5, 5, 5, 5, 5, 5, 7};
constexpr byte HALL_VOLGORDE[7][7] = {
  {1, 2, 3, 5, 9, 0, 0},
  {6, 10, 13, 17, 20, 0, 0},
  {24, 27, 30, 31, 34, 0, 0},
  {29, 33, 35, 36, 37, 0, 0},
  {18, 21, 25, 28, 32, 0, 0},
  {4, 7, 14, 11, 8, 0, 0},
  {12, 15, 16, 19, 22, 23, 26},
};
constexpr byte LED_GPIO[7] = {17, 16, 18, 6, 7, 8, 9};
constexpr int ZONE_OFFSET[7] = {0, 30, 60, 90, 120, 150, 180};
