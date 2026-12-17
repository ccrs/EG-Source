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

#include "obsidian_sanctum.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include <algorithm>

enum SartharionMisc
{
    SAY_SARTHARION_AGGRO = 0,
    SAY_SARTHARION_SOFT_ENRAGE,
    SAY_SARTHARION_BURN,
    SAY_SARTHARION_CALL_SHADRON,
    SAY_SARTHARION_CALL_TENEBRON,
    SAY_SARTHARION_CALL_VESPERON,
    SAY_SARTHARION_DEATH,
    SAY_SARTHARION_CYCLONE,
    SAY_SARTHARION_SLAY,
    EMOTE_LAVA_CHURN,
    SAY_SARTHARION_TSUNAMI,

    SPELL_BERSERK = 61632,
    SPELL_CLEAVE = 56909,
    SPELL_FLAME_BREATH = 56908,
    SPELL_TAIL_LASH = 56910,
    SPELL_WILL_OF_SARTHARION = 61254,
    SPELL_PYROBUFFET = 56916,
    SPELL_PYROBUFFET_ENRAGE = 58907,
    SPELL_FLAME_TSUNAMI_VISUAL = 57494,
    SPELL_FLAME_TSUNAMI_LEAP = 60241,

    SUMMON_GROUP_TSUNAMI_WEST_CENTRES = 1,
    SUMMON_GROUP_TSUNAMI_WEST_SIDES = 2,
    SUMMON_GROUP_TSUNAMI_EAST_CENTRES = 3,
    SUMMON_GROUP_TSUNAMI_EAST_SIDES = 4,

    GROUP_DRAKE_CALLS = 1
};

struct boss_sartharion : public BossAI
{
    boss_sartharion(Creature* creature) : BossAI(creature, DATA_SARTHARION)
    {
        Initialize();
    }

    void Initialize()
    {
        _drakesForced = false;
        _isBerserk = false;
        _isSoftEnraged = false;
        _fetchedDrakes.clear();
        _calledDrakes.clear();
    }

    void Reset() override
    {
        _Reset();
        Initialize();
    }

    void JustAppeared() override
    {
        BossAI::JustAppeared();

        std::vector<uint32> drakes;
        if (instance->GetBossState(DATA_TENEBRON) != DONE)
            drakes.push_back(NPC_TENEBRON);
        if (instance->GetBossState(DATA_SHADRON) != DONE)
            drakes.push_back(NPC_SHADRON);
        if (instance->GetBossState(DATA_VESPERON) != DONE)
            drakes.push_back(NPC_VESPERON);
        instance->ForceRespawnQueuedCreaturesByEntry(drakes);
    }

    void JustEngagedWith(Unit* who) override
    {
        Talk(SAY_SARTHARION_AGGRO);
        BossAI::JustEngagedWith(who);

        FetchDragon(DATA_TENEBRON);
        FetchDragon(DATA_SHADRON);
        FetchDragon(DATA_VESPERON);

        instance->SetData(DATA_ENGAGE_TRASH, 0);

        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_PYROBUFFET, true);
            if (!_fetchedDrakes.empty())
                DoCastSelf(SPELL_WILL_OF_SARTHARION, true);
        })
        .Schedule(16s, 22s, [this](TaskContext context)
        {
            Talk(SAY_SARTHARION_CYCLONE);
            context.Schedule(1s, [this](TaskContext /*context*/)
            {
                instance->SetData(DATA_LAVA_STRIKE, LAVA_STRIKE_SINGLE);
            })
            .Repeat(25s, 26s);
        })
        .Schedule(10s, 15s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CLEAVE);
            context.Repeat(8s, 15s);
        })
        .Schedule(8s, 14s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_FLAME_BREATH);
            context.Repeat(10s, 25s);
        })
        .Schedule(7s, 16s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_TAIL_LASH);
            context.Repeat(12s, 25s);
        })
        .Schedule(26s, 35s, [this](TaskContext context)
        {
            Talk(EMOTE_LAVA_CHURN);
            Talk(SAY_SARTHARION_TSUNAMI);

            bool const west = urand(0, 1) == 1;
            std::list<TempSummon*> centres;
            me->SummonCreatureGroup(west ? SUMMON_GROUP_TSUNAMI_WEST_CENTRES : SUMMON_GROUP_TSUNAMI_EAST_CENTRES, &centres);
            for (TempSummon* centre : centres)
                centre->CastSpell(centre, SPELL_FLAME_TSUNAMI_VISUAL, true);
            me->SummonCreatureGroup(west ? SUMMON_GROUP_TSUNAMI_WEST_SIDES : SUMMON_GROUP_TSUNAMI_EAST_SIDES);

            context.Repeat(28s, 34s);
        })
        .Schedule(15min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_PYROBUFFET_ENRAGE, true);
        });

        if (IsFetched(DATA_TENEBRON))
        {
            scheduler.Schedule(20s, GROUP_DRAKE_CALLS, [this](TaskContext /*context*/)
            {
                CallDragon(DATA_TENEBRON);
            });
        }

        if (IsFetched(DATA_SHADRON))
        {
            scheduler.Schedule(65s, GROUP_DRAKE_CALLS, [this](TaskContext /*context*/)
            {
                CallDragon(DATA_SHADRON);
            });
        }

        if (IsFetched(DATA_VESPERON))
        {
            scheduler.Schedule(120s, GROUP_DRAKE_CALLS, [this](TaskContext /*context*/)
            {
                CallDragon(DATA_VESPERON);
            });
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!me->IsInWorld())
            return;

        if (me->IsEngaged())
            DoCastAOE(SPELL_TWILIGHT_SHIFT_REMOVAL_ALL, true);

        for (uint32 dataId : _fetchedDrakes)
            if (Creature* drake = instance->GetCreature(dataId))
                drake->AI()->DoAction(ACTION_ENCOUNTER_RESET);

        instance->SetData(DATA_DESPAWN_ENCOUNTER_ADDS, 0);
        _DespawnAtEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_SARTHARION_DEATH);
        DoCastAOE(SPELL_TWILIGHT_SHIFT_REMOVAL_ALL, true);

        uint32 const realmOwner = instance->GetData(DATA_REALM_OWNER);
        if (IsFetched(realmOwner))
            instance->SetData(DATA_REALM_CLOSE_REQUEST, realmOwner);

        for (uint32 dataId : _fetchedDrakes)
        {
            Creature* drake = instance->GetCreature(dataId);
            bool const alive = drake && drake->IsAlive();
            if (alive)
                instance->UpdateEncounterStateForKilledCreature(drake->GetEntry(), me);
            instance->SetBossState(dataId, DONE);
            if (alive)
                drake->DespawnOrUnsummon(0s, 7_days);
        }

        instance->SetData(DATA_DESPAWN_ENCOUNTER_ADDS, 0);
        _JustDied();
    }

    void JustSummoned(Creature* summon) override
    {
        if (me->IsEngaged())
            DoZoneInCombat(summon);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SARTHARION_SLAY);
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_TWILIGHT_ACHIEVEMENTS)
            return uint32(_fetchedDrakes.size());

        return 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!_drakesForced && !HealthAbovePct(35))
        {
            _drakesForced = true;
            scheduler.CancelGroup(GROUP_DRAKE_CALLS);
            for (uint32 dataId : _fetchedDrakes)
                CallDragon(dataId);
        }

        if (!_isBerserk && me->GetHealthPct() < 25.0f)
        {
            _isBerserk = true;
            scheduler.Schedule(0s, [this](TaskContext context)
            {
                DoCastSelf(SPELL_BERSERK, true);
                context.Repeat(1s, 3s);
            });
        }

        if (!_isSoftEnraged && me->GetHealthPct() < 12.5f)
        {
            _isSoftEnraged = true;
            Talk(SAY_SARTHARION_SOFT_ENRAGE);
            instance->SetData(DATA_LAVA_STRIKE, LAVA_STRIKE_ALL);
        }

        scheduler.Update(diff, [this]
        {
            DoMeleeAttackIfReady();
        });
    }

private:
    void FetchDragon(uint32 dataId)
    {
        Creature* drake = instance->GetCreature(dataId);
        if (!drake || !drake->IsAlive() || drake->IsEngaged() || instance->GetBossState(dataId) == DONE)
            return;

        _fetchedDrakes.push_back(dataId);
        if (me->HasLootMode(LOOT_MODE_HARD_MODE_2))
            me->AddLootMode(LOOT_MODE_HARD_MODE_3);
        else if (me->HasLootMode(LOOT_MODE_HARD_MODE_1))
            me->AddLootMode(LOOT_MODE_HARD_MODE_2);
        else
            me->AddLootMode(LOOT_MODE_HARD_MODE_1);
        drake->AI()->DoAction(ACTION_JOIN_ENCOUNTER);
    }

    void CallDragon(uint32 dataId)
    {
        Creature* drake = instance->GetCreature(dataId);
        if (!drake || !drake->IsAlive() || std::find(_calledDrakes.begin(), _calledDrakes.end(), dataId) != _calledDrakes.end())
            return;

        _calledDrakes.push_back(dataId);
        drake->AI()->DoAction(ACTION_CALL_DRAKE);

        switch (dataId)
        {
            case DATA_TENEBRON:
                Talk(SAY_SARTHARION_CALL_TENEBRON);
                break;
            case DATA_SHADRON:
                Talk(SAY_SARTHARION_CALL_SHADRON);
                break;
            case DATA_VESPERON:
                Talk(SAY_SARTHARION_CALL_VESPERON);
                break;
            default:
                break;
        }
    }

    bool IsFetched(uint32 dataId) const
    {
        return std::find(_fetchedDrakes.begin(), _fetchedDrakes.end(), dataId) != _fetchedDrakes.end();
    }

    bool _drakesForced;
    bool _isBerserk;
    bool _isSoftEnraged;
    std::vector<uint32> _fetchedDrakes;
    std::vector<uint32> _calledDrakes;
};

// 61254 - Will of Sartharion
// 61632 - Berserk
class EG_spell_sartharion_fetched_drakes : public SpellScript
{
    PrepareSpellScript(EG_spell_sartharion_fetched_drakes);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return !target->ToCreature()->AI()->GetData(DATA_ENCOUNTER_ROLE);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_sartharion_fetched_drakes::FilterTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 57557 - Pyrobuffet
class EG_spell_sartharion_pyrobuffet : public SpellScript
{
    PrepareSpellScript(EG_spell_sartharion_pyrobuffet);

    void HandleTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        if (Creature* caster = GetCaster()->ToCreature())
            caster->AI()->Talk(SAY_SARTHARION_BURN);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_sartharion_pyrobuffet::HandleTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 57578 - Lava Strike
class EG_spell_sartharion_lava_strike_selector : public SpellScript
{
    PrepareSpellScript(EG_spell_sartharion_lava_strike_selector);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ uint32(spellInfo->GetEffect(EFFECT_0).CalcValue()) });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_sartharion_lava_strike_selector::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 57571 - Lava Strike
class EG_spell_sartharion_lava_strike : public SpellScript
{
    PrepareSpellScript(EG_spell_sartharion_lava_strike);

    void HandleLavaBlaze(SpellEffIndex effIndex)
    {
        if (!roll_chance_i(GetCaster()->GetMap()->Is25ManRaid() ? 19 : 36))
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(EG_spell_sartharion_lava_strike::HandleLavaBlaze, EFFECT_1, SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

// 57491 - Flame Tsunami
class EG_spell_sartharion_flame_tsunami : public SpellScript
{
    PrepareSpellScript(EG_spell_sartharion_flame_tsunami);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FLAME_TSUNAMI_LEAP });
    }

    void HandleLeap(SpellEffIndex /*effIndex*/)
    {
        if (GetHitUnit()->HasAura(SPELL_FLAME_TSUNAMI_LEAP, GetCaster()->GetGUID()))
            return;

        GetCaster()->CastSpell(GetHitUnit(), SPELL_FLAME_TSUNAMI_LEAP, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_sartharion_flame_tsunami::HandleLeap, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 60241 - Flame Tsunami
class EG_spell_sartharion_flame_tsunami_leap : public SpellScript
{
    PrepareSpellScript(EG_spell_sartharion_flame_tsunami_leap);

    void HandleLeapBack(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetHitUnit()->KnockbackFrom(GetCaster()->GetPositionX(), GetCaster()->GetPositionY(), GetEffectInfo().MiscValue / 10.0f, GetEffectValue() / 10.0f);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_sartharion_flame_tsunami_leap::HandleLeapBack, EFFECT_0, SPELL_EFFECT_LEAP_BACK);
    }
};

// 57591 - Lava Strike
class EG_spell_lava_strike : public SpellScript
{
    PrepareSpellScript(EG_spell_lava_strike);

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        if (InstanceScript* instance = GetHitUnit()->GetInstanceScript())
            instance->SetGuidData(DATA_GONNA_GO_WHEN_THE_VOLCANO_BLOWS, GetHitUnit()->GetGUID());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_lava_strike::HandleEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_boss_sartharion()
{
    RegisterObsidianSanctumCreatureAI(boss_sartharion);
    RegisterSpellScript(EG_spell_sartharion_fetched_drakes);
    RegisterSpellScript(EG_spell_sartharion_pyrobuffet);
    RegisterSpellScript(EG_spell_sartharion_lava_strike_selector);
    RegisterSpellScript(EG_spell_sartharion_lava_strike);
    RegisterSpellScript(EG_spell_lava_strike);
    RegisterSpellScript(EG_spell_sartharion_flame_tsunami);
    RegisterSpellScript(EG_spell_sartharion_flame_tsunami_leap);
}
