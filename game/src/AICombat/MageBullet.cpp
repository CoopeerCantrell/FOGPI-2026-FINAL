#include <AICombat/MageBullet.hpp>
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
    ScriptConf mageBulletConf = {};
    void RegisterMageBulletScript(App& _app)
    {

        DEFAULT_CONFIG_AND_REQUIRED(mageBulletConf, AICombat::MageBullet, Transform);
        REGISTER_PROPERTY(mageBulletConf, AICombat::MageBullet, damage);
        REGISTER_PROPERTY(mageBulletConf, AICombat::MageBullet, targetTag);

        mageBulletConf.DEFAULT_DRAW_INSPECTOR(AICombat::MageBullet);

        _app.RegisterScript(mageBulletConf);
    }

    DEFAULT_UNREGISTER_SCRIPT(mageBulletConf, MageBullet)

    void MageBullet::Create()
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

    void MageBullet::Ready() {}

    void MageBullet::Destroy() {}

    void MageBullet::Update(float _dt)
    {
        if (!entity.HasComponent<Transform>())
            return;

        Transform& transform = entity.GetComponent<Transform>();

        CheckSensorEnter();
    }

    void MageBullet::CheckSensorEnter()
    {
        //Debug::Log("sensor has been entered");
        if (!entity.HasComponents<SphereCollider,Rigidbody>()){
            //Debug::Log("does not have a box collider or rigidbody");
            return;
        }
        for (Entity* other : entity.GetComponent<SphereCollider>().entered)
        {
            Debug::Log("hit: %s", other->name.c_str());
            if (!other->active){
                Debug::Log("something really should happen");
                continue;
            }
            if(BrawlerStateMachine* targetStateMachine = other->GetScript<BrawlerStateMachine>()){
                if (targetStateMachine == nullptr || !targetStateMachine->IsAlive())
                    continue;

                if (other->tag != targetTag)
                    continue;

                targetStateMachine->TakeDamage(damage);
            }
            if(MageStateMachine* targetStateMachine = other->GetScript<MageStateMachine>()){
                if (targetStateMachine == nullptr || !targetStateMachine->IsAlive())
                    continue;

                if (other->tag != targetTag)
                    continue;

                targetStateMachine->TakeDamage(damage);
            }
            if(HealerStateMachine* targetStateMachine = other->GetScript<HealerStateMachine>()){
                if (targetStateMachine == nullptr || !targetStateMachine->IsAlive())
                    continue;

                if (other->tag != targetTag)
                    continue;

                targetStateMachine->TakeDamage(damage);
            }
            //Debug::Log("hit: %s", other->name.c_str());
        }
    }
}
