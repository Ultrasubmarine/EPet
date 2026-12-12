//
//  HM_StatesComponents.hpp
//  EPet
//
//  Created by marina porkhunova on 01.08.2026.
//

#ifndef HM_StatesComponents_hpp
#define HM_StatesComponents_hpp

#include <stdio.h>
#include <iostream>
#include <ctime>

#include "registry.hpp"

struct Level
{
    int value = 0;
    std::time_t lastUpdate = 0;
};

struct LevelChanged_OF /// one shot
{
};

struct LevelTimer // entity contains timer for Level counting
{
};

struct PoopCount
{
    int value = 0;
    std::time_t lastUpdate = 0;
};

struct PoopChanged_OF /// one shot
{
};

struct PoopTimer // entity contains timer for poop spawning
{
};

struct Poop // poop object on scene
{
};

#endif /* HM_StatesComponents_hpp */
