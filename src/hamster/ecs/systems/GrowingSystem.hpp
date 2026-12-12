//
//  GrowingSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 18.07.2026.
//

#ifndef GrowingSystem_hpp
#define GrowingSystem_hpp

#include <ctime>

#include "ISystem.hpp"
#include "StateTicker.hpp"
#include "HM_StatesComponents.hpp"

#define MAX_HAMSTER_LEVEL 2

class GrowingSystem: public ISystem, private StateTicker<LevelTimer> {
    SYSTEM_BODY(GrowingSystem, StateTicker<LevelTimer>(registry))
    
public:
    void OnComponentsLoaded() override;
    void DeInit() override {};
    void Update(double dt) override;

private:
    
    void PrepareLevel(); /// create Level for new player
    
    virtual void ApplyStep(std::time_t updateTime) override;
    virtual std::time_t GetLastUpdate() const override;
    virtual std::time_t GetDuration() const override;
    virtual bool IsPossibleToChange() const override;
    
    void DeleteOneFrameComponent();
};

#endif /* GrowingSystem_hpp */
