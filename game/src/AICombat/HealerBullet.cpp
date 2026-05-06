#include <AICombat/HealerBullet.hpp>
#include <AICombat/HammerDamage.hpp>
#include <AICombat/BrawlerStateMachine.hpp>
#include <AICombat/MageStateMachine.hpp>
#include <AICombat/HealerStateMachine.hpp>

#include <Canis/App.hpp>
#include <Canis/ConfigHelper.hpp>
#include <Canis/Debug.hpp>

#include <algorithm>
#include <string>

namespace AICombat
{
    ScriptConf healBulletConf = {};
    void RegisterHealerBulletScript(App& _app)
    {

        DEFAULT_CONFIG_AND_REQUIRED(healBulletConf, AICombat::HealerBullet, Transform);
        REGISTER_PROPERTY(healBulletConf, AICombat::HealerBullet, healPrefab);
        REGISTER_PROPERTY(healBulletConf, AICombat::HealerBullet, healAmount);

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
        //Debug::Log("sensor has been entered");
        if (!entity.HasComponents<SphereCollider,Rigidbody>()){
            //Debug::Log("does not have a box collider or rigidbody");
            return;
        }
        for (Entity* other : entity.GetComponent<SphereCollider>().entered)
        {
            Debug::Log("should happen");
            if (!other->active){
                Debug::Log("something really should happen");
                continue;
            }
            if (other->HasScript<AICombat::HammerDamage>()) {
                Debug::Log("zone should be real");
                std::vector<Canis::Entity*> loaded = entity.scene.Instantiate(healPrefab);
                Debug::Log("zone is real");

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
                entity.Destroy();
                break;
            }
            if(BrawlerStateMachine* targetStateMachine = other->GetScript<BrawlerStateMachine>()){
                if (targetStateMachine == nullptr || !targetStateMachine->IsAlive())
                    continue;
                targetStateMachine->Heal(healAmount);
                Debug::Log("brawler should heal");
            }
            if(MageStateMachine* targetStateMachine = other->GetScript<MageStateMachine>()){
                if (targetStateMachine == nullptr || !targetStateMachine->IsAlive())
                    continue;
                targetStateMachine->Heal(healAmount);
                Debug::Log("mage should heal");
            }
            if(HealerStateMachine* targetStateMachine = other->GetScript<HealerStateMachine>()){
                if (targetStateMachine == nullptr || !targetStateMachine->IsAlive())
                    continue;
                targetStateMachine->Heal(healAmount);
                Debug::Log("healer should heal");
                
            }
        }
    }
}
