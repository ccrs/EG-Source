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
#include "EnumFlag.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include <functional>
#include <unordered_set>

enum FactionChampionsMisc
{
    SPELL_CHAMPIONS_AEGIS = 68595,
    SPELL_TARGETING_MARKER_PROC = 65750,
    SPELL_TARGETING_MARKER = 65482,
    SPELL_ANALYZE_RAID_COMPOSITION = 65480,
    SPELL_HIGH_ARMOR_TARGET = 65472,
    SPELL_MEDIUM_ARMOR_TARGET = 65473,
    SPELL_LOW_ARMOR_TARGET = 65474,
    SPELL_BEING_ATTACKED = 66162,
    SPELL_BEING_ATTACKED_STACK = 66161,
    SPELL_LEAP = 67382,
    SPELL_PVP_TRINKET = 65547,
    SPELL_MELEE_EVALUATE_THREAT = 65789,
    SPELL_NUKER_EVALUATE_THREAT = 65776,
    SPELL_HEALER_EVALUATE_THREAT = 66156,
    SPELL_HUNTER_EVALUATE_THREAT = 66202,
    SPELL_FORBEARANCE = 25771,
    SPELL_AVENGING_WRATH_MARKER = 61987,
    SPELL_DIVINE_SHIELD_EXCLUDE_AURA = 61988,

    SPELL_LIFEBLOOM = 66093,
    SPELL_NOURISH = 66066,
    SPELL_REGROWTH = 66067,
    SPELL_REJUVENATION = 66065,
    SPELL_TRANQUILITY = 66086,
    SPELL_BARKSKIN = 65860,
    SPELL_THORNS = 66068,
    SPELL_NATURE_GRASP = 66071,

    SPELL_LESSER_HEALING_WAVE = 66055,
    SPELL_RIPTIDE = 66053,
    SPELL_CLEANSE_SPIRIT = 66056,
    SPELL_HEROISM = 65983,
    SPELL_BLOODLUST = 65980,
    SPELL_HEX = 66054,
    SPELL_EARTH_SHIELD = 66063,
    SPELL_EARTH_SHIELD_HEAL = 66064,
    SPELL_EARTH_SHOCK = 65973,
    SPELL_GROUNDING_TOTEM = 65989,
    SPELL_WINDFURY_TOTEM = 65990,
    SPELL_STRENGTH_OF_EARTH_TOTEM = 65991,
    SPELL_TREMOR_TOTEM = 65992,
    SPELL_HEALING_STREAM_TOTEM = 65995,
    SPELL_SEARING_TOTEM = 65997,

    SPELL_HAND_OF_FREEDOM = 66115,
    SPELL_DIVINE_SHIELD = 66010,
    SPELL_CLEANSE = 66116,
    SPELL_FLASH_OF_LIGHT = 66113,
    SPELL_HOLY_LIGHT = 66112,
    SPELL_HOLY_SHOCK = 66114,
    SPELL_HAND_OF_PROTECTION = 66009,
    SPELL_HAMMER_OF_JUSTICE = 66613,

    SPELL_RENEW = 66177,
    SPELL_POWER_WORD_SHIELD = 66099,
    SPELL_FLASH_HEAL = 66104,
    SPELL_DISPEL_MAGIC = 65546,
    SPELL_PSYCHIC_SCREAM = 65543,
    SPELL_MANA_BURN = 66100,
    SPELL_PENANCE = 66097,

    SPELL_SILENCE = 65542,
    SPELL_VAMPIRIC_TOUCH = 65490,
    SPELL_SHADOW_WORD_PAIN = 65541,
    SPELL_MIND_FLAY = 65488,
    SPELL_MIND_BLAST = 65492,
    SPELL_PSYCHIC_HORROR = 65545,
    SPELL_DISPERSION = 65544,
    SPELL_DISPERSION_MANA = 60069,
    SPELL_DISPERSION_IMMUNITY = 63230,
    SPELL_SHADOWFORM = 37816,

    SPELL_HELLFIRE = 65816,
    SPELL_CORRUPTION = 65810,
    SPELL_CURSE_OF_AGONY = 65814,
    SPELL_CURSE_OF_EXHAUSTION = 65815,
    SPELL_FEAR = 65809,
    SPELL_SEARING_PAIN = 65819,
    SPELL_SHADOW_BOLT = 65821,
    SPELL_UNSTABLE_AFFLICTION = 65812,
    SPELL_UNSTABLE_AFFLICTION_DISPEL = 65813,
    SPELL_SUMMON_FELHUNTER = 67514,

    SPELL_ARCANE_BARRAGE = 65799,
    SPELL_ARCANE_BLAST = 65791,
    SPELL_ARCANE_EXPLOSION = 65800,
    SPELL_BLINK = 65793,
    SPELL_COUNTERSPELL = 65790,
    SPELL_FROST_NOVA = 65792,
    SPELL_FROSTBOLT = 65807,
    SPELL_ICE_BLOCK = 65802,
    SPELL_POLYMORPH = 65801,

    SPELL_AIMED_SHOT = 65883,
    SPELL_DETERRENCE = 65871,
    SPELL_SELF_ROOT_FOREVER = 42716,
    SPELL_DISENGAGE = 65869,
    SPELL_DISENGAGE_LEAP = 65870,
    SPELL_EXPLOSIVE_SHOT = 65866,
    SPELL_FROST_TRAP = 65880,
    SPELL_SHOOT = 65868,
    SPELL_STEADY_SHOT = 65867,
    SPELL_WING_CLIP = 66207,
    SPELL_WYVERN_STING = 65877,
    SPELL_WYVERN_STING_DAMAGE = 65878,
    SPELL_CALL_PET = 67777,

    SPELL_CYCLONE = 65859,
    SPELL_ENTANGLING_ROOTS = 65857,
    SPELL_FAERIE_FIRE = 65863,
    SPELL_FORCE_OF_NATURE = 65861,
    SPELL_INSECT_SWARM = 65855,
    SPELL_MOONFIRE = 65856,
    SPELL_STARFIRE = 65854,
    SPELL_WRATH = 65862,

    SPELL_BLADESTORM = 65947,
    SPELL_INTIMIDATING_SHOUT = 65930,
    SPELL_MORTAL_STRIKE = 65926,
    SPELL_CHARGE = 65927,
    SPELL_DISARM = 65935,
    SPELL_OVERPOWER = 65924,
    SPELL_UNRELENTING_ASSAULT = 65925,
    SPELL_SUNDER_ARMOR = 65936,
    SPELL_SHATTERING_THROW = 65940,
    SPELL_SHATTERING_THROW_DISPEL = 65941,
    SPELL_RETALIATION = 65932,
    SPELL_RETALIATION_STRIKE = 65934,

    SPELL_CHAINS_OF_ICE = 66020,
    SPELL_DEATH_COIL = 66019,
    SPELL_DEATH_GRIP = 66017,
    SPELL_DEATH_GRIP_PULL = 49560,
    SPELL_FROST_STRIKE = 66047,
    SPELL_ICEBOUND_FORTITUDE = 66023,
    SPELL_ICY_TOUCH = 66021,
    SPELL_STRANGULATE = 66018,

    SPELL_FAN_OF_KNIVES = 65955,
    SPELL_BLIND = 65960,
    SPELL_CLOAK_OF_SHADOWS = 65961,
    SPELL_BLADE_FLURRY = 65956,
    SPELL_SHADOWSTEP = 66178,
    SPELL_HEMORRHAGE = 65954,
    SPELL_EVISCERATE = 65957,
    SPELL_WOUND_POISON = 65963,

    SPELL_LAVA_LASH = 65974,
    SPELL_STORMSTRIKE = 65970,
    SPELL_WINDFURY_WEAPON = 65975,
    SPELL_FLAMETONGUE_WEAPON = 65979,
    SPELL_MAELSTROM_WEAPON = 65988,
    SPELL_MAELSTROM_WEAPON_STACK = 65986,
    SPELL_LIGHTNING_BOLT = 65987,

    SPELL_AVENGING_WRATH = 66011,
    SPELL_CRUSADER_STRIKE = 66003,
    SPELL_DIVINE_STORM = 66006,
    SPELL_HAMMER_OF_JUSTICE_RETRIBUTION = 66007,
    SPELL_JUDGEMENT_OF_COMMAND = 66005,
    SPELL_REPENTANCE = 66008,
    SPELL_SEAL_OF_COMMAND = 66004,

    SPELL_DEVOUR_MAGIC = 67518,
    SPELL_SPELL_LOCK = 67519,
    SPELL_CLAW = 67793,

    NPC_TREMOR_TOTEM = 5913,
    NPC_GROUNDING_TOTEM = 5925,
    NPC_WINDFURY_TOTEM = 6112,
    NPC_STRENGTH_OF_EARTH_TOTEM = 31129,
    NPC_HEALING_STREAM_TOTEM = 34686,
    NPC_SEARING_TOTEM = 34687,

    DATA_IS_HEALER = 1
};

enum ChampionFlags : uint8
{
    CHAMPION_FLAG_MELEE_ATTACK = 0x01,
    CHAMPION_FLAG_RANGED = 0x02,
    CHAMPION_FLAG_HEALER = 0x04
};

DEFINE_ENUM_FLAG(ChampionFlags);

static std::unordered_set<uint32> const TotemEntries = { NPC_TREMOR_TOTEM, NPC_GROUNDING_TOTEM, NPC_WINDFURY_TOTEM, NPC_STRENGTH_OF_EARTH_TOTEM, NPC_HEALING_STREAM_TOTEM, NPC_SEARING_TOTEM };

struct ChampionTargetOptions
{
    float Range = 0.0f;
    bool ExceptVictim = false;
    uint32 WithoutAura = 0;
    bool Casting = false;
};

struct ChampionAllyOptions
{
    float Range = 0.0f;
    uint32 WithoutAura = 0;
    uint32 DispelMask = 0;
    uint32 MechanicMask = 0;
    bool Healer = false;
    uint32 MinStacks = 0;
    int32 HealthBelowPct = 0;
};

struct npc_toc_combatantAI : public ScriptedAI
{
    npc_toc_combatantAI(Creature* creature, uint32 evaluateThreatSpell, ChampionFlags flags) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _evaluateThreatSpell(evaluateThreatSpell), _flags(flags)
    {
        SetBoundary(_instance->GetBossBoundary(DATA_FACTION_CRUSADERS));
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    void JustAppeared() override
    {
        DoCastSelf(SPELL_CHAMPIONS_AEGIS, true);
        DoCastSelf(SPELL_BEING_ATTACKED, true);
    }

    void JustSummoned(Creature* summon) override
    {
        _instance->SetGuidData(DATA_CHAMPION_SUMMON, summon->GetGUID());
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return IsInBoundary(target);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatPulseDelay(5);
        DoZoneInCombat();
        _instance->SetBossState(DATA_FACTION_CRUSADERS, IN_PROGRESS);
        DoCastSelf(SPELL_ANALYZE_RAID_COMPOSITION, true);
        _scheduler.Schedule(4s, 8s, [this](TaskContext context)
        {
            DoCastSelf(_evaluateThreatSpell, true);
            context.Repeat(5s, 8s);
        });
        ScheduleAbilities();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            _instance->SetData(DATA_CHAMPION_KILLED_PLAYER, 0);
    }

    void AttackStart(Unit* who) override
    {
        if (_flags.HasFlag(CHAMPION_FLAG_HEALER))
            me->Attack(who, false);
        else if (_flags.HasFlag(CHAMPION_FLAG_RANGED))
            AttackStartCaster(who, 20.0f);
        else
            ScriptedAI::AttackStart(who);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_IS_HEALER && _flags.HasFlag(CHAMPION_FLAG_HEALER) ? 1 : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff, [this]
        {
            if (_flags.HasFlag(CHAMPION_FLAG_MELEE_ATTACK))
                DoMeleeAttackIfReady();
        });
    }

protected:
    virtual void ScheduleAbilities() = 0;

    void ScheduleAbility(Milliseconds firstMin, Milliseconds firstMax, Milliseconds repeatMin, Milliseconds repeatMax, std::function<bool()> ability)
    {
        _scheduler.Schedule(firstMin, firstMax, [this, repeatMin, repeatMax, ability = std::move(ability)](TaskContext context)
        {
            if (GameTime::Now() < _globalCooldown || !ability())
            {
                context.Repeat(500ms);
                return;
            }

            _globalCooldown = GameTime::Now() + 1500ms;
            context.Repeat(repeatMin, repeatMax);
        });
    }

    bool TryCast(Unit* target, uint32 spellId)
    {
        if (!target)
            return false;

        return DoCast(target, spellId) == SPELL_CAST_OK;
    }

    Unit* SelectPlayer(ChampionTargetOptions const& options)
    {
        uint32 const aura = options.WithoutAura ? sSpellMgr->GetSpellIdForDifficulty(options.WithoutAura, me) : 0;
        return SelectTarget(SelectTargetMethod::Random, 0, [this, &options, aura](Unit const* target)
        {
            if (target->GetTypeId() != TYPEID_PLAYER)
                return false;

            if (!me->IsWithinCombatRange(target, options.Range))
                return false;

            if (options.ExceptVictim && target == me->GetVictim())
                return false;

            if (aura && target->HasAura(aura))
                return false;

            if (options.Casting && !target->HasUnitState(UNIT_STATE_CASTING))
                return false;

            return me->IsWithinLOSInMap(target);
        });
    }

    Creature* SelectAlly(ChampionAllyOptions const& options)
    {
        uint32 const aura = options.WithoutAura ? sSpellMgr->GetSpellIdForDifficulty(options.WithoutAura, me) : 0;
        std::vector<Creature*> allies;
        for (uint32 type = DATA_CHAMPION; !_instance->GetGuidData(type).IsEmpty(); ++type)
        {
            Creature* ally = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(type));
            if (!ally)
                continue;

            if (!ally->IsAlive())
                continue;

            if (ally->IsTotem())
                continue;

            if (!me->IsWithinDistInMap(ally, options.Range))
                continue;

            if (aura && ally->HasAura(aura))
                continue;

            if (options.DispelMask)
            {
                DispelChargesList dispelList;
                ally->GetDispellableAuraList(me, options.DispelMask, dispelList);
                if (dispelList.empty())
                    continue;
            }

            if (options.MechanicMask && !ally->HasAuraWithMechanic(options.MechanicMask))
                continue;

            if (options.Healer && !ally->AI()->GetData(DATA_IS_HEALER))
                continue;

            if (options.MinStacks && !IsFocused(ally, options.MinStacks))
                continue;

            if (options.HealthBelowPct && !ally->HealthBelowPct(options.HealthBelowPct))
                continue;

            if (!me->IsWithinLOSInMap(ally))
                continue;

            allies.push_back(ally);
        }
        return allies.empty() ? nullptr : Trinity::Containers::SelectRandomContainerElement(allies);
    }

    uint32 GetEnemiesInRange(float range) const
    {
        uint32 count = 0;
        for (ThreatReference const* ref : me->GetThreatManager().GetUnsortedThreatList())
            if (ref->GetVictim()->GetTypeId() == TYPEID_PLAYER && me->IsWithinCombatRange(ref->GetVictim(), range))
                ++count;
        return count;
    }

    bool IsHeroic25() const
    {
        return IsHeroic() && Is25ManRaid();
    }

    bool IsFocused(Unit const* unit, uint32 stacks) const
    {
        return unit->GetAuraCount(SPELL_BEING_ATTACKED_STACK) >= (Is25ManRaid() ? std::min<uint32>(stacks * 5 / 2, sSpellMgr->AssertSpellInfo(SPELL_BEING_ATTACKED_STACK)->StackAmount) : stacks);
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;

private:
    uint32 _evaluateThreatSpell;
    EnumFlag<ChampionFlags> const _flags;
    TimePoint _globalCooldown;
};

struct npc_toc_championAI : public npc_toc_combatantAI
{
    npc_toc_championAI(Creature* creature, uint32 evaluateThreatSpell, ChampionFlags flags) : npc_toc_combatantAI(creature, evaluateThreatSpell, flags) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        npc_toc_combatantAI::JustAppeared();
        DoCastSelf(SPELL_TARGETING_MARKER_PROC, true);
        if (uint32 mana = me->GetCreateMana())
        {
            PlayerClassLevelInfo classInfo;
            sObjectMgr->GetPlayerClassLevelInfo(me->GetClass(), me->GetLevel(), &classInfo);
            me->SetCreateMana(classInfo.basemana);
            me->SetStatFlatModifier(UNIT_MOD_MANA, BASE_VALUE, float(mana) - float(classInfo.basemana));
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_toc_combatantAI::JustEngagedWith(who);
        if (IsHeroic())
        {
            _scheduler.Schedule(1s, 3s, [this](TaskContext context)
            {
                if (!me->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_CONFUSED | UNIT_STATE_FLEEING) || me->HasAura(SPELL_ICE_BLOCK))
                {
                    context.Repeat(1s, 3s);
                    return;
                }

                if (DoCastSelf(SPELL_PVP_TRINKET) == SPELL_CAST_OK)
                    context.Repeat(2min);
                else
                    context.Repeat(1s, 3s);
            });
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (why == EVADE_REASON_NO_HOSTILES)
        {
            DoZoneInCombat();
            Unit const* target = me->GetThreatManager().GetCurrentVictim();
            if (target && me->CanCreatureAttack(target))
                return;
        }

        _instance->SetBossState(DATA_FACTION_CRUSADERS, FAIL);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == DATA_JUMP_TARGET)
            _jumpTargetGUID = guid;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CHAMPION_LEAP)
            return;

        Creature* jumpTarget = ObjectAccessor::GetCreature(*me, _jumpTargetGUID);
        Creature* controller = _instance->GetCreature(DATA_FACTION_CRUSADERS);
        if (jumpTarget && controller)
        {
            me->SetHomePosition(jumpTarget->GetPositionX(), jumpTarget->GetPositionY(), jumpTarget->GetPositionZ(), jumpTarget->GetAbsoluteAngle(controller));
            DoCast(jumpTarget, SPELL_LEAP, true);
        }

        DoAddEvent(3s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
            PrepareForCombat();
            return true;
        }));
        DoAddEvent(5s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->SetImmuneToPC(false);
            me->SetReactState(REACT_DEFENSIVE);
            return true;
        }));
    }

protected:
    virtual void PrepareForCombat() { }

    void SummonPet(uint32 spellId)
    {
        me->CastSpell(me, spellId, CastSpellExtraArgs(TRIGGERED_FULL_MASK).SetOriginalCaster(_jumpTargetGUID));
    }

private:
    ObjectGuid _jumpTargetGUID;
};

struct npc_toc_healer_championAI : public npc_toc_championAI
{
    npc_toc_healer_championAI(Creature* creature) : npc_toc_championAI(creature, SPELL_HEALER_EVALUATE_THREAT, CHAMPION_FLAG_HEALER) { }

    void JustEngagedWith(Unit* who) override
    {
        npc_toc_championAI::JustEngagedWith(who);
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            Unit* ally = me->DoFindLowestHPFriendlyInRange({ .Range = 100.0f, .ExcludedEntries = TotemEntries, .MaxHealthPct = 99.0f });
            if (ally && ally != me && ally->GetGUID() != _followedAllyGUID)
            {
                _followedAllyGUID = ally->GetGUID();
                me->GetMotionMaster()->MoveChase(ally, 20.0f, false);
            }
            context.Repeat(2s);
        });
    }

protected:
    Unit* SelectHurtAlly()
    {
        return me->DoFindLowestHPFriendlyInRange({ .Range = IsHeroic() ? 60.0f : 40.0f, .ExcludedEntries = TotemEntries, .MaxHealthPct = 99.0f });
    }

    Unit* SelectHurtAllyWithoutAura(uint32 spellId)
    {
        Unit* ally = SelectHurtAlly();
        return ally && !ally->HasAura(sSpellMgr->GetSpellIdForDifficulty(spellId, me)) ? ally : nullptr;
    }

private:
    ObjectGuid _followedAllyGUID;
};

struct npc_toc_champion_petAI : public npc_toc_combatantAI
{
    npc_toc_champion_petAI(Creature* creature) : npc_toc_combatantAI(creature, SPELL_MELEE_EVALUATE_THREAT, CHAMPION_FLAG_MELEE_ATTACK) { }

    void JustAppeared() override
    {
        me->SetFaction(me->GetCreatureTemplate()->faction);
        npc_toc_combatantAI::JustAppeared();
        me->SetReactState(REACT_DEFENSIVE);
        me->SetImmuneToPC(true);
        DoAddEvent(2s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->SetImmuneToPC(false);
            return true;
        }));
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};

struct npc_toc_druid : public npc_toc_healer_championAI
{
    npc_toc_druid(Creature* creature) : npc_toc_healer_championAI(creature) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 5s, 20s, [this]
        {
            if (!SelectAlly({ .Range = 35.0f, .MinStacks = 95, .HealthBelowPct = 20 }))
                return false;

            return DoCastSelf(SPELL_TRANQUILITY) == SPELL_CAST_OK;
        });
        ScheduleAbility(1s, 5s, 1min, 1min, [this]
        {
            if (!IsFocused(me, 34) || !HealthBelowPct(50))
                return false;

            return DoCastSelf(SPELL_BARKSKIN) == SPELL_CAST_OK;
        });
        ScheduleAbility(1s, 8s, 62s, 80s, [this]
        {
            if (!me->HasAura(SPELL_BEING_ATTACKED_STACK))
                return false;

            return DoCastSelf(SPELL_NATURE_GRASP) == SPELL_CAST_OK;
        });
        ScheduleAbility(0s, 10s, 5s, 25s, [this]
        {
            return TryCast(SelectAlly({ .Range = 30.0f, .WithoutAura = SPELL_THORNS }), SPELL_THORNS);
        });
        ScheduleAbility(7s, 16s, 2s, 15s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_LIFEBLOOM);
        });
        ScheduleAbility(1s, 16s, 3s, 14s, [this]
        {
            return TryCast(SelectHurtAllyWithoutAura(SPELL_REJUVENATION), SPELL_REJUVENATION);
        });
        ScheduleAbility(5s, 22s, 2s, 14s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_NOURISH);
        });
        ScheduleAbility(12s, 19s, 2s, 14s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_REGROWTH);
        });
    }
};

struct npc_toc_shaman : public npc_toc_healer_championAI
{
    npc_toc_shaman(Creature* creature) : npc_toc_healer_championAI(creature) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(16s, 25s, 10min, 10min, [this]
        {
            uint32 const hasteSpell = _instance->GetData(DATA_TEAM) == ALLIANCE ? SPELL_BLOODLUST : SPELL_HEROISM;
            if (me->HasAura(hasteSpell))
                return true;

            return DoCastSelf(hasteSpell) == SPELL_CAST_OK;
        });
        ScheduleAbility(0s, 2s, 38s, 50s, [this]
        {
            return DoCastSelf(SPELL_GROUNDING_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(7s, 10s, 46s, 100s, [this]
        {
            return DoCastSelf(SPELL_WINDFURY_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(14s, 21s, 60s, 105s, [this]
        {
            return DoCastSelf(SPELL_HEALING_STREAM_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(21s, 27s, 31s, 40s, [this]
        {
            return DoCastSelf(SPELL_SEARING_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(27s, 40s, 60s, 105s, [this]
        {
            return DoCastSelf(Is25ManRaid() ? SPELL_TREMOR_TOTEM : SPELL_STRENGTH_OF_EARTH_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(6s, 11s, 13s, 26s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 25.0f, .Casting = true }), SPELL_EARTH_SHOCK);
        });
        ScheduleAbility(17s, 47s, 73s, 100s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 20.0f, .ExceptVictim = true }), SPELL_HEX);
        });
        ScheduleAbility(9s, 19s, 8s, 25s, [this]
        {
            return TryCast(SelectAlly({ .Range = 40.0f, .WithoutAura = SPELL_EARTH_SHIELD, .MinStacks = 3 }), SPELL_EARTH_SHIELD);
        });
        ScheduleAbility(12s, 23s, 2s, 10s, [this]
        {
            return TryCast(SelectAlly({ .Range = 40.0f, .DispelMask = (1 << DISPEL_POISON) | (1 << DISPEL_DISEASE) | (1 << DISPEL_CURSE) }), SPELL_CLEANSE_SPIRIT);
        });
        ScheduleAbility(10s, 18s, 6s, 16s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_RIPTIDE);
        });
        ScheduleAbility(0s, 6s, 1s, 4s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_LESSER_HEALING_WAVE);
        });
    }
};

struct npc_toc_paladin : public npc_toc_healer_championAI
{
    npc_toc_paladin(Creature* creature) : npc_toc_healer_championAI(creature) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 5min, 5min, [this]
        {
            if (!HealthBelowPct(20) || me->HasAura(SPELL_FORBEARANCE))
                return false;

            return DoCastSelf(SPELL_DIVINE_SHIELD) == SPELL_CAST_OK;
        });
        ScheduleAbility(10s, 20s, 5min, 5min, [this]
        {
            return TryCast(SelectAlly({ .Range = 30.0f, .WithoutAura = SPELL_FORBEARANCE, .Healer = true, .MinStacks = 44, .HealthBelowPct = 25 }), SPELL_HAND_OF_PROTECTION);
        });
        ScheduleAbility(3s, 24s, 40s, 46s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 15.0f, .ExceptVictim = true }), SPELL_HAMMER_OF_JUSTICE);
        });
        ScheduleAbility(11s, 17s, IsHeroic25() ? 15s : 25s, IsHeroic25() ? 40s : 50s, [this]
        {
            return TryCast(SelectAlly({ .Range = 30.0f, .MechanicMask = (1 << MECHANIC_ROOT) | (1 << MECHANIC_SNARE) }), SPELL_HAND_OF_FREEDOM);
        });
        ScheduleAbility(0s, 25s, 2s, 14s, [this]
        {
            return TryCast(SelectAlly({ .Range = 40.0f, .DispelMask = (1 << DISPEL_POISON) | (1 << DISPEL_DISEASE) | (1 << DISPEL_MAGIC) }), SPELL_CLEANSE);
        });
        ScheduleAbility(14s, 42s, 6s, 20s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_HOLY_SHOCK);
        });
        ScheduleAbility(10s, 36s, 3s, 12s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_FLASH_OF_LIGHT);
        });
        ScheduleAbility(0s, 6s, 2s, 6s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_HOLY_LIGHT);
        });
    }
};

struct npc_toc_priest : public npc_toc_healer_championAI
{
    npc_toc_priest(Creature* creature) : npc_toc_healer_championAI(creature) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(15s, 30s, 31s, 52s, [this]
        {
            if (GetEnemiesInRange(8.0f) < 2)
                return false;

            return DoCastSelf(SPELL_PSYCHIC_SCREAM) == SPELL_CAST_OK;
        });
        ScheduleAbility(15s, 30s, 15s, 30s, [this]
        {
            return TryCast(SelectTarget(SelectTargetMethod::Random, 0, PowerUsersSelector(me, POWER_MANA, 30.0f, true)), SPELL_MANA_BURN);
        });
        ScheduleAbility(10s, 20s, 3s, 20s, [this]
        {
            return TryCast(SelectAlly({ .Range = 40.0f, .DispelMask = 1 << DISPEL_MAGIC }), SPELL_DISPEL_MAGIC);
        });
        ScheduleAbility(5s, 10s, 15s, 25s, [this]
        {
            std::unordered_set<uint32> excludedEntries = TotemEntries;
            excludedEntries.insert(me->GetEntry());
            Unit* ally = me->DoFindLowestHPFriendlyInRange({ .Range = 40.0f, .IncludeSelf = false, .ExcludedEntries = excludedEntries, .MaxHealthPct = 99.0f });
            if (!ally || ally->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_POWER_WORD_SHIELD, me)))
                return false;

            return TryCast(ally, SPELL_POWER_WORD_SHIELD);
        });
        ScheduleAbility(8s, 15s, 12s, 18s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_PENANCE);
        });
        ScheduleAbility(3s, 10s, 3s, 8s, [this]
        {
            return TryCast(SelectHurtAllyWithoutAura(SPELL_RENEW), SPELL_RENEW);
        });
        ScheduleAbility(0s, 6s, 2s, 5s, [this]
        {
            return TryCast(SelectHurtAlly(), SPELL_FLASH_HEAL);
        });
    }
};

struct npc_toc_shadow_priest : public npc_toc_championAI
{
    npc_toc_shadow_priest(Creature* creature) : npc_toc_championAI(creature, SPELL_NUKER_EVALUATE_THREAT, CHAMPION_FLAG_RANGED) { }

    void PrepareForCombat() override
    {
        DoCastSelf(SPELL_SHADOWFORM, true);
    }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 3min, 3min, [this]
        {
            if (!IsFocused(me, 6))
                return false;

            return DoCastSelf(SPELL_DISPERSION) == SPELL_CAST_OK;
        });
        ScheduleAbility(10s, 24s, 45s, 60s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .Casting = true }), SPELL_SILENCE);
        });
        ScheduleAbility(13s, 57s, 31s, 60s, [this]
        {
            if (GetEnemiesInRange(8.0f) < 2)
                return false;

            return DoCastSelf(SPELL_PSYCHIC_SCREAM) == SPELL_CAST_OK;
        });
        ScheduleAbility(11s, 29s, 122s, 138s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .ExceptVictim = true }), SPELL_PSYCHIC_HORROR);
        });
        ScheduleAbility(0s, 21s, 3s, 30s, [this]
        {
            return TryCast(SelectAlly({ .Range = 40.0f, .DispelMask = 1 << DISPEL_MAGIC }), SPELL_DISPEL_MAGIC);
        });
        ScheduleAbility(0s, 6s, 6s, 15s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 40.0f, .WithoutAura = SPELL_SHADOW_WORD_PAIN }), SPELL_SHADOW_WORD_PAIN);
        });
        ScheduleAbility(2s, 6s, 2s, 12s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_VAMPIRIC_TOUCH }), SPELL_VAMPIRIC_TOUCH);
        });
        ScheduleAbility(10s, 18s, 18s, 90s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_MIND_BLAST);
        });
        ScheduleAbility(0s, 3s, 1s, 4s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_MIND_FLAY);
        });
    }
};

struct npc_toc_warlock : public npc_toc_championAI
{
    npc_toc_warlock(Creature* creature) : npc_toc_championAI(creature, SPELL_NUKER_EVALUATE_THREAT, CHAMPION_FLAG_RANGED) { }

    void PrepareForCombat() override
    {
        SummonPet(SPELL_SUMMON_FELHUNTER);
    }

    void ScheduleAbilities() override
    {
        ScheduleAbility(14s, 28s, 9s, 35s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 20.0f, .ExceptVictim = true }), SPELL_FEAR);
        });
        ScheduleAbility(15s, 60s, 30s, 100s, [this]
        {
            if (GetEnemiesInRange(10.0f) < 3)
                return false;

            return DoCastSelf(SPELL_HELLFIRE) == SPELL_CAST_OK;
        });
        ScheduleAbility(1s, 9s, 2s, 10s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_CURSE_OF_AGONY }), SPELL_CURSE_OF_AGONY);
        });
        ScheduleAbility(0s, 6s, 2s, 15s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_CORRUPTION }), SPELL_CORRUPTION);
        });
        ScheduleAbility(4s, 36s, 2s, 15s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_CURSE_OF_EXHAUSTION }), SPELL_CURSE_OF_EXHAUSTION);
        });
        ScheduleAbility(0s, 41s, 17s, 35s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_UNSTABLE_AFFLICTION }), SPELL_UNSTABLE_AFFLICTION);
        });
        ScheduleAbility(10s, 30s, 5s, 40s, [this]
        {
            if (SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_CORRUPTION }))
                return false;

            return TryCast(me->GetVictim(), SPELL_SEARING_PAIN);
        });
        ScheduleAbility(20s, 40s, 3s, 15s, [this]
        {
            if (SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_CORRUPTION }))
                return false;

            return TryCast(me->GetVictim(), SPELL_SHADOW_BOLT);
        });
    }
};

struct npc_toc_mage : public npc_toc_championAI
{
    npc_toc_mage(Creature* creature) : npc_toc_championAI(creature, SPELL_NUKER_EVALUATE_THREAT, CHAMPION_FLAG_RANGED) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 5min, 5min, [this]
        {
            if (!IsFocused(me, 34) || !HealthBelowPct(30))
                return false;

            return DoCastSelf(SPELL_ICE_BLOCK) == SPELL_CAST_OK;
        });
        ScheduleAbility(10s, 20s, 24s, 40s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .Casting = true }), SPELL_COUNTERSPELL);
        });
        ScheduleAbility(5s, 15s, 15s, 30s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .ExceptVictim = true }), SPELL_POLYMORPH);
        });
        ScheduleAbility(5s, 20s, 25s, 40s, [this]
        {
            if (GetEnemiesInRange(10.0f) < 2)
                return false;

            return DoCastSelf(SPELL_FROST_NOVA) == SPELL_CAST_OK;
        });
        ScheduleAbility(8s, 20s, 15s, 30s, [this]
        {
            if (!GetEnemiesInRange(8.0f))
                return false;

            return DoCastSelf(SPELL_BLINK) == SPELL_CAST_OK;
        });
        ScheduleAbility(5s, 15s, 6s, 12s, [this]
        {
            if (GetEnemiesInRange(10.0f) < 3)
                return false;

            return DoCastSelf(SPELL_ARCANE_EXPLOSION) == SPELL_CAST_OK;
        });
        ScheduleAbility(1s, 5s, 4s, 8s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f }), SPELL_ARCANE_BARRAGE);
        });
        ScheduleAbility(3s, 5s, 5s, 12s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_ARCANE_BLAST);
        });
        ScheduleAbility(0s, 3s, 1s, 4s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_FROSTBOLT);
        });
    }
};

struct npc_toc_hunter : public npc_toc_championAI
{
    npc_toc_hunter(Creature* creature) : npc_toc_championAI(creature, SPELL_HUNTER_EVALUATE_THREAT, CHAMPION_FLAG_RANGED | CHAMPION_FLAG_MELEE_ATTACK) { }

    void PrepareForCombat() override
    {
        SummonPet(SPELL_CALL_PET);
    }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 90s, 90s, [this]
        {
            if (!IsFocused(me, 34) || !HealthBelowPct(50))
                return false;

            return DoCastSelf(SPELL_DETERRENCE) == SPELL_CAST_OK;
        });
        ScheduleAbility(3s, 25s, 30s, 36s, [this]
        {
            if (!GetEnemiesInRange(10.0f))
                return false;

            return DoCastSelf(SPELL_DISENGAGE) == SPELL_CAST_OK;
        });
        ScheduleAbility(3s, 8s, 30s, 36s, [this]
        {
            if (!GetEnemiesInRange(10.0f))
                return false;

            return DoCastSelf(SPELL_FROST_TRAP) == SPELL_CAST_OK;
        });
        ScheduleAbility(8s, 11s, 60s, 71s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 35.0f, .ExceptVictim = true }), SPELL_WYVERN_STING);
        });
        ScheduleAbility(1s, 7s, 6s, 16s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 5.0f }), SPELL_WING_CLIP);
        });
        ScheduleAbility(0s, 5s, 6s, 9s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 35.0f }), SPELL_EXPLOSIVE_SHOT);
        });
        ScheduleAbility(10s, 15s, 10s, 20s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 35.0f }), SPELL_AIMED_SHOT);
        });
        ScheduleAbility(3s, 12s, 5s, 14s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_STEADY_SHOT);
        });
        ScheduleAbility(0s, 1s, 3s, 9s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_SHOOT);
        });
    }
};

struct npc_toc_boomkin : public npc_toc_championAI
{
    npc_toc_boomkin(Creature* creature) : npc_toc_championAI(creature, SPELL_NUKER_EVALUATE_THREAT, CHAMPION_FLAG_RANGED) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 1min, 1min, [this]
        {
            if (!IsFocused(me, 34) || !HealthBelowPct(50))
                return false;

            return DoCastSelf(SPELL_BARKSKIN) == SPELL_CAST_OK;
        });
        ScheduleAbility(28s, 32s, 3min, 182s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_FORCE_OF_NATURE);
        });
        ScheduleAbility(12s, 26s, 7s, 16s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 20.0f, .ExceptVictim = true }), SPELL_CYCLONE);
        });
        ScheduleAbility(12s, 27s, 12s, 35s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .ExceptVictim = true }), SPELL_ENTANGLING_ROOTS);
        });
        ScheduleAbility(0s, 4s, 2s, 10s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_INSECT_SWARM }), SPELL_INSECT_SWARM);
        });
        ScheduleAbility(0s, 6s, 5s, 12s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_MOONFIRE }), SPELL_MOONFIRE);
        });
        ScheduleAbility(8s, 17s, 2s, 12s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_FAERIE_FIRE }), SPELL_FAERIE_FIRE);
        });
        ScheduleAbility(0s, 10s, 8s, 30s, [this]
        {
            if (SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_INSECT_SWARM }))
                return false;

            return TryCast(me->GetVictim(), SPELL_STARFIRE);
        });
        ScheduleAbility(20s, 40s, 2s, 15s, [this]
        {
            if (SelectPlayer({ .Range = 30.0f, .WithoutAura = SPELL_INSECT_SWARM }))
                return false;

            return TryCast(me->GetVictim(), SPELL_WRATH);
        });
    }
};

struct npc_toc_warrior : public npc_toc_championAI
{
    npc_toc_warrior(Creature* creature) : npc_toc_championAI(creature, SPELL_MELEE_EVALUATE_THREAT, CHAMPION_FLAG_MELEE_ATTACK)
    {
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING) && !me->HasAura(SPELL_BLADESTORM);
        });
    }

    void ScheduleAbilities() override
    {
        ScheduleAbility(0s, 1s, IsHeroic25() ? 10s : 15s, IsHeroic25() ? 17s : 22s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_CHARGE);
        });
        ScheduleAbility(6s, 10s, 90s, 98s, [this]
        {
            return DoCastSelf(SPELL_BLADESTORM) == SPELL_CAST_OK;
        });
        ScheduleAbility(1s, 5s, 5min, 5min, [this]
        {
            if (!IsFocused(me, 42))
                return false;

            return DoCastSelf(SPELL_RETALIATION) == SPELL_CAST_OK;
        });
        ScheduleAbility(15s, 50s, 120s, 124s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 8.0f }), SPELL_INTIMIDATING_SHOUT);
        });
        ScheduleAbility(20s, 40s, 5min, 5min, [this]
        {
            return TryCast(SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* target)
            {
                return target->GetTypeId() == TYPEID_PLAYER && target->HasAuraWithMechanic(1 << MECHANIC_IMMUNE_SHIELD) && me->IsWithinCombatRange(target, 30.0f);
            }), SPELL_SHATTERING_THROW);
        });
        ScheduleAbility(1s, 3s, 62s, 76s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 5.0f }), SPELL_DISARM);
        });
        ScheduleAbility(5s, 23s, 6s, 16s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_MORTAL_STRIKE);
        });
        ScheduleAbility(1s, 7s, 6s, 14s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_OVERPOWER);
        });
        ScheduleAbility(1s, 6s, 2s, 8s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_SUNDER_ARMOR);
        });
    }
};

struct npc_toc_dk : public npc_toc_championAI
{
    npc_toc_dk(Creature* creature) : npc_toc_championAI(creature, SPELL_MELEE_EVALUATE_THREAT, CHAMPION_FLAG_MELEE_ATTACK) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 1min, 1min, [this]
        {
            if (!IsFocused(me, 34))
                return false;

            return DoCastSelf(SPELL_ICEBOUND_FORTITUDE) == SPELL_CAST_OK;
        });
        ScheduleAbility(10s, 11s, IsHeroic25() ? 20s : 35s, IsHeroic25() ? 26s : 41s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .ExceptVictim = true }), SPELL_DEATH_GRIP);
        });
        ScheduleAbility(5s, 11s, 122s, 132s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .Casting = true }), SPELL_STRANGULATE);
        });
        ScheduleAbility(5s, 7s, 8s, 16s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 25.0f, .ExceptVictim = true }), SPELL_CHAINS_OF_ICE);
        });
        ScheduleAbility(0s, 1s, 5s, 9s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f }), SPELL_DEATH_COIL);
        });
        ScheduleAbility(2s, 6s, 8s, 11s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 20.0f }), SPELL_ICY_TOUCH);
        });
        ScheduleAbility(7s, 22s, 6s, 9s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_FROST_STRIKE);
        });
    }
};

struct npc_toc_rogue : public npc_toc_championAI
{
    npc_toc_rogue(Creature* creature) : npc_toc_championAI(creature, SPELL_MELEE_EVALUATE_THREAT, CHAMPION_FLAG_MELEE_ATTACK) { }

    void JustAppeared() override
    {
        npc_toc_championAI::JustAppeared();
        me->SetPowerType(POWER_ENERGY);
        me->SetFullPower(POWER_ENERGY);
        DoCastSelf(SPELL_WOUND_POISON, true);
    }

    void ScheduleAbilities() override
    {
        ScheduleAbility(5s, 10s, 90s, 91s, [this]
        {
            if (!IsFocused(me, 34))
                return false;

            return DoCastSelf(SPELL_CLOAK_OF_SHADOWS) == SPELL_CAST_OK;
        });
        ScheduleAbility(4s, 8s, 120s, 126s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 20.0f, .ExceptVictim = true }), SPELL_BLIND);
        });
        ScheduleAbility(3s, 6s, IsHeroic25() ? 20s : 30s, IsHeroic25() ? 23s : 33s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_SHADOWSTEP);
        });
        ScheduleAbility(0s, 2s, 120s, 122s, [this]
        {
            if (!GetEnemiesInRange(5.0f))
                return false;

            return DoCastSelf(SPELL_BLADE_FLURRY) == SPELL_CAST_OK;
        });
        ScheduleAbility(5s, 10s, 2s, 3s, [this]
        {
            if (GetEnemiesInRange(10.0f) < (Is25ManRaid() ? 7u : 4u))
                return false;

            return DoCastSelf(SPELL_FAN_OF_KNIVES) == SPELL_CAST_OK;
        });
        ScheduleAbility(8s, 12s, 10s, 20s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_EVISCERATE);
        });
        ScheduleAbility(1s, 7s, 2s, 6s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_HEMORRHAGE);
        });
    }
};

struct npc_toc_enh_shaman : public npc_toc_championAI
{
    npc_toc_enh_shaman(Creature* creature) : npc_toc_championAI(creature, SPELL_MELEE_EVALUATE_THREAT, CHAMPION_FLAG_MELEE_ATTACK) { }

    void JustAppeared() override
    {
        npc_toc_championAI::JustAppeared();
        DoCastSelf(SPELL_WINDFURY_WEAPON, true);
        DoCastSelf(SPELL_FLAMETONGUE_WEAPON, true);
        DoCastSelf(SPELL_MAELSTROM_WEAPON, true);
    }

    void ScheduleAbilities() override
    {
        ScheduleAbility(16s, 25s, 10min, 10min, [this]
        {
            uint32 const hasteSpell = _instance->GetData(DATA_TEAM) == ALLIANCE ? SPELL_BLOODLUST : SPELL_HEROISM;
            if (me->HasAura(hasteSpell))
                return true;

            return DoCastSelf(hasteSpell) == SPELL_CAST_OK;
        });
        ScheduleAbility(0s, 2s, 38s, 50s, [this]
        {
            return DoCastSelf(SPELL_GROUNDING_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(7s, 10s, 46s, 100s, [this]
        {
            return DoCastSelf(SPELL_WINDFURY_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(14s, 21s, 31s, 40s, [this]
        {
            return DoCastSelf(SPELL_SEARING_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(21s, 30s, 60s, 105s, [this]
        {
            return DoCastSelf(SPELL_STRENGTH_OF_EARTH_TOTEM) == SPELL_CAST_OK;
        });
        ScheduleAbility(6s, 11s, 13s, 26s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 25.0f, .Casting = true }), SPELL_EARTH_SHOCK);
        });
        ScheduleAbility(2s, 5s, 8s, 11s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_STORMSTRIKE);
        });
        ScheduleAbility(3s, 6s, 6s, 10s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_LAVA_LASH);
        });
        ScheduleAbility(5s, 10s, 5s, 10s, [this]
        {
            if (me->GetAuraCount(SPELL_MAELSTROM_WEAPON_STACK) < 5)
                return false;

            if (!TryCast(SelectPlayer({ .Range = 40.0f }), SPELL_LIGHTNING_BOLT))
                return false;

            me->RemoveAurasDueToSpell(SPELL_MAELSTROM_WEAPON_STACK);
            return true;
        });
    }
};

struct npc_toc_retro_paladin : public npc_toc_championAI
{
    npc_toc_retro_paladin(Creature* creature) : npc_toc_championAI(creature, SPELL_MELEE_EVALUATE_THREAT, CHAMPION_FLAG_MELEE_ATTACK) { }

    void JustAppeared() override
    {
        npc_toc_championAI::JustAppeared();
        DoCastSelf(SPELL_SEAL_OF_COMMAND, true);
    }

    void ScheduleAbilities() override
    {
        ScheduleAbility(1s, 5s, 5min, 5min, [this]
        {
            if (!IsFocused(me, 80) || !HealthBelowPct(50) || me->HasAura(SPELL_FORBEARANCE))
                return false;

            return DoCastSelf(SPELL_DIVINE_SHIELD) == SPELL_CAST_OK;
        });
        ScheduleAbility(17s, 21s, 5min, 5min, [this]
        {
            return TryCast(SelectAlly({ .Range = 30.0f, .WithoutAura = SPELL_FORBEARANCE, .Healer = true, .MinStacks = 44, .HealthBelowPct = 25 }), SPELL_HAND_OF_PROTECTION);
        });
        ScheduleAbility(7s, 10s, 3min, 3min, [this]
        {
            return DoCastSelf(SPELL_AVENGING_WRATH) == SPELL_CAST_OK;
        });
        ScheduleAbility(15s, 17s, 40s, 45s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_HAMMER_OF_JUSTICE_RETRIBUTION);
        });
        ScheduleAbility(7s, 22s, 61s, 65s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 20.0f, .ExceptVictim = true }), SPELL_REPENTANCE);
        });
        ScheduleAbility(0s, 1s, 8s, 11s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 20.0f }), SPELL_JUDGEMENT_OF_COMMAND);
        });
        ScheduleAbility(10s, 34s, 10s, 13s, [this]
        {
            if (!GetEnemiesInRange(8.0f))
                return false;

            return DoCastSelf(SPELL_DIVINE_STORM) == SPELL_CAST_OK;
        });
        ScheduleAbility(3s, 12s, 6s, 9s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_CRUSADER_STRIKE);
        });
    }
};

struct npc_toc_pet_warlock : public npc_toc_champion_petAI
{
    npc_toc_pet_warlock(Creature* creature) : npc_toc_champion_petAI(creature) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(3s, 5s, 24s, 31s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f, .Casting = true }), SPELL_SPELL_LOCK);
        });
        ScheduleAbility(0s, 1s, 8s, 10s, [this]
        {
            return TryCast(SelectPlayer({ .Range = 30.0f }), SPELL_DEVOUR_MAGIC);
        });
    }
};

struct npc_toc_pet_hunter : public npc_toc_champion_petAI
{
    npc_toc_pet_hunter(Creature* creature) : npc_toc_champion_petAI(creature) { }

    void ScheduleAbilities() override
    {
        ScheduleAbility(0s, 1s, 2s, 8s, [this]
        {
            return TryCast(me->GetVictim(), SPELL_CLAW);
        });
    }
};

// 65480 - Analyze Raid Composition
class EG_spell_faction_champion_analyze_raid_composition : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_analyze_raid_composition);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HIGH_ARMOR_TARGET, SPELL_MEDIUM_ARMOR_TARGET, SPELL_LOW_ARMOR_TARGET });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        uint32 spellId = SPELL_LOW_ARMOR_TARGET;
        switch (GetHitUnit()->GetClass())
        {
            case CLASS_WARRIOR:
            case CLASS_PALADIN:
            case CLASS_DEATH_KNIGHT:
                spellId = SPELL_HIGH_ARMOR_TARGET;
                break;
            case CLASS_HUNTER:
            case CLASS_ROGUE:
            case CLASS_SHAMAN:
            case CLASS_DRUID:
                spellId = SPELL_MEDIUM_ARMOR_TARGET;
                break;
            default:
                break;
        }

        GetCaster()->CastSpell(GetHitUnit(), spellId, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_faction_champion_analyze_raid_composition::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 65776 - Nuker Evaluate Threat
// 66202 - Hunter Evaluate Threat
class EG_spell_faction_champion_evaluate_threat : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_evaluate_threat);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        ThreatManager& threatManager = GetCaster()->GetThreatManager();
        if (!threatManager.IsThreatenedBy(target, true))
            return;

        float threat = frand(690000.0f, 1610000.0f);
        if (target->HasAura(SPELL_TARGETING_MARKER))
            threat *= 1.35f;
        if (target->HasAura(SPELL_HIGH_ARMOR_TARGET))
            threat *= 1.1f;

        threatManager.ResetThreat(target);
        threatManager.AddThreat(target, threat, nullptr, true, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_faction_champion_evaluate_threat::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 65789 - Melee Evaluate Threat
class EG_spell_faction_champion_melee_evaluate_threat : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_melee_evaluate_threat);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        ThreatManager& threatManager = GetCaster()->GetThreatManager();
        if (!threatManager.IsThreatenedBy(target, true))
            return;

        float threat = frand(500000.0f, 1800000.0f) * 15.0f / (15.0f + GetCaster()->GetDistance(target));
        if (target->HasAura(SPELL_TARGETING_MARKER))
            threat *= 1.35f;
        if (target->HasAura(SPELL_HIGH_ARMOR_TARGET))
            threat *= 0.875f;

        threatManager.ResetThreat(target);
        threatManager.AddThreat(target, threat, nullptr, true, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_faction_champion_melee_evaluate_threat::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66156 - Healer Evaluate Threat
class EG_spell_faction_champion_healer_evaluate_threat : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_healer_evaluate_threat);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        ThreatManager& threatManager = GetCaster()->GetThreatManager();
        if (threatManager.IsThreatenedBy(GetHitUnit(), true))
            threatManager.ResetThreat(GetHitUnit());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_faction_champion_healer_evaluate_threat::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 65924 - Overpower
class EG_spell_faction_champion_overpower : public AuraScript
{
    PrepareAuraScript(EG_spell_faction_champion_overpower);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_UNRELENTING_ASSAULT });
    }

    void HandleApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        if (GetTarget()->HasUnitState(UNIT_STATE_CASTING))
            GetTarget()->CastSpell(GetTarget(), SPELL_UNRELENTING_ASSAULT, CastSpellExtraArgs(aurEff).SetOriginalCaster(GetCasterGUID()));
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(EG_spell_faction_champion_overpower::HandleApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 65940 - Shattering Throw
class EG_spell_faction_champion_shattering_throw : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_shattering_throw);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SHATTERING_THROW_DISPEL });
    }

    void HandleCast()
    {
        GetCaster()->CastSpell(GetExplTargetUnit(), SPELL_SHATTERING_THROW_DISPEL, true);
    }

    void Register() override
    {
        OnCast += SpellCastFn(EG_spell_faction_champion_shattering_throw::HandleCast);
    }
};

// 66010 - Divine Shield
class EG_spell_faction_champion_divine_shield : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_divine_shield);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DIVINE_SHIELD_EXCLUDE_AURA, SPELL_AVENGING_WRATH_MARKER, SPELL_FORBEARANCE });
    }

    void HandleAfterCast()
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DIVINE_SHIELD_EXCLUDE_AURA, true);
        GetCaster()->CastSpell(GetCaster(), SPELL_AVENGING_WRATH_MARKER, true);
        GetCaster()->CastSpell(GetCaster(), SPELL_FORBEARANCE, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(EG_spell_faction_champion_divine_shield::HandleAfterCast);
    }
};

// 66011 - Avenging Wrath
class EG_spell_faction_champion_avenging_wrath : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_avenging_wrath);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DIVINE_SHIELD_EXCLUDE_AURA, SPELL_AVENGING_WRATH_MARKER });
    }

    void HandleAfterCast()
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DIVINE_SHIELD_EXCLUDE_AURA, true);
        GetCaster()->CastSpell(GetCaster(), SPELL_AVENGING_WRATH_MARKER, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(EG_spell_faction_champion_avenging_wrath::HandleAfterCast);
    }
};

// 65544 - Dispersion
class EG_spell_faction_champion_dispersion : public AuraScript
{
    PrepareAuraScript(EG_spell_faction_champion_dispersion);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DISPERSION_MANA, SPELL_DISPERSION_IMMUNITY });
    }

    void HandleApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_DISPERSION_MANA, aurEff);
        GetTarget()->CastSpell(GetTarget(), SPELL_DISPERSION_IMMUNITY, aurEff);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DISPERSION_MANA);
        GetTarget()->RemoveAurasDueToSpell(SPELL_DISPERSION_IMMUNITY);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(EG_spell_faction_champion_dispersion::HandleApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_faction_champion_dispersion::HandleRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 65871 - Deterrence
class EG_spell_faction_champion_deterrence : public AuraScript
{
    PrepareAuraScript(EG_spell_faction_champion_deterrence);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SELF_ROOT_FOREVER });
    }

    void HandleApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_SELF_ROOT_FOREVER, aurEff);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_SELF_ROOT_FOREVER);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(EG_spell_faction_champion_deterrence::HandleApply, EFFECT_0, SPELL_AURA_MOD_PARRY_PERCENT, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_faction_champion_deterrence::HandleRemove, EFFECT_0, SPELL_AURA_MOD_PARRY_PERCENT, AURA_EFFECT_HANDLE_REAL);
    }
};

// 65869 - Disengage
class EG_spell_faction_champion_disengage : public SpellScript
{
    PrepareSpellScript(EG_spell_faction_champion_disengage);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DISENGAGE_LEAP });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DISENGAGE_LEAP, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_faction_champion_disengage::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 65877 - Wyvern Sting
class EG_spell_faction_champion_wyvern_sting : public AuraScript
{
    PrepareAuraScript(EG_spell_faction_champion_wyvern_sting);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WYVERN_STING_DAMAGE });
    }

    void HandleRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (caster && GetTarget()->IsAlive())
            caster->CastSpell(GetTarget(), SPELL_WYVERN_STING_DAMAGE, aurEff);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_faction_champion_wyvern_sting::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 65932 - Retaliation
class EG_spell_faction_champion_retaliation : public AuraScript
{
    PrepareAuraScript(EG_spell_faction_champion_retaliation);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_RETALIATION_STRIKE });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        return GetTarget()->isInFront(eventInfo.GetActor(), float(M_PI)) && !GetTarget()->HasUnitState(UNIT_STATE_STUNNED);
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(eventInfo.GetActor(), SPELL_RETALIATION_STRIKE, aurEff);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(EG_spell_faction_champion_retaliation::CheckProc);
        OnEffectProc += AuraEffectProcFn(EG_spell_faction_champion_retaliation::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 66063 - Earth Shield
class EG_spell_faction_champion_earth_shield : public AuraScript
{
    PrepareAuraScript(EG_spell_faction_champion_earth_shield);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_EARTH_SHIELD_HEAL });
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), SPELL_EARTH_SHIELD_HEAL, aurEff);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(EG_spell_faction_champion_earth_shield::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 65812, 68154, 68155, 68156 - Unstable Affliction
class spell_faction_champion_warl_unstable_affliction : public AuraScript
{
    PrepareAuraScript(spell_faction_champion_warl_unstable_affliction);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_UNSTABLE_AFFLICTION_DISPEL });
    }

    void HandleDispel(DispelInfo* dispelInfo)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(dispelInfo->GetDispeller(), SPELL_UNSTABLE_AFFLICTION_DISPEL, GetEffect(EFFECT_0));
    }

    void Register() override
    {
        AfterDispel += AuraDispelFn(spell_faction_champion_warl_unstable_affliction::HandleDispel);
    }
};

// 66017, 68753, 68754, 68755 - Death Grip
class spell_faction_champion_death_grip : public SpellScript
{
    PrepareSpellScript(spell_faction_champion_death_grip);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_DEATH_GRIP_PULL });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_DEATH_GRIP_PULL, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_faction_champion_death_grip::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_faction_champions()
{
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_druid);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_shaman);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_paladin);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_priest);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_shadow_priest);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_mage);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_warlock);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_hunter);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_boomkin);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_warrior);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_dk);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_rogue);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_enh_shaman);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_retro_paladin);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_pet_warlock);
    RegisterTrialOfTheCrusaderCreatureAI(npc_toc_pet_hunter);

    RegisterSpellScript(EG_spell_faction_champion_analyze_raid_composition);
    RegisterSpellScript(EG_spell_faction_champion_evaluate_threat);
    RegisterSpellScript(EG_spell_faction_champion_melee_evaluate_threat);
    RegisterSpellScript(EG_spell_faction_champion_healer_evaluate_threat);
    RegisterSpellScript(EG_spell_faction_champion_overpower);
    RegisterSpellScript(EG_spell_faction_champion_shattering_throw);
    RegisterSpellScript(EG_spell_faction_champion_divine_shield);
    RegisterSpellScript(EG_spell_faction_champion_avenging_wrath);
    RegisterSpellScript(EG_spell_faction_champion_dispersion);
    RegisterSpellScript(EG_spell_faction_champion_deterrence);
    RegisterSpellScript(EG_spell_faction_champion_disengage);
    RegisterSpellScript(EG_spell_faction_champion_wyvern_sting);
    RegisterSpellScript(EG_spell_faction_champion_retaliation);
    RegisterSpellScript(EG_spell_faction_champion_earth_shield);
    RegisterSpellScript(spell_faction_champion_warl_unstable_affliction);
    RegisterSpellScript(spell_faction_champion_death_grip);
}
