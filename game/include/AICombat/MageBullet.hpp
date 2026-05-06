#pragma once

#include <Canis/Entity.hpp>

#include <string>
#include <vector>

namespace AICombat
{
    class MageBullet : public Canis::ScriptableEntity
    {
    public:
        
        static constexpr const char* ScriptName = "AICombat::MageBullet";
        int damage = 10;
        std::string targetTag = "";
        explicit MageBullet(Canis::Entity& _entity) : Canis::ScriptableEntity(_entity) {}

        void Create() override;
        void Ready() override;
        void Destroy() override;
        void Update(float _dt) override;
        
        void CheckSensorEnter();
    private:
        
    };

    void RegisterMageBulletScript(Canis::App& _app);
    void UnRegisterMageBulletScript(Canis::App& _app);
}
