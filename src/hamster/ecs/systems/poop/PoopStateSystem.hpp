//
//  PoopStateSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#ifndef PoopStateSystem_hpp
#define PoopStateSystem_hpp

#include <ctime>

#include "ISystem.hpp"
#include "StateTicker.hpp"
#include "HM_StatesComponents.hpp"

#define MAX_POOP_COUNT 3

class PoopStateSystem: public ISystem, private StateTicker<PoopTimer> {
    SYSTEM_BODY(PoopStateSystem, StateTicker<PoopTimer>(registry))
    
public:
    void OnComponentsLoaded() override;
    void Update(double dt) override;

private:
    void PreparePoopCount(); /// create PoopCount for new player or clamp loaded
    
    virtual void ApplyStep(std::time_t updateTime) override;
    virtual std::time_t GetLastUpdate() const override;
    virtual std::time_t GetDuration() const override;
    virtual bool IsPossibleToChange() const override;
};

#endif /* PoopStateSystem_hpp */
