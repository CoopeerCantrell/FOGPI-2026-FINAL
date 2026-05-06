#pragma once

#include <Canis/Entity.hpp>

#include <string>
#include <vector>

namespace AICombat
{
    class HealZone : public Canis::ScriptableEntity
    {
    public:
        
        static constexpr const char* ScriptName = "AICombat::HealZone";
        int healAmount = 5;
        explicit HealZone(Canis::Entity& _entity) : Canis::ScriptableEntity(_entity) {}

        void Create() override;
        void Ready() override;
        void Destroy() override;
        void Update(float _dt) override;
        
        void CheckSensorEnter();
    private:
        
    };

    void RegisterHealZoneScript(Canis::App& _app);
    void UnRegisterHealZoneScript(Canis::App& _app);
}
