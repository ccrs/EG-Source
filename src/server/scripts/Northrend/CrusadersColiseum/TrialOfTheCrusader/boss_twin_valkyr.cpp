/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "trial_of_the_crusader.h"
#include "Containers.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include <algorithm>
#include <array>

enum TwinValkyrMisc
{
    SAY_AGGRO = 0,
    SAY_LIGHT_VORTEX,
    SAY_DARK_VORTEX,
    EMOTE_VORTEX,
    EMOTE_TWIN_PACT,
    SAY_TWIN_PACT,
    SAY_KILL_PLAYER,
    SAY_BERSERK,
    SAY_DEATH,
    WHISPER_TOUCH,
    EMOTE_BERSERK,

    TEXT_EMPOWERED_DARKNESS = 35850,
    TEXT_EMPOWERED_LIGHT = 35851,

    SPELL_HITTIN_YA = 66073,
    SPELL_UBER_SPELL_CONTROLLER = 66829,
    SPELL_BULLET_SUMMON_TRIGGER = 66077,
    SPELL_SPECIAL_DUMMY_COOLDOWN = 66061,
    SPELL_VALKYR_QUICKNESS = 65949,
    SPELL_BERSERK = 64238,
    SPELL_BERSERK_SISTER = 68378,

    SPELL_TWIN_EMPATHY_EYDIS = 66132,
    SPELL_SURGE_OF_LIGHT = 65766,
    SPELL_LIGHT_VORTEX = 66046,
    SPELL_LIGHT_VORTEX_DAMAGE = 66048,
    SPELL_SHIELD_OF_LIGHTS = 65858,
    SPELL_TWIN_PACT_LIGHT = 65876,
    SPELL_POWER_OF_THE_TWINS_FJOLA = 65916,
    SPELL_TWIN_SPIKE_LIGHT = 66075,
    SPELL_TOUCH_OF_LIGHT = 65950,
    SPELL_INSTAKILL_DARK_VALKYR = 68400,
    SPELL_AURA_STATE_RAID_ENCOUNTER = 68403,
    SPELL_LIGHT_ESSENCE = 65686,
    SPELL_EMPOWERED_LIGHT = 65748,
    SPELL_LIGHT_BALL_PASSIVE = 65794,
    SPELL_UNLEASHED_LIGHT = 65795,

    SPELL_TWIN_EMPATHY_FJOLA = 66133,
    SPELL_SURGE_OF_DARKNESS = 65768,
    SPELL_DARK_VORTEX = 66058,
    SPELL_DARK_VORTEX_DAMAGE = 66059,
    SPELL_SHIELD_OF_DARKNESS = 65874,
    SPELL_TWIN_PACT_DARK = 65875,
    SPELL_POWER_OF_THE_TWINS_EYDIS = 65879,
    SPELL_TWIN_SPIKE_DARK = 66069,
    SPELL_TOUCH_OF_DARKNESS = 66001,
    SPELL_INSTAKILL_LIGHT_VALKYR = 68401,
    SPELL_AURA_STATE_VULNERABLE = 68402,
    SPELL_DARK_ESSENCE = 65684,
    SPELL_EMPOWERED_DARKNESS = 65724,
    SPELL_DARK_BALL_PASSIVE = 65796,
    SPELL_UNLEASHED_DARK = 65808,

    SPELL_POWERING_UP = 67590,
    SPELL_SURGE_OF_SPEED = 65828,
    SPELL_BULLET_AGGRO = 68497,

    SPLINE_CHAIN_INITIAL_MOVEMENT = 1,

    POINT_INITIAL_MOVEMENT = 1,
    POINT_BULLET_STALKER,

    ACTION_SPECIAL_ABILITY = 1,
    ACTION_VORTEX,
    ACTION_PACT,
    ACTION_POWER_OF_THE_TWINS,
    ACTION_PACT_ENDED,
    ACTION_POWER_ENDED,

    GROUP_TWIN_SPIKE = 1,
    GROUP_BULLETS,

    STAGE_LIGHT_VORTEX = 0,
    STAGE_LIGHT_PACT,
    STAGE_DARK_VORTEX,
    STAGE_DARK_PACT,
    STAGES_COUNT
};

static constexpr std::array<uint32, 4> PoweringUpSpells =
{
    SPELL_LIGHT_VORTEX_DAMAGE,
    SPELL_DARK_VORTEX_DAMAGE,
    SPELL_UNLEASHED_LIGHT,
    SPELL_UNLEASHED_DARK
};

static constexpr std::array<uint32, 4> DamagePerPoweringUpStack =
{
    600,
    800,
    675,
    1500
};

struct TwinValkyrData
{
    uint32 SisterData;
    uint32 EmpathySpell;
    uint32 SurgeSpell;
    uint32 VortexSpell;
    uint32 ShieldSpell;
    uint32 PactSpell;
    uint32 PowerSpell;
    uint32 SpikeSpell;
    uint32 TouchSpell;
    uint32 InstakillSpell;
    uint32 AuraStateSpell;
    uint8 VortexText;
    Milliseconds MoveDelay;
};

static TwinValkyrData const FjolaData = { DATA_EYDIS_DARKBANE, SPELL_TWIN_EMPATHY_EYDIS, SPELL_SURGE_OF_LIGHT, SPELL_LIGHT_VORTEX, SPELL_SHIELD_OF_LIGHTS, SPELL_TWIN_PACT_LIGHT, SPELL_POWER_OF_THE_TWINS_FJOLA, SPELL_TWIN_SPIKE_LIGHT, SPELL_TOUCH_OF_LIGHT, SPELL_INSTAKILL_DARK_VALKYR, SPELL_AURA_STATE_RAID_ENCOUNTER, SAY_LIGHT_VORTEX, 3590ms };
static TwinValkyrData const EydisData = { DATA_FJOLA_LIGHTBANE, SPELL_TWIN_EMPATHY_FJOLA, SPELL_SURGE_OF_DARKNESS, SPELL_DARK_VORTEX, SPELL_SHIELD_OF_DARKNESS, SPELL_TWIN_PACT_DARK, SPELL_POWER_OF_THE_TWINS_EYDIS, SPELL_TWIN_SPIKE_DARK, SPELL_TOUCH_OF_DARKNESS, SPELL_INSTAKILL_LIGHT_VALKYR, SPELL_AURA_STATE_VULNERABLE, SAY_DARK_VORTEX, 3240ms };

struct boss_twin_baseAI : public BossAI
{
    boss_twin_baseAI(Creature* creature, TwinValkyrData const& data) : BossAI(creature, DATA_TWIN_VALKIRIES), _data(data) { }

    void Reset() override { }

    void JustAppeared() override
    {
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_HASTE_SPELLS, true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_HEALING_PCT, true);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        DoCastSelf(SPELL_HITTIN_YA, true);
        DoAddEvent(2s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            DoCastSelf(_data.EmpathySpell);
            return true;
        }));
        DoAddEvent(_data.MoveDelay, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->GetMotionMaster()->MoveAlongSplineChain(POINT_INITIAL_MOVEMENT, SPLINE_CHAIN_INITIAL_MOVEMENT, true);
            return true;
        }));
        DoAddEvent(12100ms, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            return true;
        }));
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetCombatPulseDelay(5);
        instance->SetBossState(DATA_TWIN_VALKIRIES, IN_PROGRESS);
        DoCastSelf(_data.AuraStateSpell);
        DoCastSelf(_data.EmpathySpell);
        DoCastSelf(_data.SurgeSpell);
        Talk(SAY_AGGRO);
        DoZoneInCombat();
        if (Creature* sister = GetSister())
            DoZoneInCombat(sister);
        ScheduleTasks();
    }

    void ScheduleTasks() override
    {
        ScheduleTwinSpike(12s, 15s);
        if (IsHeroic())
            ScheduleTouch(10s, 15s);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_VORTEX:
                Talk(EMOTE_VORTEX);
                Talk(_data.VortexText);
                DoCastSelf(_data.VortexSpell);
                if (Creature* sister = GetSister())
                {
                    sister->AI()->Talk(_data.VortexText);
                    sister->CastSpell(sister, SPELL_SPECIAL_DUMMY_COOLDOWN);
                }
                break;
            case ACTION_PACT:
                Talk(EMOTE_TWIN_PACT);
                Talk(SAY_TWIN_PACT);
                if (Creature* sister = GetSister())
                {
                    sister->AI()->Talk(SAY_TWIN_PACT);
                    sister->AI()->DoAction(ACTION_POWER_OF_THE_TWINS);
                }
                DoCastSelf(_data.ShieldSpell);
                DoCastSelf(_data.PactSpell);
                break;
            case ACTION_POWER_OF_THE_TWINS:
                DoCastSelf(_data.PowerSpell);
                break;
            case ACTION_PACT_ENDED:
                me->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(_data.PowerSpell, me));
                me->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_VALKYR_QUICKNESS, me));
                break;
            case ACTION_POWER_ENDED:
                ScheduleTwinSpike(11s, 16s);
                break;
            default:
                break;
        }
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != sSpellMgr->GetSpellIdForDifficulty(_data.PactSpell, me))
            return;

        if (Creature* sister = GetSister())
            sister->AI()->DoAction(ACTION_PACT_ENDED);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        instance->SetBossState(DATA_TWIN_VALKIRIES, FAIL);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL_PLAYER);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Creature* sister = GetSister();
        if (!sister || !sister->IsAlive())
        {
            instance->SetBossState(DATA_TWIN_VALKIRIES, DONE);
            return;
        }

        DoAddEvent(100ms, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            Creature* sister = GetSister();
            if (sister && sister->IsAlive())
                DoCastSelf(_data.InstakillSpell, true);
            return true;
        }));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff, [this]
        {
            DoMeleeAttackIfReady();
        });
    }

protected:
    Creature* GetSister()
    {
        return instance->GetCreature(_data.SisterData);
    }

private:
    void ScheduleTwinSpike(Seconds min, Seconds max)
    {
        scheduler.CancelGroup(GROUP_TWIN_SPIKE);
        scheduler.Schedule(min, max, GROUP_TWIN_SPIKE, [this](TaskContext context)
        {
            if (DoCastVictim(_data.SpikeSpell) == SPELL_CAST_OK)
                ScheduleTwinSpike(21s, 23s);
            else
                context.Repeat(1s);
        });
    }

    void ScheduleTouch(Seconds min, Seconds max)
    {
        scheduler.Schedule(min, max, [this](TaskContext context)
        {
            if (DoCastSelf(_data.TouchSpell) == SPELL_CAST_OK)
                ScheduleTouch(20s, 20s);
            else
                context.Repeat(1s);
        });
    }

    TwinValkyrData const& _data;
};

struct boss_fjola : public boss_twin_baseAI
{
    boss_fjola(Creature* creature) : boss_twin_baseAI(creature, FjolaData), _stages{ STAGE_LIGHT_VORTEX, STAGE_LIGHT_PACT, STAGE_DARK_VORTEX, STAGE_DARK_PACT }, _currentStage(STAGES_COUNT) { }

    void JustAppeared() override
    {
        boss_twin_baseAI::JustAppeared();
        instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, EVENT_START_TWINS_FIGHT);
    }

    void JustEngagedWith(Unit* who) override
    {
        instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, EVENT_START_TWINS_FIGHT);
        boss_twin_baseAI::JustEngagedWith(who);
        DoCastSelf(SPELL_UBER_SPELL_CONTROLLER);
    }

    void ScheduleTasks() override
    {
        boss_twin_baseAI::ScheduleTasks();
        ScheduleBullets(20s, 21s);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SPECIAL_ABILITY:
            {
                if (_currentStage == STAGES_COUNT)
                {
                    Trinity::Containers::RandomShuffle(_stages);
                    _currentStage = 0;
                }

                Creature* sister = GetSister();
                switch (_stages[_currentStage++])
                {
                    case STAGE_LIGHT_VORTEX:
                        DoAction(ACTION_VORTEX);
                        break;
                    case STAGE_LIGHT_PACT:
                        DoAction(ACTION_PACT);
                        break;
                    case STAGE_DARK_VORTEX:
                        if (sister)
                            sister->AI()->DoAction(ACTION_VORTEX);
                        break;
                    case STAGE_DARK_PACT:
                        if (sister)
                            sister->AI()->DoAction(ACTION_PACT);
                        break;
                    default:
                        break;
                }
                break;
            }
            case ACTION_POWER_ENDED:
                boss_twin_baseAI::DoAction(action);
                ScheduleBullets(20s, 21s);
                break;
            default:
                boss_twin_baseAI::DoAction(action);
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        DoCastSelf(SPELL_CLEAR_VALKYR_ESSENCE, true);
        DoCastSelf(SPELL_CLEAR_VALKYR_TOUCH, true);
        boss_twin_baseAI::JustDied(killer);
    }

private:
    void ScheduleBullets(Seconds min, Seconds max)
    {
        scheduler.CancelGroup(GROUP_BULLETS);
        scheduler.Schedule(min, max, GROUP_BULLETS, [this](TaskContext context)
        {
            if (instance->GetData(DATA_ALIVE_BULLETS) > (Is25ManRaid() ? 20u : 15u))
            {
                context.Repeat(1s);
                return;
            }

            DoCastSelf(SPELL_BULLET_SUMMON_TRIGGER);
            ScheduleBullets(30s, 30s);
        });
    }

    std::array<uint8, STAGES_COUNT> _stages;
    uint8 _currentStage;
};

struct boss_eydis : public boss_twin_baseAI
{
    boss_eydis(Creature* creature) : boss_twin_baseAI(creature, EydisData) { }

    void ScheduleTasks() override
    {
        boss_twin_baseAI::ScheduleTasks();
        scheduler.Schedule(IsHeroic() ? 6min : 8min, [this](TaskContext /*context*/)
        {
            Talk(EMOTE_BERSERK);
            Talk(SAY_BERSERK);
            if (Creature* sister = GetSister())
                sister->AI()->Talk(SAY_BERSERK);
            DoCastSelf(SPELL_BERSERK, true);
            DoCastSelf(SPELL_BERSERK_SISTER, true);
        });
    }
};

struct npc_unleashed_ballAI : public ScriptedAI
{
    npc_unleashed_ballAI(Creature* creature, uint32 passiveSpell) : ScriptedAI(creature), _passiveSpell(passiveSpell) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(_passiveSpell, true);
        DoAddEvent(randtime(1700ms, 2300ms), new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            DoCastSelf(SPELL_BULLET_AGGRO, true);
            return true;
        }));
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_BULLET_STALKER)
            DoCastSelf(SPELL_BULLET_AGGRO, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(2s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    uint32 _passiveSpell;
};

struct npc_unleashed_dark : public npc_unleashed_ballAI
{
    npc_unleashed_dark(Creature* creature) : npc_unleashed_ballAI(creature, SPELL_DARK_BALL_PASSIVE) { }
};

struct npc_unleashed_light : public npc_unleashed_ballAI
{
    npc_unleashed_light(Creature* creature) : npc_unleashed_ballAI(creature, SPELL_LIGHT_BALL_PASSIVE) { }
};

// 66829, 67315, 67316, 67317 - Uber Spell Controller
class EG_spell_twin_valkyr_uber_spell_controller : public AuraScript
{
    PrepareAuraScript(EG_spell_twin_valkyr_uber_spell_controller);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (GetTarget()->IsAlive())
            GetTarget()->GetAI()->DoAction(ACTION_SPECIAL_ABILITY);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(EG_spell_twin_valkyr_uber_spell_controller::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 66140, 67158, 67159, 67160 - Light Bullet Summon Trigger
// 66141, 67161, 67162, 67163 - Dark Bullet Summon Trigger
class EG_spell_twin_valkyr_bullet_summon : public SpellScript
{
    PrepareSpellScript(EG_spell_twin_valkyr_bullet_summon);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Trinity::Containers::RandomResize(targets, GetCaster()->GetMap()->Is25ManRaid() ? 15 : 10);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_twin_valkyr_bullet_summon::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 66312 - Light Ball Passive
// 66314 - Dark Ball Passive
class EG_spell_twin_valkyr_ball_passive : public SpellScript
{
    PrepareSpellScript(EG_spell_twin_valkyr_ball_passive);

public:
    EG_spell_twin_valkyr_ball_passive(uint32 unleashedSpell) : SpellScript(), _unleashedSpell(unleashedSpell) { }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ _unleashedSpell });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (GetCaster()->IsAlive())
            GetCaster()->CastSpell(GetCaster(), _unleashedSpell, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_twin_valkyr_ball_passive::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }

    uint32 _unleashedSpell;
};

// 68497 - Bullet Aggro
class EG_spell_twin_valkyr_bullet_aggro : public SpellScript
{
    PrepareSpellScript(EG_spell_twin_valkyr_bullet_aggro);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit const* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return target->IsWithinDist(caster, 3.0f);
        });
        Trinity::Containers::RandomResize(targets, 1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->GetMotionMaster()->MovePoint(POINT_BULLET_STALKER, *GetHitUnit(), false);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_twin_valkyr_bullet_aggro::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_twin_valkyr_bullet_aggro::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 65875, 67303, 67304, 67305 - Twin's Pact
// 65876, 67306, 67307, 67308 - Twin's Pact
class EG_spell_twin_valkyr_twins_pact : public SpellScript
{
    PrepareSpellScript(EG_spell_twin_valkyr_twins_pact);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->GetAI()->DoAction(ACTION_PACT_ENDED);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_twin_valkyr_twins_pact::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 65950, 67296, 67297, 67298 - Touch of Light
// 66001, 67281, 67282, 67283 - Touch of Darkness
class EG_spell_twin_valkyr_touch : public SpellScript
{
    PrepareSpellScript(EG_spell_twin_valkyr_touch);

public:
    EG_spell_twin_valkyr_touch(uint32 oppositeEssence) : SpellScript(), _oppositeEssence(oppositeEssence), _target(nullptr) { }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ _oppositeEssence });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (!_target)
        {
            uint32 const essence = sSpellMgr->GetSpellIdForDifficulty(_oppositeEssence, GetCaster());
            targets.remove_if([essence](WorldObject const* target)
            {
                Player const* player = target->ToPlayer();
                return !player || !player->HasAura(essence);
            });
            if (!targets.empty())
                _target = Trinity::Containers::SelectRandomContainerElement(targets);
        }

        targets.clear();
        if (_target)
            targets.push_back(_target);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Creature* caster = GetCaster()->ToCreature())
            caster->AI()->Talk(WHISPER_TOUCH, GetHitUnit());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_twin_valkyr_touch::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_twin_valkyr_touch::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_twin_valkyr_touch::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
    }

    uint32 _oppositeEssence;
    WorldObject* _target;
};

// 67547 - Clear Val'kyr Essence
class EG_spell_twin_valkyr_clear_essence : public SpellScript
{
    PrepareSpellScript(EG_spell_twin_valkyr_clear_essence);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LIGHT_ESSENCE, SPELL_DARK_ESSENCE, SPELL_POWERING_UP });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_LIGHT_ESSENCE, GetHitUnit()));
        GetHitUnit()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_DARK_ESSENCE, GetHitUnit()));
        GetHitUnit()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_POWERING_UP, GetHitUnit()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_twin_valkyr_clear_essence::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 68084 - Clear Val'kyr Touch of Light/Dark
class EG_spell_twin_valkyr_clear_touch : public SpellScript
{
    PrepareSpellScript(EG_spell_twin_valkyr_clear_touch);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TOUCH_OF_LIGHT, SPELL_TOUCH_OF_DARKNESS });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_TOUCH_OF_LIGHT, GetHitUnit()));
        GetHitUnit()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_TOUCH_OF_DARKNESS, GetHitUnit()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_twin_valkyr_clear_touch::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 67590, 67602, 67603, 67604 - Powering Up
class spell_powering_up : public SpellScript
{
    PrepareSpellScript(spell_powering_up);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_EMPOWERED_DARKNESS, SPELL_EMPOWERED_LIGHT });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Player* target = GetHitPlayer();
        if (!target || target->GetAuraCount(GetSpellInfo()->Id) < GetSpellInfo()->StackAmount)
            return;

        if (target->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_DARK_ESSENCE, target)))
        {
            target->CastSpell(target, SPELL_EMPOWERED_DARKNESS, true);
            target->Whisper(TEXT_EMPOWERED_DARKNESS, target, true);
        }
        else
        {
            target->CastSpell(target, SPELL_EMPOWERED_LIGHT, true);
            target->Whisper(TEXT_EMPOWERED_LIGHT, target, true);
        }

        target->RemoveAurasDueToSpell(GetSpellInfo()->Id);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_powering_up::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 65684, 67176, 67177, 67178 - Dark Essence
class spell_twin_valkyr_dark_essence : public AuraScript
{
    PrepareAuraScript(spell_twin_valkyr_dark_essence);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LIGHT_ESSENCE });
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_LIGHT_ESSENCE, GetTarget()));
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_twin_valkyr_dark_essence::AfterApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 65686, 67222, 67223, 67224 - Light Essence
class spell_twin_valkyr_light_essence : public AuraScript
{
    PrepareAuraScript(spell_twin_valkyr_light_essence);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DARK_ESSENCE });
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_DARK_ESSENCE, GetTarget()));
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_twin_valkyr_light_essence::AfterApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 65684, 67176, 67177, 67178 - Dark Essence
// 65686, 67222, 67223, 67224 - Light Essence
class spell_valkyr_essences : public AuraScript
{
    PrepareAuraScript(spell_valkyr_essences);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_POWERING_UP, SPELL_SURGE_OF_SPEED, SPELL_LIGHT_VORTEX_DAMAGE, SPELL_DARK_VORTEX_DAMAGE, SPELL_UNLEASHED_LIGHT, SPELL_UNLEASHED_DARK });
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& damageInfo, uint32& absorbAmount)
    {
        SpellInfo const* spellInfo = damageInfo.GetSpellInfo();
        if (!spellInfo)
            return;

        Unit* target = GetTarget();
        bool const powering = std::any_of(PoweringUpSpells.begin(), PoweringUpSpells.end(), [spellInfo, target](uint32 spellId)
        {
            return spellInfo->Id == sSpellMgr->GetSpellIdForDifficulty(spellId, target);
        });
        if (!powering)
            return;

        if (roll_chance_i(30))
            target->CastSpell(target, SPELL_SURGE_OF_SPEED, true);

        int32 const stacks = absorbAmount / DamagePerPoweringUpStack[target->GetMap()->GetSpawnMode()];
        if (stacks < 1)
            return;

        uint32 const poweringUp = sSpellMgr->GetSpellIdForDifficulty(SPELL_POWERING_UP, target);
        Aura* aura = target->GetAura(poweringUp);
        if (aura)
            aura->ModStackAmount(stacks - 1);
        target->CastSpell(target, SPELL_POWERING_UP, true);
        if (!aura)
            if (Aura* newAura = target->GetAura(poweringUp))
                newAura->ModStackAmount(stacks - 1);
    }

    void Register() override
    {
        AfterEffectAbsorb += AuraEffectAbsorbFn(spell_valkyr_essences::HandleAbsorb, EFFECT_0);
    }
};

// 65879, 67244, 67245, 67246 - Power of the Twins
// 65916, 67248, 67249, 67250 - Power of the Twins
class spell_power_of_the_twins : public AuraScript
{
    PrepareAuraScript(spell_power_of_the_twins);

    bool Load() override
    {
        return GetUnitOwner()->GetTypeId() == TYPEID_UNIT;
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* target = GetTarget()->ToCreature();
        target->SetVirtualItem(1, target->GetVirtualItemId(0));
        target->SetCanDualWield(true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* target = GetTarget()->ToCreature();
        target->SetVirtualItem(1, 0);
        target->SetCanDualWield(false);
        target->AI()->DoAction(ACTION_POWER_ENDED);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_power_of_the_twins::HandleApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_power_of_the_twins::HandleRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_twin_valkyr()
{
    RegisterTrialOfTheCrusaderCreatureAI(boss_fjola);
    RegisterTrialOfTheCrusaderCreatureAI(boss_eydis);
    RegisterTrialOfTheCrusaderCreatureAI(npc_unleashed_light);
    RegisterTrialOfTheCrusaderCreatureAI(npc_unleashed_dark);

    RegisterSpellScript(EG_spell_twin_valkyr_uber_spell_controller);
    RegisterSpellScript(EG_spell_twin_valkyr_bullet_summon);
    RegisterSpellScriptWithArgs(EG_spell_twin_valkyr_ball_passive, "EG_spell_twin_valkyr_light_ball_passive", SPELL_UNLEASHED_LIGHT);
    RegisterSpellScriptWithArgs(EG_spell_twin_valkyr_ball_passive, "EG_spell_twin_valkyr_dark_ball_passive", SPELL_UNLEASHED_DARK);
    RegisterSpellScript(EG_spell_twin_valkyr_bullet_aggro);
    RegisterSpellScript(EG_spell_twin_valkyr_twins_pact);
    RegisterSpellScriptWithArgs(EG_spell_twin_valkyr_touch, "EG_spell_twin_valkyr_touch_of_light", SPELL_DARK_ESSENCE);
    RegisterSpellScriptWithArgs(EG_spell_twin_valkyr_touch, "EG_spell_twin_valkyr_touch_of_darkness", SPELL_LIGHT_ESSENCE);
    RegisterSpellScript(EG_spell_twin_valkyr_clear_essence);
    RegisterSpellScript(EG_spell_twin_valkyr_clear_touch);
    RegisterSpellScript(spell_powering_up);
    RegisterSpellScript(spell_twin_valkyr_dark_essence);
    RegisterSpellScript(spell_twin_valkyr_light_essence);
    RegisterSpellScript(spell_valkyr_essences);
    RegisterSpellScript(spell_power_of_the_twins);
}
