#include <AICombat/HealZone.hpp>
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
    ScriptConf healZoneConf = {};
    void RegisterHealZoneScript(App& _app)
    {

        DEFAULT_CONFIG_AND_REQUIRED(healZoneConf, AICombat::HealZone, Transform);
        REGISTER_PROPERTY(healZoneConf, AICombat::HealZone, healAmount);

        healZoneConf.DEFAULT_DRAW_INSPECTOR(AICombat::HealZone);

        _app.RegisterScript(healZoneConf);
    }

    DEFAULT_UNREGISTER_SCRIPT(healZoneConf, HealZone)

    void HealZone::Create()
    {
        entity.GetComponent<Transform>();

        Rigidbody& rigidbody = entity.GetComponent<Rigidbody>();

        if (!entity.HasComponent<BoxCollider>()
            && !entity.HasComponent<SphereCollider>()
            && !entity.HasComponent<CapsuleCollider>())
        {
            entity.GetComponent<SphereCollider>();
        }
    }

    void HealZone::Ready() {}

    void HealZone::Destroy() {}

    void HealZone::Update(float _dt)
    {
        if (!entity.HasComponent<Transform>())
            return;

        Transform& transform = entity.GetComponent<Transform>();

        CheckSensorEnter();
    }

    void HealZone::CheckSensorEnter()
    {
        //Debug::Log("sensor has been entered");
        if (!entity.HasComponents<SphereCollider,Rigidbody>()){
            Debug::Log("does not have a box collider or rigidbody");
            return;
        }
        
        //Debug::Log("bypassed check");
        for (Entity* other : entity.GetComponent<SphereCollider>().entered)
        {
            Debug::Log("something entered the zone");
            if (!other->active){
                Debug::Log("zone really should happen");
                continue;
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
            Debug::Log("zone should die");
            entity.Destroy();
        }
        for (Entity* other : entity.GetComponent<SphereCollider>().stayed)
        {
            Debug::Log("something entered the zone");
            if (!other->active){
                Debug::Log("zone really should happen");
                continue;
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
            Debug::Log("zone should die");
            entity.Destroy();
        }
        for (Entity* other : entity.GetComponent<SphereCollider>().exited)
        {
            Debug::Log("something entered the zone");
            if (!other->active){
                Debug::Log("zone really should happen");
                continue;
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
            Debug::Log("zone should die");
            entity.Destroy();
        }
    }
}
