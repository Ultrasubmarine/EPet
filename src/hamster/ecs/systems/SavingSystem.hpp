//
//  SavingSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 2.08.2026.
//

#ifndef SavingSystem_hpp
#define SavingSystem_hpp

#include "ISystem.hpp"

class PlayerSave;
struct Level;
struct PoopCount;

class SavingSystem: public ISystem {
    SYSTEM_BODY(SavingSystem)
    
public:
    void OnSystemsLoaded() override;
    void Start() override;
    void Update(double dt) override;
    void DeInit() override;
  
private:
    void LoadLevel();
    void SaveLevel(const Level& level);
    
    void LoadPoop();
    void SavePoop(const PoopCount& poop);
    
    void SaveChangedStates();
    void SaveAllStates();
    
    PlayerSave* _playerSave = nullptr;
};

#endif // !SavingSystem_hpp
