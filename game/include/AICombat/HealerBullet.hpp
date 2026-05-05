#pragma once

#include <Canis/Entity.hpp>

#include <string>
#include <vector>

namespace AICombat
{
    class HealerBullet : public Canis::ScriptableEntity
    {
    public:
        
        static constexpr const char* ScriptName = "AICombat::HealerBullet";
        Canis::SceneAssetHandle healPrefab = {};
        explicit HealerBullet(Canis::Entity& _entity) : Canis::ScriptableEntity(_entity) {}

        void Create() override;
        void Ready() override;
        void Destroy() override;
        void Update(float _dt) override;
        
        void CheckSensorEnter();
    private:
        
    };

    void RegisterHealerBulletScript(Canis::App& _app);
    void UnRegisterHealerBulletScript(Canis::App& _app);
}
