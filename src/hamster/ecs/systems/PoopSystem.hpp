//
//  PoopSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#ifndef PoopSystem_hpp
#define PoopSystem_hpp

#include <ctime>
#include <random>

#include "ISystem.hpp"
#include "StateTicker.hpp"
#include "HM_StatesComponents.hpp"

#define MAX_POOP_COUNT 3

class PoopSystem: public ISystem, private StateTicker<PoopTimer> {
    SYSTEM_BODY(PoopSystem, StateTicker<PoopTimer>(registry))
    
public:
    void Start() override;
    void Update(double dt) override;

private:
    bool Load(); /// true - if success
    void SpawnPoop();
    
    virtual void ApplyStep(std::time_t updateTime) override;
    virtual std::time_t GetLastUpdate() const override;
    virtual std::time_t GetDuration() const override;
    virtual bool IsPossibleToChange() const override;
    
    std::mt19937 _random{std::random_device{}()};
};

#endif /* PoopSystem_hpp */
