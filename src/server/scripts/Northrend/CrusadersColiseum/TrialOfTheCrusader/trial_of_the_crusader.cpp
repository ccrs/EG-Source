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
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include <array>

enum TrialOfTheCrusaderEventMisc
{
    SPELL_WILFRED_PORTAL = 68424,

    SPLINE_CHAIN_INITIAL_MOVEMENT = 1,

    POINT_INITIAL_MOVEMENT = 1,

    MENU_NORTHREND_BEASTS = 10600,
    MENU_JARAXXUS = 10610,
    MENU_FACTION_CHAMPIONS = 10687,
    MENU_VALKYR = 10688,
    MENU_LICH_KING = 10693,
    GOSSIP_OPTION_RETRY = 1
};

static Position const ColiseumHolePosition(563.771f, 139.972f, 397.0f, 0.0f);

struct CorpseTeleportInfo
{
    uint32 Entry;
    Position Destination;
};

static std::array<CorpseTeleportInfo, 4> const CorpseTeleportDestinations =
{
    {
        { NPC_ICEHOWL, { 600.08f, 106.46f, 146.43f } },
        { NPC_JARAXXUS, { 611.09f, 137.38f, 140.42f } },
        { NPC_FJOLA_LIGHTBANE, { 631.939f, 136.504f, 142.554f } },
        { NPC_EYDIS_DARKBANE, { 621.875f, 160.193f, 142.177f } }
    }
};

struct npc_barrett_toc : public ScriptedAI
{
    npc_barrett_toc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        switch (menuId)
        {
            case MENU_NORTHREND_BEASTS:
            case MENU_JARAXXUS:
            case MENU_FACTION_CHAMPIONS:
            case MENU_VALKYR:
            case MENU_LICH_KING:
                break;
            default:
                return false;
        }

        CloseGossipMenuFor(player);
        if (!me->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP))
            return true;

        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        _instance->SetData(DATA_ANNOUNCER_GOSSIP, gossipListId == GOSSIP_OPTION_RETRY);
        me->GetMotionMaster()->MoveAlongSplineChain(POINT_INITIAL_MOVEMENT, SPLINE_CHAIN_INITIAL_MOVEMENT, false);
        return true;
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == SPLINE_CHAIN_MOTION_TYPE && pointId == POINT_INITIAL_MOVEMENT)
            me->DespawnOrUnsummon();
    }

private:
    InstanceScript* _instance;
};

struct boss_lich_king_toc : public ScriptedAI
{
    boss_lich_king_toc(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoAddEvent(1s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->GetMotionMaster()->MoveAlongSplineChain(POINT_INITIAL_MOVEMENT, SPLINE_CHAIN_INITIAL_MOVEMENT, true);
            return true;
        }));
    }
};

struct npc_open_portal_target_toc : public ScriptedAI
{
    npc_open_portal_target_toc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_OPEN_PORTAL)
        {
            _scheduler.Schedule(2s, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_WILFRED_PORTAL);
                me->DespawnOrUnsummon(9s);
            });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

struct npc_fizzlebang_toc : public ScriptedAI
{
    npc_fizzlebang_toc(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCorpseDelay(16, true);
        DoAddEvent(1s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->GetMotionMaster()->MoveAlongSplineChain(POINT_INITIAL_MOVEMENT, SPLINE_CHAIN_INITIAL_MOVEMENT, true);
            return true;
        }));
    }
};

class at_trial_of_the_crusader_entrance : public AreaTriggerScript
{
    public:
        at_trial_of_the_crusader_entrance() : AreaTriggerScript("at_trial_of_the_crusader_entrance") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            InstanceScript const* instance = player->GetInstanceScript();
            if (instance && instance->GetBossState(DATA_LICH_KING) == DONE)
                player->NearTeleportTo(ColiseumHolePosition);
            return true;
        }
};

// 69016 - Corpse Teleport
class spell_lich_king_teleport_corpse : public SpellScript
{
    PrepareSpellScript(spell_lich_king_teleport_corpse);

    void HandleTeleport(SpellEffIndex /*effIndex*/)
    {
        for (CorpseTeleportInfo const& info : CorpseTeleportDestinations)
            if (info.Entry == GetHitUnit()->GetEntry())
                GetHitUnit()->NearTeleportTo(info.Destination);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_lich_king_teleport_corpse::HandleTeleport, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_trial_of_the_crusader()
{
    RegisterTrialOfTheCrusaderCreatureAI(npc_barrett_toc);
    RegisterTrialOfTheCrusaderCreatureAI(boss_lich_king_toc);
    RegisterTrialOfTheCrusaderCreatureAI(npc_open_portal_target_toc);
    RegisterTrialOfTheCrusaderCreatureAI(npc_fizzlebang_toc);
    new at_trial_of_the_crusader_entrance();
    RegisterSpellScript(spell_lich_king_teleport_corpse);
}
