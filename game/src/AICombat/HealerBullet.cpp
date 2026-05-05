#include <AICombat/HealerBullet.hpp>
#include <AICombat/HammerDamage.hpp>

#include <Canis/App.hpp>
#include <Canis/ConfigHelper.hpp>
#include <Canis/Debug.hpp>

#include <algorithm>
#include <string>

namespace AICombat
{
    ScriptConf healBulletConf = {};
    void RegisterPickupSpinnerScript(App& _app)
    {

        DEFAULT_CONFIG_AND_REQUIRED(healBulletConf, AICombat::HealerBullet, Transform);
        REGISTER_PROPERTY(healBulletConf, AICombat::HealerBullet, healPrefab);

        healBulletConf.DEFAULT_DRAW_INSPECTOR(AICombat::HealerBullet);

        _app.RegisterScript(healBulletConf);
    }

    DEFAULT_UNREGISTER_SCRIPT(healBulletConf, HealerBullet)

    void HealerBullet::Create()
    {
        entity.GetComponent<Transform>();

        Rigidbody& rigidbody = entity.GetComponent<Rigidbody>();

        if (!entity.HasComponent<BoxCollider>()
            && !entity.HasComponent<SphereCollider>()
            && !entity.HasComponent<CapsuleCollider>())
        {
            entity.GetComponent<BoxCollider>();
        }
    }

    void HealerBullet::Ready() {}

    void HealerBullet::Destroy() {}

    void HealerBullet::Update(float _dt)
    {
        if (!entity.HasComponent<Transform>())
            return;

        Transform& transform = entity.GetComponent<Transform>();

        CheckSensorEnter();
    }

    void HealerBullet::CheckSensorEnter()
    {
        if (!entity.HasComponents<BoxCollider,Rigidbody>())
            return;
        
        for (Entity* other : entity.GetComponent<BoxCollider>().entered)
        {
            if (!other->active)
                continue;

            if (other->HasScript<AICombat::HammerDamage>()) {
                 std::vector<Canis::Entity*> loaded = entity.scene.Instantiate(healPrefab);

                Canis::Entity* projectile = nullptr;

                if (loaded.size() > 0)
                {
                    projectile = loaded[0];

                    if (projectile->HasComponent<Transform>())
                    {
                        Transform& transform = projectile->GetComponent<Transform>();
                        transform.position = entity.GetComponent<Transform>().GetGlobalPosition();
                        transform.rotation = entity.GetComponent<Transform>().GetGlobalRotation();
                    }
                }

                break;
            }
        }
    }
}
