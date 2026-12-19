#pragma once
#include <stdint.h>

#define JOY_ADDR 0x38
const int JOY_THRESHOLD = 80;

const int TONE_FREQ = 8000;
const int TONE_DURATION = 20;
const float TEXT_SIZE_SMALL = 1.0;
const float TEXT_SIZE_MEDIUM = 1.5;
const float TEXT_SIZE_LARGE = 2.0;
const int INVALID_MOVE_DELAY = 2000;
const int CHECK_DELAY = 2000;

typedef struct {
  uint8_t level;
  uint32_t node_max;
  uint32_t depth_max;
} difficulty_config_t;

const difficulty_config_t difficulty_levels[20] = {
    {1, 300, 10},     {2, 600, 11},     {3, 1000, 11},    {4, 1500, 12},
    {5, 2500, 12},    {6, 4000, 13},    {7, 6000, 13},    {8, 8500, 14},
    {9, 12000, 14},   {10, 16000, 15},  {11, 22000, 15},  {12, 30000, 16},
    {13, 40000, 16},  {14, 55000, 17},  {15, 75000, 17},  {16, 100000, 18},
    {17, 130000, 18}, {18, 170000, 19}, {19, 220000, 19}, {20, 280000, 20}};

extern const char *playerRow[8];
extern const char *playerCol[8];