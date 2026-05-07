#include <AICombat/HealerStateMachine.hpp>
#include <AICombat/HealerBullet.hpp>

#include <Canis/App.hpp>
#include <Canis/AudioManager.hpp>
#include <Canis/ConfigHelper.hpp>
#include <Canis/Debug.hpp>
#include <SuperPupUtilities/Bullet.hpp>
#include <SuperPupUtilities/SimpleObjectPool.hpp>

#include <algorithm>
#include <cmath>
#include <limits>

namespace AICombat
{
    namespace
    {
        ScriptConf healerStateMachineConf = {};
    }

    LonelyState::LonelyState(SuperPupUtilities::StateMachine& _stateMachine) :
        State(Name, _stateMachine) {}

    void LonelyState::Enter()
    {
        if (HealerStateMachine* healerStatMachine = dynamic_cast<HealerStateMachine*>(m_stateMachine))
            healerStatMachine->ResetHammerPose();
    }

    void LonelyState::Update(float)
    {
        if (HealerStateMachine* healerStatMachine = dynamic_cast<HealerStateMachine*>(m_stateMachine))
        {
            if (healerStatMachine->FindClosestTarget() != nullptr)
                healerStatMachine->ChangeState(HealTimeState::Name);
                
        }
    }

    

    HealTimeState::HealTimeState(SuperPupUtilities::StateMachine& _stateMachine) :
        State(Name, _stateMachine) {}

    void HealTimeState::Enter()
    {
        

        if (HealerStateMachine* healerStatMachine = dynamic_cast<HealerStateMachine*>(m_stateMachine)){
            healerStatMachine->SetHammerSwing(0.0f);
            Canis::Transform& transform = healerStatMachine->entity.GetComponent<Canis::Transform>();
            Canis::Entity* target = healerStatMachine->FindClosestTarget();
            Canis::Vector3 toTarget = target->GetComponent<Canis::Transform>().GetGlobalPosition();
            healerStatMachine->Fire(transform.GetGlobalPosition(),toTarget - transform.GetGlobalPosition());
        }
    }

    void HealTimeState::Update(float)
    {
        HealerStateMachine* healerStatMachine = dynamic_cast<HealerStateMachine*>(m_stateMachine);
        if (healerStatMachine == nullptr)
            return;
        Canis::Transform& transform = healerStatMachine->entity.GetComponent<Canis::Transform>();
        
        Canis::Entity* target = healerStatMachine->FindClosestTarget();
        //Debug::Log("target %s", target->name.c_str());
        if(target == nullptr)
            return;
        if(!target->HasComponent<Canis::Transform>())
            return;
        Canis::Vector3 toTarget = target->GetComponent<Canis::Transform>().GetGlobalPosition();
        
        //if (Canis::Entity* target = healerStatMachine->FindClosestTarget())
            

        const float duration = std::max(attackDuration, 0.001f);
        healerStatMachine->SetHammerSwing(healerStatMachine->GetStateTime() / duration);
        if(duration == 0)
            healerStatMachine->Fire(healerStatMachine->GetMuzzlePosition(transform), toTarget - transform.GetGlobalPosition());

        if (healerStatMachine->GetStateTime() < duration)
            return;

        healerStatMachine->ChangeState(LonelyState::Name);
    }

    void HealTimeState::Exit()
    {
        if (HealerStateMachine* healerStatMachine = dynamic_cast<HealerStateMachine*>(m_stateMachine))
            healerStatMachine->ResetHammerPose();
    }

    HealerStateMachine::HealerStateMachine(Canis::Entity& _entity) :
        SuperPupUtilities::StateMachine(_entity),
        lonelyState(*this),
        
        healTimeState(*this) {}

    void RegisterHealerStateMachineScript(Canis::App& _app)
    {
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, targetTag);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, detectionRange);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, bodyColliderSize);
        RegisterAccessorProperty(healerStateMachineConf, AICombat::HealerStateMachine, healTimeState, hammerRestDegrees);
        RegisterAccessorProperty(healerStateMachineConf, AICombat::HealerStateMachine, healTimeState, hammerSwingDegrees);
        RegisterAccessorProperty(healerStateMachineConf, AICombat::HealerStateMachine, healTimeState, attackRange);
        RegisterAccessorProperty(healerStateMachineConf, AICombat::HealerStateMachine, healTimeState, attackDuration);
        RegisterAccessorProperty(healerStateMachineConf, AICombat::HealerStateMachine, healTimeState, attackDamageTime);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, maxHealth);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, logStateChanges);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, hammerVisual);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, hitSfxPath1);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, hitSfxPath2);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, hitSfxVolume);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, deathEffectPrefab);
        REGISTER_PROPERTY(healerStateMachineConf,AICombat::HealerStateMachine, projectileSpeed);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, projectileLifeTime);
        REGISTER_PROPERTY(healerStateMachineConf,AICombat::HealerStateMachine, projectileHitImpulse);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, muzzleOffset);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, healPrefab);
        REGISTER_PROPERTY(healerStateMachineConf, AICombat::HealerStateMachine, poolCode);

        DEFAULT_CONFIG_AND_REQUIRED(
            healerStateMachineConf,
            AICombat::HealerStateMachine,
            Canis::Transform,
            Canis::Material,
            Canis::Model,
            Canis::Rigidbody,
            Canis::BoxCollider);

        healerStateMachineConf.DEFAULT_DRAW_INSPECTOR(AICombat::HealerStateMachine);

        _app.RegisterScript(healerStateMachineConf);
    }

    DEFAULT_UNREGISTER_SCRIPT(healerStateMachineConf, HealerStateMachine)

    void HealerStateMachine::Create()
    {
        entity.GetComponent<Canis::Transform>();

        Canis::Rigidbody& rigidbody = entity.GetComponent<Canis::Rigidbody>();
        rigidbody.motionType = Canis::RigidbodyMotionType::KINEMATIC;
        rigidbody.useGravity = false;
        rigidbody.allowSleeping = false;
        rigidbody.linearVelocity = Canis::Vector3(0.0f);
        rigidbody.angularVelocity = Canis::Vector3(0.0f);

        entity.GetComponent<Canis::BoxCollider>().size = bodyColliderSize;

        if (entity.HasComponent<Canis::Material>())
        {
            m_baseColor = entity.GetComponent<Canis::Material>().color;
            m_hasBaseColor = true;
        }
    }

    void HealerStateMachine::Ready()
    {
        if (entity.HasComponent<Canis::Material>())
        {
            m_baseColor = entity.GetComponent<Canis::Material>().color;
            m_hasBaseColor = true;
        }

        m_currentHealth = std::max(maxHealth, 1);
        m_stateTime = 0.0f;
        m_useFirstHitSfx = true;

        ClearStates();
        AddState(lonelyState);
        AddState(healTimeState);

        ResetHammerPose();
        ChangeState(LonelyState::Name);
    }

    void HealerStateMachine::Destroy()
    {
        hammerVisual = nullptr;
        SuperPupUtilities::StateMachine::Destroy();
    }

    void HealerStateMachine::Update(float _dt)
    {
        if (!IsAlive())
            return;

        m_stateTime += _dt;
        SuperPupUtilities::StateMachine::Update(_dt);
    }

    Canis::Entity* HealerStateMachine::FindClosestTarget() const
    {
        if (targetTag.empty() || !entity.HasComponent<Canis::Transform>())
            return nullptr;

        const Canis::Transform& transform = entity.GetComponent<Canis::Transform>();
        const Canis::Vector3 origin = transform.GetGlobalPosition();
        Canis::Entity* closestTarget = nullptr;
        float closestDistance = detectionRange;

        for (Canis::Entity* candidate : entity.scene.GetEntitiesWithTag(targetTag))
        {
            if (candidate == nullptr || candidate == &entity || !candidate->active)
                continue;

            if (!candidate->HasComponent<Canis::Transform>())
                continue;

            if (const HealerStateMachine* other = candidate->GetScript<HealerStateMachine>())
            {
                if (!other->IsAlive())
                    continue;
            }

            const Canis::Vector3 candidatePosition = candidate->GetComponent<Canis::Transform>().GetGlobalPosition();
            const float distance = glm::distance(origin, candidatePosition);

            if (distance > detectionRange || distance >= closestDistance)
                continue;

            closestDistance = distance;
            closestTarget = candidate;
        }

        return closestTarget;
    }

    float HealerStateMachine::DistanceTo(const Canis::Entity& _other) const
    {
        if (!entity.HasComponent<Canis::Transform>() || !_other.HasComponent<Canis::Transform>())
            return std::numeric_limits<float>::max();

        const Canis::Vector3 selfPosition = entity.GetComponent<Canis::Transform>().GetGlobalPosition();
        const Canis::Vector3 targetPosition = _other.GetComponent<Canis::Transform>().GetGlobalPosition();
        return glm::distance(selfPosition, targetPosition);
    }

    void HealerStateMachine::FaceTarget(const Canis::Entity& _target)
    {
        if (!entity.HasComponent<Canis::Transform>() || !_target.HasComponent<Canis::Transform>())
            return;

        Canis::Transform& transform = entity.GetComponent<Canis::Transform>();
        const Canis::Vector3 selfPosition = transform.GetGlobalPosition();
        Canis::Vector3 direction = _target.GetComponent<Canis::Transform>().GetGlobalPosition() - selfPosition;
        direction.y = 0.0f;

        if (glm::dot(direction, direction) <= 0.0001f)
            return;

        direction = glm::normalize(direction);
        transform.rotation.z = std::atan2(-direction.x, -direction.y);
    }

    void HealerStateMachine::MoveTowards(const Canis::Entity& _target, float _speed, float _dt)
    {
        if (!entity.HasComponent<Canis::Transform>() || !_target.HasComponent<Canis::Transform>())
            return;

        Canis::Transform& transform = entity.GetComponent<Canis::Transform>();
        const Canis::Vector3 selfPosition = transform.GetGlobalPosition();
        Canis::Vector3 direction = _target.GetComponent<Canis::Transform>().GetGlobalPosition() - selfPosition;
        direction.y = 0.0f;

        if (glm::dot(direction, direction) <= 0.0001f)
            return;

        direction = glm::normalize(direction);
        transform.position += direction * _speed * _dt;
    }

    void HealerStateMachine::ChangeState(const std::string& _stateName)
    {
        if (SuperPupUtilities::StateMachine::GetCurrentStateName() == _stateName)
            return;

        if (!SuperPupUtilities::StateMachine::ChangeState(_stateName))
            return;

        m_stateTime = 0.0f;

        if (logStateChanges)
            Canis::Debug::Log("%s -> %s", entity.name.c_str(), _stateName.c_str());
    }

    const std::string& HealerStateMachine::GetCurrentStateName() const
    {
        return SuperPupUtilities::StateMachine::GetCurrentStateName();
    }

    float HealerStateMachine::GetStateTime() const
    {
        return m_stateTime;
    }

    float HealerStateMachine::GetAttackRange() const
    {
        return healTimeState.attackRange;
    }

    int HealerStateMachine::GetCurrentHealth() const
    {
        return m_currentHealth;
    }

    void HealerStateMachine::ResetHammerPose()
    {
        SetHammerSwing(0.0f);
    }

    void HealerStateMachine::SetHammerSwing(float _normalized)
    {
        if (hammerVisual == nullptr || !hammerVisual->HasComponent<Canis::Transform>())
            return;

        Canis::Transform& hammerTransform = hammerVisual->GetComponent<Canis::Transform>();
        const float normalized = Clamp01(_normalized);
        const float swingBlend = (normalized <= 0.5f)
            ? normalized * 2.0f
            : (1.0f - normalized) * 2.0f;

        hammerTransform.rotation.x = DEG2RAD *
            (healTimeState.hammerRestDegrees + (healTimeState.hammerSwingDegrees * swingBlend));
    }

    void HealerStateMachine::TakeDamage(int _dahealer)
    {
        if (!IsAlive())
            return;

        const int dahealerToApply = std::max(_dahealer, 0);
        if (dahealerToApply <= 0)
            return;

        m_currentHealth = std::max(0, m_currentHealth - dahealerToApply);
        PlayHitSfx();

        if (m_hasBaseColor && entity.HasComponent<Canis::Material>())
        {
            Canis::Material& material = entity.GetComponent<Canis::Material>();
            const float healthRatio = (maxHealth > 0)
                ? (static_cast<float>(m_currentHealth) / static_cast<float>(maxHealth))
                : 0.0f;

            material.color = Canis::Vector4(
                m_baseColor.x * (0.5f + (0.5f * healthRatio)),
                m_baseColor.y * (0.5f + (0.5f * healthRatio)),
                m_baseColor.z * (0.5f + (0.5f * healthRatio)),
                m_baseColor.w);
        }

        if (m_currentHealth > 0)
            return;

        if (logStateChanges)
            Canis::Debug::Log("%s was defeated.", entity.name.c_str());

        SpawnDeathEffect();
        entity.Destroy();
    }

    void HealerStateMachine::PlayHitSfx()
    {
        const Canis::AudioAssetHandle& selectedSfx = m_useFirstHitSfx ? hitSfxPath1 : hitSfxPath2;
        m_useFirstHitSfx = !m_useFirstHitSfx;

        if (selectedSfx.Empty())
            return;

        Canis::AudioManager::PlaySFX(selectedSfx, std::clamp(hitSfxVolume, 0.0f, 1.0f));
    }

    void HealerStateMachine::SpawnDeathEffect()
    {
        if (deathEffectPrefab.Empty() || !entity.HasComponent<Canis::Transform>())
            return;

        const Canis::Transform& sourceTransform = entity.GetComponent<Canis::Transform>();
        const Canis::Vector3 spawnPosition = sourceTransform.GetGlobalPosition();
        const Canis::Vector3 spawnRotation = sourceTransform.GetGlobalRotation();

        for (Canis::Entity* spawnedEntity : entity.scene.Instantiate(deathEffectPrefab))
        {
            if (spawnedEntity == nullptr || !spawnedEntity->HasComponent<Canis::Transform>())
                continue;

            Canis::Transform& spawnedTransform = spawnedEntity->GetComponent<Canis::Transform>();
            spawnedTransform.position = spawnPosition;
            spawnedTransform.rotation = spawnRotation;
        }
    }
    void HealerStateMachine::Heal(int _amount){
        const int healToApply = std::max(_amount, 0);
        if (healToApply <= 0)
            return;

        m_currentHealth = std::max(0, m_currentHealth + healToApply);
    }

    Canis::Vector3 HealerStateMachine::GetMuzzlePosition(const Canis::Transform& _transform) const
    {
        return _transform.GetGlobalPosition()
            + (_transform.GetRight() * muzzleOffset.x)
            + (_transform.GetUp() * muzzleOffset.y)
            + (_transform.GetForward() * muzzleOffset.z);
    }

    void HealerStateMachine::Fire(const Canis::Vector3& _position, const Canis::Vector3& _direction)
    {
        Debug::Log("healer in function");
        Canis::Vector3 dir = glm::normalize(_direction);

        float yaw = std::atan2(-dir.x, -dir.z);
        float pitch = std::asin(dir.y);
        Canis::Vector3 rotation = Canis::Vector3(pitch, 0.0f, yaw);

        std::vector<Canis::Entity*> loaded = entity.scene.Instantiate(healPrefab);

        Canis::Entity* projectile = nullptr;

        if (loaded.size() > 0)
        {
            projectile = loaded[0];

            if (projectile->HasComponent<Transform>())
            {
                Transform& transform = projectile->GetComponent<Transform>();
                transform.position = _position;
                //transform.rotation = rotation;
            }
        }

        if (projectile == nullptr){
            Debug::Log("heal projectile is null");
            return;
        }
        auto &bullet = projectile->GetComponent<Canis::Rigidbody>();
        
        
        bullet.AddForce(dir*20.0f,Canis::Rigidbody3DForceMode::IMPULSE);
        Debug::Log("healer applied force");
        
        Debug::Log("healer fired a shot");
    }


    bool HealerStateMachine::IsAlive() const
    {
        return m_currentHealth > 0;
    }
}
