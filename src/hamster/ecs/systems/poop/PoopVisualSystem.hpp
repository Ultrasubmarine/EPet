//
//  PoopVisualSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 08.12.2026.
//

#ifndef PoopVisualSystem_hpp
#define PoopVisualSystem_hpp

#include <random>

#include "ISystem.hpp"

class PoopVisualSystem : public ISystem
{
    SYSTEM_BODY(PoopVisualSystem)
public:
    void Start() override;
    void Update(double dt) override;
    
private:
    void SyncPoops(); /// spawn missing poops to match PoopCount
    void SpawnPoop();
    
    std::mt19937 _random{std::random_device{}()};
};

#endif /* PoopVisualSystem_hpp */
