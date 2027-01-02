#include "../../include/battle.h"
#include "../../include/config.h"
#include "../../include/constants/ability.h"
#include "../../include/constants/file.h"
#include "../../include/constants/hold_item_effects.h"
#include "../../include/constants/item.h"
#include "../../include/constants/move_effects.h"
#include "../../include/constants/moves.h"
#include "../../include/constants/species.h"
#include "../../include/custom/custom_ai.h"
#include "../../include/debug.h"
#include "../../include/overlay.h"
#include "../../include/pokemon.h"
#include "../../include/q412.h"
#include "../../include/types.h"
#include "../../include/mega.h"


int GetHiddenPowerType(u32 hp_iv, u32 atk_iv, u32 def_iv, u32 spe_iv, u32 spatk_iv, u32 spdef_iv)
{
    int type = (hp_iv & 1) | ((atk_iv & 1) << 1) | ((def_iv & 1) << 2) | ((spe_iv & 1) << 3) | ((spatk_iv & 1) << 4) | ((spdef_iv & 1) << 5);
    type = (type * 15 / 63) + 1;
    if (type >= TYPE_MYSTERY) {
        type++;
    }
    return type;
}

void LONG_CALL FillDamageStructFromPartyMon(void *bw, struct BattleStruct *sp, struct AI_sDamageCalc *monStruct, struct PartyPokemon *pp, int attackerPos UNUSED, int partyPos UNUSED)
{
    monStruct->species = GetMonData(pp, MON_DATA_SPECIES, 0);
    monStruct->hp = GetMonData(pp, MON_DATA_HP, 0);
    monStruct->maxhp = GetMonData(pp, MON_DATA_MAXHP, 0);
    monStruct->percenthp = (monStruct->hp * 100) / monStruct->maxhp;
    monStruct->item = GetMonData(pp, MON_DATA_HELD_ITEM, 0);
    monStruct->item_held_effect = BattleItemDataGet(sp, monStruct->item, 1);
    monStruct->item_power = BattleItemDataGet(sp, monStruct->item, 2);

    monStruct->ability = GetMonData(pp, MON_DATA_ABILITY, 0);
    monStruct->sex = GetMonData(pp, MON_DATA_GENDER, 0);
    monStruct->type1 = GetMonData(pp, MON_DATA_TYPE_1, 0);
    monStruct->type2 = GetMonData(pp, MON_DATA_TYPE_2, 0);
    monStruct->type3 = TYPE_TYPELESS;

    monStruct->condition = GetMonData(pp, MON_DATA_STATUS, 0);
    monStruct->condition2 = 0;
    monStruct->isGrounded = IsPartyPokemonGrounded(sp, pp);
    monStruct->firstTurnOut = TRUE;

    monStruct->speed = GetMonData(pp, MON_DATA_SPEED, 0);
    
    monStruct->attack = GetMonData(pp, MON_DATA_ATTACK, 0);
    monStruct->defense = GetMonData(pp, MON_DATA_DEFENSE, 0);
    monStruct->sp_attack = GetMonData(pp, MON_DATA_SPECIAL_ATTACK, 0);
    monStruct->sp_defense = GetMonData(pp, MON_DATA_SPECIAL_DEFENSE, 0);

    for (int i = 0; i < 8; i++) {
        monStruct->states[i] = 0; // Reset all states to 0
    }

    if (monStruct->ability == ABILITY_DAUNTLESS_SHIELD) {
        monStruct->states[STAT_DEFENSE] = 1;
    } else if (monStruct->ability == ABILITY_INTREPID_SWORD) {
        monStruct->states[STAT_ATTACK] = 1;
    }

    monStruct->level = GetMonData(pp, MON_DATA_LEVEL, 0);
    monStruct->form = GetMonData(pp, MON_DATA_FORM, 0);

    int weight = 1;
    ReadFromNarcMemberByIdPair(&weight, ARC_DEX_LISTS, 1, PokeOtherFormMonsNoGet(monStruct->species, monStruct->form) * sizeof(s32), sizeof(s32));
    monStruct->weight = weight;
    debug_printf("weight: %d, form %d\n", weight, monStruct->form);

    monStruct->hasMoldBreaker = FALSE;
    if (monStruct->ability == ABILITY_MOLD_BREAKER || monStruct->ability == ABILITY_TERAVOLT || monStruct->ability == ABILITY_TURBOBLAZE) {
        monStruct->hasMoldBreaker = TRUE;
    }

    monStruct->effect_of_moves = 0;
    monStruct->flashFireActivated = FALSE;

    u32 hp_iv = GetMonData(pp, MON_DATA_HP_IV, 0);
    u32 atk_iv = GetMonData(pp, MON_DATA_ATK_IV, 0);
    u32 def_iv = GetMonData(pp, MON_DATA_DEF_IV, 0);
    u32 spe_iv = GetMonData(pp, MON_DATA_SPEED_IV, 0);
    u32 spatk_iv = GetMonData(pp, MON_DATA_SPATK_IV, 0);
    u32 spdef_iv = GetMonData(pp, MON_DATA_SPDEF_IV, 0);
    monStruct->hiddenPowerType = GetHiddenPowerType(hp_iv, atk_iv, def_iv, spe_iv, spatk_iv, spdef_iv);

    monStruct->slowStartCount = 0;
    monStruct->furyCutterCount = 0;
    monStruct->metronomeTurns = 0;
    monStruct->lastResortCount = 3; // Last Resort usable for mons in the back
    monStruct->attackerHasMoveFailureLastTurn = 0;
    monStruct->canBelch = 0;
    monStruct->abilityActivated = 0;
    monStruct->knockOffFlag = 0;

    monStruct->paradoxBoostedStat = 0;
    if ((monStruct->ability == ABILITY_PROTOSYNTHESIS && ((sp->field_condition & FIELD_CONDITION_SUN_ALL) || monStruct->item == ITEM_BOOSTER_ENERGY))
        || (monStruct->ability == ABILITY_QUARK_DRIVE && ((sp->terrainOverlay.type == ELECTRIC_TERRAIN && sp->terrainOverlay.numberOfTurnsLeft) || monStruct->item == ITEM_BOOSTER_ENERGY)))
    {
        monStruct->paradoxBoostedStat = BattleAI_GetHighestParadoxStat(monStruct->attack, monStruct->defense, monStruct->sp_attack, monStruct->sp_defense, monStruct->speed);
    }

    monStruct->speed = BattleAI_CalcEffectiveSpeed(bw, sp, monStruct, attackerPos, TRUE);
}

void LONG_CALL FillDamageStructFromBattleMon(struct BattleSystem *bw, struct BattleStruct *sp, struct AI_sDamageCalc *monStruct, int numSlot)
{
    monStruct->species = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_SPECIES, NULL);
    monStruct->hp = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_HP, NULL);
    monStruct->maxhp = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_MAX_HP, NULL);
    monStruct->percenthp = (monStruct->hp * 100) / monStruct->maxhp;
    monStruct->item = GetBattleMonItemIgnoringUnnerve(sp, numSlot);
    monStruct->item_held_effect = BattleItemDataGet(sp, monStruct->item, 1);
    monStruct->item_power = BattleItemDataGet(sp, monStruct->item, 2);
    
    int megaForm = 0;
    BOOL canMega = FALSE; 
    BOOL isPlayer = (numSlot == 0 || (numSlot == 2 && (bw->trainerId[numSlot] == 0)));
    if (!isPlayer && (IS_ITEM_MEGA_STONE(monStruct->item))) {
        
        canMega = CheckMegaData(monStruct->species, monStruct->item, sp->battlemon[numSlot].form_no);
    }
    if (canMega)
    {
        megaForm = GrabMegaTargetForm(monStruct->species, monStruct->item, sp->battlemon[numSlot].form_no); // might crash
        debug_printf("mega form %d\n", megaForm);
    }
    if (megaForm) {
        // we need a copy to not touch the real party mon
        struct PartyPokemon *pp2 = AllocMonZeroed(5);
        PokeCopyPPtoPP(BattleWorkPokemonParamGet(bw, numSlot, sp->sel_mons_no[numSlot]), pp2);
        SetMonData(pp2, MON_DATA_FORM, &megaForm);

        RecalcPartyPokemonStats(pp2);
        ResetPartyPokemonAbility(pp2);
        monStruct->form = megaForm;
        monStruct->ability = GetMonData(pp2, MON_DATA_ABILITY, NULL);

        monStruct->attack = GetMonData(pp2, MON_DATA_ATTACK, NULL);
        monStruct->defense = GetMonData(pp2, MON_DATA_DEFENSE, NULL);
        monStruct->speed = GetMonData(pp2, MON_DATA_SPEED, NULL);
        monStruct->sp_attack = GetMonData(pp2, MON_DATA_SPECIAL_ATTACK, NULL);
        monStruct->sp_defense = GetMonData(pp2, MON_DATA_SPECIAL_DEFENSE, NULL);

        monStruct->type1 = GetMonData(pp2, MON_DATA_TYPE_1, NULL);
        monStruct->type2 = GetMonData(pp2, MON_DATA_TYPE_2, NULL);
        monStruct->type3 = TYPE_TYPELESS;

        sys_FreeMemoryEz(pp2);

        monStruct->abilityActivated = 0;
        monStruct->knockOffFlag = 0;
        monStruct->canBelch = 0;

        int weight = 1;
        ReadFromNarcMemberByIdPair(&weight, ARC_DEX_LISTS, 1, PokeOtherFormMonsNoGet(monStruct->species, monStruct->form) * sizeof(s32), sizeof(s32));
        monStruct->weight = weight;
    } else {
        monStruct->form = sp->battlemon[numSlot].form_no;
        monStruct->ability = GetBattlerAbility(sp, numSlot);

        monStruct->attack = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_ATK, NULL);
        monStruct->defense = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_DEF, NULL);
        monStruct->sp_attack = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_SPATK, NULL);
        monStruct->sp_defense = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_SPDEF, NULL);
        monStruct->speed = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_SPE, NULL);

        if (sp->moveConditionsFlags[numSlot].swappedSpeed) {
            monStruct->speed = sp->moveConditionsFlags[numSlot].swappedSpeed;
        }
        monStruct->type1 = sp->battlemon[numSlot].type1;
        monStruct->type2 = sp->battlemon[numSlot].type2;
        monStruct->type3 = sp->battlemon[numSlot].type3;

        monStruct->abilityActivated = sp->battlemon[numSlot].ability_activated_flag;
        monStruct->knockOffFlag = sp->battlemon[numSlot].moveeffect.knockOffFlag;
        monStruct->canBelch = sp->onceOnlyMoveConditionFlags[SanitizeClientForTeamAccess(bw, numSlot)][sp->sel_mons_no[numSlot]].berryEatenAndCanBelch;

        monStruct->weight = GetPokemonWeight(bw, sp, numSlot, numSlot);
    }

    monStruct->condition = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_MAX_CONDITION, NULL);
    monStruct->condition2 = sp->battlemon[numSlot].condition2;
    monStruct->effect_of_moves = sp->battlemon[numSlot].effect_of_moves;
    monStruct->isGrounded = AI_IsClientGrounded(sp, monStruct, numSlot);
    monStruct->firstTurnOut = BattlerFirstTurnOut(sp, numSlot);

    monStruct->sex = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_SEX, NULL);
    
    
    for (int i = 0; i < 8; i++) {
        monStruct->states[i] = 0; // Reset all states to 0
    }

    monStruct->states[STAT_ATTACK] = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_STATE_ATK, NULL) - 6;
    monStruct->states[STAT_SPECIAL_ATTACK] = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_STATE_SPATK, NULL) - 6;
    monStruct->states[STAT_DEFENSE] = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_STATE_DEF, NULL) - 6;
    monStruct->states[STAT_SPECIAL_DEFENSE] = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_STATE_SPDEF, NULL) - 6;
    monStruct->states[STAT_SPEED] = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_STATE_SPE, NULL) - 6;
    monStruct->states[STAT_ACCURACY] = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_STATE_ACCURACY, NULL) - 6;
    monStruct->states[STAT_EVASION] = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_STATE_EVASIVENESS, NULL) - 6;

#ifdef DEBUG_AI_SCORING
    debug_printf("species %d, Weight: %d, Form %d, States (%d %d %d %d %d)\n", monStruct->species, monStruct->weight, monStruct->form, monStruct->states[STAT_ATTACK], monStruct->states[STAT_DEFENSE], monStruct->states[STAT_SPECIAL_ATTACK], monStruct->states[STAT_SPECIAL_DEFENSE], monStruct->states[STAT_SPEED]);
#endif
    monStruct->level = BattlePokemonParamGet(sp, numSlot, BATTLE_MON_DATA_LEVEL, NULL);

    monStruct->hasMoldBreaker = FALSE;
    if (monStruct->ability == ABILITY_MOLD_BREAKER || monStruct->ability == ABILITY_TERAVOLT || monStruct->ability == ABILITY_TURBOBLAZE) {
        monStruct->hasMoldBreaker = TRUE;
    }

    monStruct->flashFireActivated = sp->battlemon[numSlot].moveeffect.flashFire; //TODO check

    monStruct->hiddenPowerType = GetHiddenPowerType(
        sp->battlemon[numSlot].hp_iv,
        sp->battlemon[numSlot].atk_iv,
        sp->battlemon[numSlot].def_iv,
        sp->battlemon[numSlot].spe_iv,
        sp->battlemon[numSlot].spatk_iv,
        sp->battlemon[numSlot].spdef_iv);

    monStruct->slowStartCount = (sp->total_turn - sp->battlemon[numSlot].moveeffect.slowStartTurns);
    monStruct->furyCutterCount = sp->battlemon[numSlot].moveeffect.furyCutterCount;
    monStruct->metronomeTurns = sp->battlemon[numSlot].moveeffect.metronomeTurns;
    monStruct->lastResortCount = sp->battlemon[numSlot].moveeffect.lastResortCount;
    monStruct->attackerHasMoveFailureLastTurn = sp->moveConditionsFlags[numSlot].moveFailureLastTurn;
   
    monStruct->paradoxBoostedStat = sp->paradoxBoostedStat[numSlot];

    monStruct->speed = BattleAI_CalcEffectiveSpeed(bw, sp, monStruct, numSlot, FALSE);
}

u8 LONG_CALL BattleAI_GetHighestParadoxStat(u8 atk, u8 def, u8 spatk, u8 spdef, u8 speed)
{
    u8 highestId = STAT_ATTACK;
    u16 highestStat = atk;

    if (highestStat < def) {
        highestId = STAT_DEFENSE;
        highestStat = def;
    }
    if (highestStat < spatk) {
        highestId = STAT_SPECIAL_ATTACK;
        highestStat = spatk;
    }
    if (highestStat < spdef) {
        highestId = STAT_SPECIAL_DEFENSE;
        highestStat = spdef;
    }
    if (highestStat < speed) {
        highestId = STAT_SPEED;
        highestStat = speed;
    }
    return highestId;
}

int LONG_CALL BattleAI_GetTypeEffectiveness(void *bw, struct BattleStruct *sp, int moveno, int move_type, u8 attackerSlot, u8 defenderSlot, struct AI_sDamageCalc *attacker, struct AI_sDamageCalc *defender)
{
    int typeTableEntryNo = 0; // Used to cycle through all (non-neutral) type interactions.

    // https://xcancel.com/Sibuna_Switch/status/1827463371383328877#m
    u8 defender_type_1 = GetSanitisedType(defender->type1);
    u8 defender_type_2 = GetSanitisedType(defender->type2);
    u8 defender_type_3 = GetSanitisedType(defender->type3);

    u32 type1Effectiveness = TYPE_MUL_NORMAL;
    u32 type2Effectiveness = TYPE_MUL_NORMAL;
    u32 type3Effectiveness = TYPE_MUL_NORMAL;

    u32 type1Effectiveness_Dual = TYPE_MUL_NORMAL;
    u32 type2Effectiveness_Dual = TYPE_MUL_NORMAL;
    u32 type3Effectiveness_Dual = TYPE_MUL_NORMAL;

    BOOL hasPranksterPriority = HasMovePranksterPriority(bw, attackerSlot, moveno, attacker->ability, defenderSlot);
    BOOL moveHasPriority = hasPranksterPriority || (sp->moveTbl[moveno].priority > 0);

    if (hasPranksterPriority && AI_MonHasType(defender, TYPE_DARK)) {
        return TYPE_MUL_NO_EFFECT;
    }

    if (IsMoveBlockedByAbility(bw, sp, defenderSlot, attacker, defender, move_type, moveno, moveHasPriority)) {
        return TYPE_MUL_NO_EFFECT;
    }
    if (IsPowderMove(moveno)
        && (defender->item == ITEM_SAFETY_GOGGLES
            || AI_MonHasType(defender, TYPE_GRASS)
            || (defender->ability == ABILITY_OVERCOAT && !attacker->hasMoldBreaker))) {
        return TYPE_MUL_NO_EFFECT;
    }

    // [0]: Attacking type
    // [1]: Defending type
    // [2]: TYPE_MUL
    // TODO: handle Ring Target, Thousand Arrows
    while (TypeEffectivenessTable[typeTableEntryNo][0] != TYPE_ENDTABLE) {
        if (TypeEffectivenessTable[typeTableEntryNo][0] == TYPE_FORESIGHT) {
            if ((defender->condition2 & STATUS2_FORESIGHT)
                || (attacker->ability == ABILITY_SCRAPPY)
                || (attacker->ability == ABILITY_MINDS_EYE)) {
                break;
            } else {
                typeTableEntryNo++;
                continue;
            }
        }

        //TODO: terra
        if (TypeEffectivenessTable[typeTableEntryNo][0] == move_type)
        {
            if (TypeEffectivenessTable[typeTableEntryNo][1] == defender_type_1)
            {
                if (ShouldUseNormalTypeEffCalc(sp, attackerSlot, defenderSlot, typeTableEntryNo)
                    && !StrongWindsShouldWeaken(bw, sp, typeTableEntryNo, defender_type_1))
                {
                    //no ring target
                    type1Effectiveness = UpdateTypeEffectiveness(moveno, defender_type_1, TypeEffectivenessTable[typeTableEntryNo][2]);
                }
            } else if (TypeEffectivenessTable[typeTableEntryNo][1] == defender_type_2) {
                if (ShouldUseNormalTypeEffCalc(sp, attackerSlot, defenderSlot, typeTableEntryNo)
                    && !StrongWindsShouldWeaken(bw, sp, typeTableEntryNo, defender_type_2)) {
                    type2Effectiveness = UpdateTypeEffectiveness(moveno, defender_type_2, TypeEffectivenessTable[typeTableEntryNo][2]);
                }
            } else if (TypeEffectivenessTable[typeTableEntryNo][1] == defender_type_3) {
                if (ShouldUseNormalTypeEffCalc(sp, attackerSlot, defenderSlot, typeTableEntryNo)
                    && !StrongWindsShouldWeaken(bw, sp, typeTableEntryNo, defender_type_3)) {
                    type3Effectiveness = UpdateTypeEffectiveness(moveno, defender_type_3, TypeEffectivenessTable[typeTableEntryNo][2]);
                }
            }
        } else if (moveno == MOVE_FLYING_PRESS && TypeEffectivenessTable[typeTableEntryNo][0] == TYPE_FLYING)
        {
            if (TypeEffectivenessTable[typeTableEntryNo][1] == defender_type_1) {
                if (ShouldUseNormalTypeEffCalc(sp, attackerSlot, defenderSlot, typeTableEntryNo)
                    && !StrongWindsShouldWeaken(bw, sp, typeTableEntryNo, defender_type_1)) {
                    type1Effectiveness_Dual = UpdateTypeEffectiveness(moveno, defender_type_1, TypeEffectivenessTable[typeTableEntryNo][2]);
                }
            } else if (TypeEffectivenessTable[typeTableEntryNo][1] == defender_type_2) {
                if (ShouldUseNormalTypeEffCalc(sp, attackerSlot, defenderSlot, typeTableEntryNo)
                    && !StrongWindsShouldWeaken(bw, sp, typeTableEntryNo, defender_type_2)) {
                    type2Effectiveness_Dual = UpdateTypeEffectiveness(moveno, defender_type_2, TypeEffectivenessTable[typeTableEntryNo][2]);
                }
            } else if (TypeEffectivenessTable[typeTableEntryNo][1] == defender_type_3) {
                if (ShouldUseNormalTypeEffCalc(sp, attackerSlot, defenderSlot, typeTableEntryNo)
                    && !StrongWindsShouldWeaken(bw, sp, typeTableEntryNo, defender_type_3)) {
                    type3Effectiveness_Dual = UpdateTypeEffectiveness(moveno, defender_type_3, TypeEffectivenessTable[typeTableEntryNo][2]);
                }
            }
        }
        typeTableEntryNo++;
    }
  
    int typeMul = type1Effectiveness * type2Effectiveness * type3Effectiveness * (type1Effectiveness_Dual * type2Effectiveness_Dual * type3Effectiveness_Dual);
    switch (typeMul) {
    case EFFECTIVENESS_MULT_TRIPLE_SUPER_EFFECTIVE:
        return TYPE_MUL_TRIPLE_SUPER_EFFECTIVE; // 40
    case EFFECTIVENESS_MULT_DOUBLE_SUPER_EFFECTIVE:
        return TYPE_MUL_DOUBLE_SUPER_EFFECTIVE; // 30
    case EFFECTIVENESS_MULT_SUPER_EFFECTIVE:
        return TYPE_MUL_SUPER_EFFECTIVE; // 20
    case EFFECTIVENESS_MULT_NORMAL:
        return TYPE_MUL_NORMAL; // 10
    case EFFECTIVENESS_MULT_NOT_EFFECTIVE:
        return TYPE_MUL_NOT_EFFECTIVE; // 5
    case EFFECTIVENESS_MULT_DOUBLE_NOT_EFFECTIVE:
        return TYPE_MUL_DOUBLE_NOT_EFFECTIVE; // 4
    case EFFECTIVENESS_MULT_TRIPLE_NOT_EFFECTIVE:
        return TYPE_MUL_TRIPLE_NOT_EFFECTIVE; // 3
    }
    return TYPE_MUL_NO_EFFECT; // 0
}


BOOL IsMoveBoostedBySheerForce(u32 moveno, u32 moveeffect)
{
    BOOL isBoosted = FALSE;
    switch (moveeffect) {
    case MOVE_EFFECT_FLINCH_HIT:
    case MOVE_EFFECT_RAISE_ALL_STATS_HIT:
    case MOVE_EFFECT_BLIZZARD:
    case MOVE_EFFECT_PARALYZE_HIT:
    case MOVE_EFFECT_LOWER_SPEED_HIT:
    case MOVE_EFFECT_RAISE_SP_ATK_HIT:
    case MOVE_EFFECT_CONFUSE_HIT:
    case MOVE_EFFECT_LOWER_DEFENSE_HIT:
    case MOVE_EFFECT_LOWER_SP_DEF_HIT:
    case MOVE_EFFECT_BURN_HIT:
    case MOVE_EFFECT_FLINCH_BURN_HIT:
    case MOVE_EFFECT_RAISE_SPEED_HIT:
    case MOVE_EFFECT_POISON_HIT:
    case MOVE_EFFECT_FREEZE_HIT:
    case MOVE_EFFECT_FLINCH_FREEZE_HIT:
    case MOVE_EFFECT_RAISE_ATTACK_HIT:
    case MOVE_EFFECT_LOWER_ACCURACY_HIT:
    case MOVE_EFFECT_BADLY_POISON_HIT:
    case MOVE_EFFECT_SECRET_POWER:
    case MOVE_EFFECT_LOWER_SP_ATK_HIT:
    case MOVE_EFFECT_THUNDER:
    case MOVE_EFFECT_HURRICANE:
    case MOVE_EFFECT_FLINCH_PARALYZE_HIT:
    case MOVE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE:
    case MOVE_EFFECT_LOWER_SP_DEF_2_HIT:
    case MOVE_EFFECT_LOWER_ATTACK_HIT:
    case MOVE_EFFECT_THAW_AND_BURN_HIT:
    case MOVE_EFFECT_CHATTER:
    case MOVE_EFFECT_FLINCH_MINIMIZE_DOUBLE_HIT:
    case MOVE_EFFECT_RANDOM_PRIMARY_STATUS_HIT:
    case MOVE_EFFECT_PREVENT_HEALING_HIT: // Psychic Noise
    case MOVE_EFFECT_POISON_MULTI_HIT: // twineedle
    case MOVE_EFFECT_HIGH_CRITICAL_BURN_HIT: // blaze kick
    case MOVE_EFFECT_HIGH_CRITICAL_POISON_HIT: // cross poison
    case MOVE_EFFECT_RECOIL_BURN_HIT: // flare blitz
    case MOVE_EFFECT_RECOIL_PARALYZE_HIT:
    case MOVE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY: // fake out
    case MOVE_EFFECT_SLEEP_HIT: // relic song, wicked torque
    case MOVE_EFFECT_POISON_HIT_DOUBLE_POWER_ON_POISONED: // barb barrage
    case MOVE_EFFECT_SLEEP_POISON_PARALYZE_HIT: // dire claw
    case MOVE_EFFECT_THROAT_CHOP:
    case MOVE_EFFECT_SANDSEAR_STORM:
    case MOVE_EFFECT_BLEAKWIND_STORM:
    case MOVE_EFFECT_WILDBOLT_STORM:
    case MOVE_EFFECT_CONFUSE_HIT_CRASH_ON_MISS: // axe kick
    case MOVE_EFFECT_HIT_TWICE_AND_FLINCH: // double iron bash
    case MOVE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH: // sky attack
    case MOVE_EFFECT_RECOVER_HALF_DAMAGE_DEALT_BURN_HIT: // matcha gotcha
    case MOVE_EFFECT_RAISE_DEF_HIT: // steel wing
    case MOVE_EFFECT_REMOVE_HAZARDS_AND_BINDING: // rapid spin
    case MOVE_EFFECT_RAISE_DEF_2_HIT: // diamond storm
    case MOVE_EFFECT_RAISE_EVA_HIT: // zippy zap
    case MOVE_EFFECT_HIGH_CRITICAL_RAISE_SPEED_HIT: // esper wing
    case MOVE_EFFECT_SYRUP_BOMB:
        isBoosted = TRUE;
        break;
    default:
        break;
    }

    switch (moveno) {
    case MOVE_SPARKLING_ARIA:
    case MOVE_SPIRIT_SHACKLE:
    case MOVE_ANCHOR_SHOT:
    case MOVE_CEASELESS_EDGE:
    case MOVE_STONE_AXE:
    case MOVE_GENESIS_SUPERNOVA:
    case MOVE_EERIE_SPELL:
    case MOVE_SALT_CURE:
    case MOVE_SHELL_SIDE_ARM:
    case MOVE_ORDER_UP:
#if SHEER_FORCE_GENERATION < GEN_CHAMPIONS
    case MOVE_ELECTRO_SHOT:
#endif
        isBoosted = TRUE;
        break;
    default:
        break;
    }
    return isBoosted;
}

BOOL LONG_CALL IsMoveUsefulSoundMove(u32 moveno)
{
    switch (moveno)
    {
    case MOVE_ALLURING_VOICE:
    case MOVE_BOOMBURST:
    case MOVE_BUG_BUZZ:
    case MOVE_CHATTER:
    case MOVE_CLANGING_SCALES:
    //case MOVE_CLANGOROUS_SOUL:
    case MOVE_CLANGOROUS_SOULBLAZE:
    //case MOVE_CONFIDE:
    //case MOVE_DISARMING_VOICE:
    //case MOVE_ECHOED_VOICE:
    case MOVE_EERIE_SPELL:
    case MOVE_GRASS_WHISTLE:
    //case MOVE_GROWL:
    //case MOVE_HEAL_BELL:
    //case MOVE_HOWL:
    case MOVE_HYPER_VOICE:
    //case MOVE_METAL_SOUND:
    //case MOVE_NOBLE_ROAR:
    case MOVE_OVERDRIVE:
    //case MOVE_PARTING_SHOT:
    case MOVE_PERISH_SONG:
    case MOVE_PSYCHIC_NOISE:
    case MOVE_RELIC_SONG:
    case MOVE_ROAR:
   //case MOVE_ROUND:
    //case MOVE_SCREECH:
    // MOVE_SHADOW_PANIC:
    case MOVE_SING:
    case MOVE_SNARL:
    case MOVE_SNORE:
    case MOVE_SPARKLING_ARIA:
    // case MOVE_SUPERSONIC:
    case MOVE_TORCH_SONG:
    case MOVE_UPROAR:
        return TRUE;
    default:
        return FALSE;
    }
}

BOOL LONG_CALL IsMoveValidSwitchingMove(u32 moveno)
{
    switch (moveno) {
    case MOVE_FLIP_TURN:
    case MOVE_U_TURN:
    case MOVE_VOLT_SWITCH:
    case MOVE_PARTING_SHOT:
        return TRUE;
    default:
        return FALSE;
    }
}

BOOL LONG_CALL IsMoveForceSwitching(u32 moveno)
{
    switch (moveno) {
    case MOVE_ROAR:
    case MOVE_WHIRLWIND:
    case MOVE_DRAGON_TAIL:
    case MOVE_CIRCLE_THROW:
        return TRUE;
    default:
        return FALSE;
    }
}

BOOL LONG_CALL IsMoveResettingStats(u32 moveno)
{
    return moveno == MOVE_HAZE || moveno == MOVE_CLEAR_SMOG;
}

int LONG_CALL BattleAI_AdjustUnusualMoveDamage(struct AI_sDamageCalc *attacker, struct AI_sDamageCalc *defender, u32 damage, u32 moveEffect, u32 moveno UNUSED, u32 effectiveness)
{
    if (effectiveness == TYPE_MUL_NO_EFFECT) {
        return 0;
    }

    u32 fixedDamageHits = (attacker->ability == ABILITY_PARENTAL_BOND) ? 2 : 1;

    // struct BattleStruct* ctx = bsys->sp;
    switch (moveEffect) {
    case MOVE_EFFECT_COUNTER: // counter
    case MOVE_EFFECT_MIRROR_COAT: // mirror coat
    case MOVE_EFFECT_METAL_BURST: // metal burst, comeuppance
        return 0;
    case MOVE_EFFECT_UP_TO_10_HITS:
        if (attacker->ability == ABILITY_SKILL_LINK) {
            return damage * 10;
        } else if (attacker->item == ITEM_LOADED_DICE) {
            return damage *= 4; // 4-10
        }
        return damage *= 3;
    case MOVE_EFFECT_HIT_THREE_TIMES_ALWAYS_CRITICAL: // surge Strikes
    case MOVE_EFFECT_HIT_THREE_TIMES: // triple dive
        return damage *= 3;
    case MOVE_EFFECT_MULTI_HIT: // 2-5 hit moves
        if (attacker->ability == ABILITY_SKILL_LINK) {
            return damage * 5;
        } else if (attacker->item == ITEM_LOADED_DICE) {
            return damage *= 4; // 4-5
        }
        return damage *= 3;
    case MOVE_EFFECT_LEVEL_DAMAGE_FLAT: // night shade, seismic toss
    case MOVE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL: // psywave
        return attacker->level * fixedDamageHits;
    case MOVE_EFFECT_10_DAMAGE_FLAT: // sonic boom
        return 20;
    case MOVE_EFFECT_40_DAMAGE_FLAT: // dragon rage
        return 40;
    case MOVE_EFFECT_HIT_TWICE_AND_FLINCH: // double Iron bash
    case MOVE_EFFECT_POISON_MULTI_HIT: // twinneedle
    case MOVE_EFFECT_HIT_TWICE: // double hit, dual wingbeat, etc...
        if (moveno == MOVE_DRAGON_DARTS) {
            break;
        }
        return damage *= 2;
    case MOVE_EFFECT_HALVE_HP: // super fang, nature's madness
        if (fixedDamageHits == 2) {
            // second hit halves the hp that is left
            return defender->hp / 2 + (defender->hp - defender->hp / 2) / 2;
        }
        return defender->hp / 2;
    case MOVE_EFFECT_SET_HP_EQUAL_TO_USER: // endeavor
    {
        if (attacker->hp < defender->hp) {
            return defender->hp - attacker->hp;
        } else {
            return 0;
        }
    }
    case MOVE_EFFECT_ONE_HIT_KO: // sheer cold, guillotine, horn drill, fissure
    {
        return defender->hp;
    }
    default:
        break;
    }

    return damage;
}

BOOL LONG_CALL BattleAI_IsKnockOffPoweredUp(struct AI_sDamageCalc *defender)
{
    if (defender->item == ITEM_NONE) {
        return FALSE;
    }
    return CanItemBeRemovedFromSpecies(defender->species, defender->item, defender->form);
}

int LONG_CALL BattleAI_GetDynamicMoveType(struct BattleSystem *bsys, struct BattleStruct *ctx, struct AI_sDamageCalc *attacker, int moveNo)
{
    int type = ctx->moveTbl[moveNo].type;
    u32 weatherAttacker = BattleAI_GetBattlerWeather(bsys, ctx, attacker->ability, attacker->item_held_effect);

    switch (moveNo) {
    case MOVE_NATURAL_GIFT:
        // https://github.com/pret/pokeheartgold/blob/29282f7bb45946dee63475022a8d506092bc3748/src/battle/overlay_12_0224E4FC.c#L4600
        // type = GetNaturalGiftType(ctx, battlerId);
        type = BattleItemDataGet(ctx, attacker->item, ITEM_PARAM_NATURAL_GIFT_TYPE);
        break;
    case MOVE_JUDGMENT:
        switch (attacker->item_held_effect) {
        case HOLD_EFFECT_ARCEUS_FIGHTING:
            type = TYPE_FIGHTING;
            break;
        case HOLD_EFFECT_ARCEUS_FLYING:
            type = TYPE_FLYING;
            break;
        case HOLD_EFFECT_ARCEUS_POISON:
            type = TYPE_POISON;
            break;
        case HOLD_EFFECT_ARCEUS_GROUND:
            type = TYPE_GROUND;
            break;
        case HOLD_EFFECT_ARCEUS_ROCK:
            type = TYPE_ROCK;
            break;
        case HOLD_EFFECT_ARCEUS_BUG:
            type = TYPE_BUG;
            break;
        case HOLD_EFFECT_ARCEUS_GHOST:
            type = TYPE_GHOST;
            break;
        case HOLD_EFFECT_ARCEUS_STEEL:
            type = TYPE_STEEL;
            break;
        case HOLD_EFFECT_ARCEUS_FIRE:
            type = TYPE_FIRE;
            break;
        case HOLD_EFFECT_ARCEUS_WATER:
            type = TYPE_WATER;
            break;
        case HOLD_EFFECT_ARCEUS_GRASS:
            type = TYPE_GRASS;
            break;
        case HOLD_EFFECT_ARCEUS_ELECTRIC:
            type = TYPE_ELECTRIC;
            break;
        case HOLD_EFFECT_ARCEUS_PSYCHIC:
            type = TYPE_PSYCHIC;
            break;
        case HOLD_EFFECT_ARCEUS_ICE:
            type = TYPE_ICE;
            break;
        case HOLD_EFFECT_ARCEUS_DRAGON:
            type = TYPE_DRAGON;
            break;
        case HOLD_EFFECT_ARCEUS_DARK:
            type = TYPE_DARK;
            break;
        case HOLD_EFFECT_ARCEUS_FAIRY:
            type = TYPE_FAIRY;
            break;
        // TODO: handle Blank Plate, Legend Plate, Z-Crystals
        default:
            type = TYPE_NORMAL;
            break;
        }
        break;
    case MOVE_HIDDEN_POWER:
        type = attacker->hiddenPowerType;
        break;
    case MOVE_WEATHER_BALL:
        if (weatherAttacker & FIELD_CONDITION_WEATHER) {
            if (weatherAttacker & FIELD_CONDITION_RAIN_ALL) {
                type = TYPE_WATER;
            }
            if (weatherAttacker & FIELD_CONDITION_SANDSTORM_ALL) {
                type = TYPE_ROCK;
            }
            if (weatherAttacker & FIELD_CONDITION_SUN_ALL) {
                type = TYPE_FIRE;
            }
            if (weatherAttacker & (FIELD_CONDITION_SNOW_ALL|FIELD_CONDITION_HAIL_ALL)) {
                type = TYPE_ICE;
            }
            // BUG: If the weather is foggy, then type doesn't get set properly before being returned
            // BUGFIX
            if (weatherAttacker & FIELD_CONDITION_FOG) {
                type = TYPE_NORMAL;
            }
            if (weatherAttacker & FIELD_CONDITION_SHADOWY_AURA_ALL) {
                type = TYPE_TYPELESS;
            }
        }
        break;
    case MOVE_TECHNO_BLAST:
        switch (attacker->item_held_effect) {
        case HOLD_EFFECT_BURN_DRIVE:
            type = TYPE_FIRE;
            break;
        case HOLD_EFFECT_DOUSE_DRIVE:
            type = TYPE_WATER;
            break;
        case HOLD_EFFECT_SHOCK_DRIVE:
            type = TYPE_ELECTRIC;
            break;
        case HOLD_EFFECT_CHILL_DRIVE:
            type = TYPE_ICE;
            break;
        default:
            type = TYPE_NORMAL;
            break;
        }
        break;
    case MOVE_REVELATION_DANCE:
        // TODO
        break;
    case MOVE_MULTI_ATTACK:
        switch (attacker->item_held_effect) {
        case HOLD_EFFECT_FIGHTING_MEMORY:
            type = TYPE_FIGHTING;
            break;
        case HOLD_EFFECT_FLYING_MEMORY:
            type = TYPE_FLYING;
            break;
        case HOLD_EFFECT_POISON_MEMORY:
            type = TYPE_POISON;
            break;
        case HOLD_EFFECT_GROUND_MEMORY:
            type = TYPE_GROUND;
            break;
        case HOLD_EFFECT_ROCK_MEMORY:
            type = TYPE_ROCK;
            break;
        case HOLD_EFFECT_BUG_MEMORY:
            type = TYPE_BUG;
            break;
        case HOLD_EFFECT_GHOST_MEMORY:
            type = TYPE_GHOST;
            break;
        case HOLD_EFFECT_STEEL_MEMORY:
            type = TYPE_STEEL;
            break;
        case HOLD_EFFECT_FIRE_MEMORY:
            type = TYPE_FIRE;
            break;
        case HOLD_EFFECT_WATER_MEMORY:
            type = TYPE_WATER;
            break;
        case HOLD_EFFECT_GRASS_MEMORY:
            type = TYPE_GRASS;
            break;
        case HOLD_EFFECT_ELECTRIC_MEMORY:
            type = TYPE_ELECTRIC;
            break;
        case HOLD_EFFECT_PSYCHIC_MEMORY:
            type = TYPE_PSYCHIC;
            break;
        case HOLD_EFFECT_ICE_MEMORY:
            type = TYPE_ICE;
            break;
        case HOLD_EFFECT_DRAGON_MEMORY:
            type = TYPE_DRAGON;
            break;
        case HOLD_EFFECT_DARK_MEMORY:
            type = TYPE_DARK;
            break;
        case HOLD_EFFECT_FAIRY_MEMORY:
            type = TYPE_FAIRY;
            break;
        default:
            type = TYPE_NORMAL;
            break;
        }
        break;
    case MOVE_AURA_WHEEL:
        if (attacker->species == SPECIES_MORPEKO) {
            switch (attacker->form) {
            // SPECIES_MORPEKO
            case 0:
                type = TYPE_ELECTRIC;
                break;
            // SPECIES_MORPEKO_HANGRY
            case 1:
                type = TYPE_DARK;
                break;

            default:
                // Aura Wheel can only be successfully used by Morpeko (or a Pokémon that has transformed into Morpeko). This line does not prevent the move from being used!!!
                type = TYPE_TYPELESS;
                break;
            }
        } else {
            // Aura Wheel can only be successfully used by Morpeko (or a Pokémon that has transformed into Morpeko). This line does not prevent the move from being used!!!
            type = TYPE_TYPELESS;
        }
        break;
    case MOVE_TERRAIN_PULSE:
        type = TYPE_NORMAL;
        if (ctx->terrainOverlay.numberOfTurnsLeft > 0 && attacker->isGrounded) {
            switch (ctx->terrainOverlay.type) {
            case GRASSY_TERRAIN:
                type = TYPE_GRASS;
                break;
            case ELECTRIC_TERRAIN:
                type = TYPE_ELECTRIC;
                break;
            case MISTY_TERRAIN:
                type = TYPE_FAIRY;
                break;
            case PSYCHIC_TERRAIN:
                type = TYPE_PSYCHIC;
                break;
            default:
                break;
            }
        }
        break;
    case MOVE_TERA_BLAST:
    case MOVE_TERA_STARSTORM:
        // TODO
        break;
    case MOVE_RAGING_BULL:
        if (attacker->species == SPECIES_TAUROS) {
            switch (attacker->form) {
            // SPECIES_TAUROS_COMBAT
            case 1:
                type = TYPE_FIGHTING;
                break;
            // SPECIES_TAUROS_BLAZE
            case 2:
                type = TYPE_FIRE;
                break;
            // SPECIES_TAUROS_AQUA
            case 3:
                type = TYPE_WATER;
                break;

            default:
                type = TYPE_NORMAL;
                break;
            }
        } else {
            type = TYPE_NORMAL;
        }
        break;
    case MOVE_IVY_CUDGEL:
        if (attacker->species == SPECIES_OGERPON) {
            switch (attacker->form) {
            // SPECIES_OGERPON
            case 0:
                type = TYPE_GRASS;
                break;
            // SPECIES_OGERPON_WELLSPRING_MASK
            case 1:
                type = TYPE_WATER;
                break;
            // SPECIES_OGERPON_HEARTHFLAME_MASK
            case 2:
                type = TYPE_FIRE;
                break;
            // SPECIES_OGERPON_CORNERSTONE_MASK
            case 3:
                type = TYPE_ROCK;
                break;

            default:
                type = TYPE_GRASS;
                break;
            }
        } else {
            type = TYPE_GRASS;
        }
        break;
    default:
        type = TYPE_NORMAL;
        break;
    }

    u32 typeLocal;

    if (attacker->ability == ABILITY_NORMALIZE) {
        typeLocal = TYPE_NORMAL;
    } else if (ctx->moveTbl[moveNo].type == TYPE_NORMAL && MoveIsAffectedByNormalizeVariants(moveNo)) {
        if (attacker->ability == ABILITY_PIXILATE) {
            typeLocal = TYPE_FAIRY;
        } else if (attacker->ability == ABILITY_REFRIGERATE) {
            typeLocal = TYPE_ICE;
        } else if (attacker->ability == ABILITY_AERILATE) {
            typeLocal = TYPE_FLYING;
        } else if (attacker->ability == ABILITY_GALVANIZE) {
            typeLocal = TYPE_ELECTRIC;
        } else if (attacker->ability == ABILITY_DRAGONIZE) {
            typeLocal = TYPE_DRAGON;
        }
        else // needs to be for sure initialized
        {
            typeLocal = TYPE_NORMAL;
        }
    } else if (type) {
        typeLocal = type;
    } else {
        typeLocal = ctx->moveTbl[moveNo].type;
    }

    if (attacker->ability == ABILITY_LIQUID_VOICE && IsMoveSoundBased(moveNo)) {
        typeLocal = TYPE_WATER;
    }
    // Ion Deluge's effect is applied after all type-modifying abilities have activated.
    if (typeLocal == TYPE_NORMAL && (ctx->field_condition & FIELD_CONDITION_ION_DELUGE) == FIELD_CONDITION_ION_DELUGE) {
        typeLocal = TYPE_ELECTRIC;
    }

    return typeLocal;
}

BOOL LONG_CALL CanAttackerOneShotDefender(u32 attackerDamage, u8 split, u32 moveno, struct AI_sDamageCalc *attacker, struct AI_sDamageCalc *defender)
{
    if (attackerDamage < defender->hp) {
        return FALSE;
    }

    if (!attacker->hasMoldBreaker && defender->ability == ABILITY_ICE_FACE && defender->form == 0 && split == SPLIT_PHYSICAL) { // SPECIES_EISCUE
        return FALSE;
    }

    // multi-hit moves break through Sash/Sturdy/Disguise with the later hits
    if (IsMultiHitMove(moveno)) {
        return TRUE;
    }

    if (defender->hp == defender->maxhp
        && (defender->item == ITEM_FOCUS_SASH || (!attacker->hasMoldBreaker && defender->ability == ABILITY_STURDY))) {
        return FALSE;
    }

    // intact Disguise (Mimikyu / Mimikyu-Large) is treated like Sturdy: takes the hit unless Mold Breaker
    if (!attacker->hasMoldBreaker && defender->ability == ABILITY_DISGUISE && defender->species == SPECIES_MIMIKYU
        && (defender->form == 0 || defender->form == 2) && !(defender->condition2 & STATUS2_TRANSFORM)) {
        return FALSE;
    }

    return TRUE;
}

BOOL BattleAI_AttackerHasOnlyIneffectiveMoves(struct BattleStruct *ctx, u32 attacker, int knownMoves, u32 effectiveness[4])
{
    BOOL onlyIneffectiveMoves = TRUE;
    for (int k = 0; k < knownMoves; ++k) {
        u32 attackerMoveno = ctx->battlemon[attacker].move[k];
        struct BattleMove attackerMove = ctx->moveTbl[attackerMoveno];
        if (attackerMove.split != SPLIT_STATUS && attackerMove.power > 0 && ctx->battlemon[attacker].pp[k]) {
            switch (effectiveness[k]) {
            case TYPE_MUL_NORMAL:
            case TYPE_MUL_SUPER_EFFECTIVE:
            case TYPE_MUL_DOUBLE_SUPER_EFFECTIVE:
            case TYPE_MUL_TRIPLE_SUPER_EFFECTIVE:
                onlyIneffectiveMoves = FALSE;
                break;
            default:
                break;
            }
        }
    }
    return onlyIneffectiveMoves;
}

BOOL LONG_CALL IsChoicedMoveConsidedUseless(u32 moveno, u8 split)
{
    BOOL isUseless = FALSE;
    if (split == SPLIT_STATUS) {
        isUseless = TRUE;
    }

    switch (moveno) {
    case MOVE_FAKE_OUT:
    case MOVE_FIRST_IMPRESSION:
        isUseless = TRUE;
        break;
    default:
        break;
    }
    return isUseless;
}


BOOL LONG_CALL IsBattleMonSlowerThanOpposition(struct BattleStruct *ctx, struct AIContext *ai, struct AI_sDamageCalc *attacker)
{
    BOOL isTrickRoom = (ctx->field_condition & FIELD_CONDITION_TRICK_ROOM) != 0;
    BOOL isSlower = FALSE;
    if (isTrickRoom ? (attacker->speed > ai->defenderMon.speed) : (attacker->speed < ai->defenderMon.speed)) {
        isSlower = TRUE;
    }
    if (ai->isDoubleBattle && (isTrickRoom ? (attacker->speed > ai->defenderAllySpeed) : (attacker->speed < ai->defenderAllySpeed))) {
        isSlower = TRUE;
    }
    return isSlower;
}

BOOL LONG_CALL IsPartyPokemonGrounded(struct BattleStruct *sp, struct PartyPokemon *pp)
{
    u16 item = GetMonData(pp, MON_DATA_HELD_ITEM, 0);

    u8 holdeffect = BattleItemDataGet(sp, item, 1);

    if ((GetMonData(pp, MON_DATA_ABILITY, 0) != ABILITY_LEVITATE && GetMonData(pp, MON_DATA_ABILITY, 0) != ABILITY_EELEVATE && holdeffect != HOLD_EFFECT_UNGROUND_DESTROYED_ON_HIT // not holding Air Balloon
            && !(GetMonData(pp, MON_DATA_TYPE_1, 0) == TYPE_FLYING) && !(GetMonData(pp, MON_DATA_TYPE_2, 0) == TYPE_FLYING))
        || (holdeffect == HOLD_EFFECT_SPEED_DOWN_GROUNDED // holding Iron Ball
            || (sp->field_condition & FIELD_CONDITION_GRAVITY))) {
        return TRUE;
    }

    return FALSE;
}

u32 LONG_CALL BattleAI_GetWeather(struct BattleSystem *bsys, struct BattleStruct *ctx, int ability)
{
    if (ability == ABILITY_MEGA_SOL) {
        return FIELD_CONDITION_SUN;
    }

    if (CheckSideAbility(bsys, ctx, CHECK_ABILITY_ALL_HP, 0, ABILITY_CLOUD_NINE) || CheckSideAbility(bsys, ctx, CHECK_ABILITY_ALL_HP, 0, ABILITY_AIR_LOCK)) {
        return FIELD_CONDITION_NONE;
    }

    return ctx->field_condition & FIELD_CONDITION_WEATHER;
}

u32 LONG_CALL BattleAI_GetBattlerWeather(struct BattleSystem *bsys, struct BattleStruct *ctx, int ability, int itemHeldEffect)
{
    u32 weather = BattleAI_GetWeather(bsys, ctx, ability);

    if (ability != ABILITY_MEGA_SOL && itemHeldEffect == HOLD_EFFECT_UNAFFECTED_BY_RAIN_OR_SUN) {
        weather &= ~(FIELD_CONDITION_SUN_ALL | FIELD_CONDITION_RAIN_ALL);
    }

    return weather;
}


BOOL LONG_CALL HasMovePranksterPriority(struct BattleSystem *bsys, u8 attacker, u32 attackerMove, u32 attackerAbility, u8 defender)
{
    struct BattleStruct *ctx = bsys->sp;
    struct BattleMove attackerMoveStruct = ctx->moveTbl[attackerMove];

    if (attackerAbility == ABILITY_PRANKSTER
        && attackerMoveStruct.split == SPLIT_STATUS
        //&& ctx->clientPriority[attacker] > 0
        && (attackerMoveStruct.target == RANGE_ADJACENT_OPPONENTS
            || (attackerMoveStruct.target == RANGE_SINGLE_TARGET
                && BATTLERS_ON_DIFFERENT_SIDE(attacker, defender)))) {
        return TRUE;
    }
    return FALSE;
}


BOOL LONG_CALL IsMoveUsable(struct BattleStruct *ctx, u8 attacker, u32 move, u32 moveLastUsed, u8 split, u8 index)
{
    if (ctx->battlemon[attacker].pp[index] == 0) {
        return FALSE;
    }
    if (ctx->battlemon[attacker].moveeffect.disabledTurns && move == ctx->battlemon[attacker].moveeffect.disabledMove) {
        return FALSE;
    }
    if (ctx->battlemon[attacker].condition2 & STATUS2_TORMENT && move == moveLastUsed) {
        return FALSE;
    }
    if (ctx->battlemon[attacker].moveeffect.tauntTurns > 0 && split == SPLIT_STATUS) {
        return FALSE;
    }
    if (ctx->battlemon[attacker].moveeffect.encoredMove != MOVE_NONE && move != ctx->battlemon[attacker].moveeffect.encoredMove) {
        return FALSE;
    }
    if (ctx->battlemon[attacker].moveeffect.moveNoChoice != MOVE_NONE) {
        int itemEffect = HeldItemHoldEffectGet(ctx, attacker);
        if (itemEffect == HOLD_EFFECT_CHOICE_ATK || itemEffect == HOLD_EFFECT_CHOICE_SPEED || itemEffect == HOLD_EFFECT_CHOICE_SPATK) {
            if (move != ctx->battlemon[attacker].moveeffect.moveNoChoice) {
                return FALSE;
            }
        }
    }
    return TRUE;
}


BOOL LONG_CALL HasMovePriority(struct BattleSystem *bsys, u8 attacker, u32 attackerMove, u32 attackerAbility, u8 defender)
{
    struct BattleStruct *ctx = bsys->sp;
    struct BattleMove attackerMoveStruct = ctx->moveTbl[attackerMove];

    //ignore gale wings here
    BOOL hasPriority = FALSE;
    if (attackerMove == MOVE_GRASSY_GLIDE
        && ctx->terrainOverlay.type == GRASSY_TERRAIN
        && ctx->terrainOverlay.numberOfTurnsLeft > 0) {
        hasPriority = TRUE;
    } else if (attackerAbility == ABILITY_TRIAGE && IsTriageBoostedMove(attackerMove)) {
        hasPriority = TRUE;
    } else if (HasMovePranksterPriority(bsys, attacker, attackerMove, attackerAbility, defender)) {
        hasPriority = TRUE;
    } else if (attackerMoveStruct.priority > 0) {
        hasPriority = TRUE;
    }
    return hasPriority;
}

BOOL LONG_CALL IsMoveBlockedByAbility(void *bw, struct BattleStruct *sp, u8 defenderSlot, struct AI_sDamageCalc *attacker, struct AI_sDamageCalc *defender, int movetype, int moveno, BOOL moveHasPriority)
{
    if (moveHasPriority && !attacker->hasMoldBreaker
        && (BattleTypeGet(bw) & (BATTLE_TYPE_MULTI | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TAG))
        && sp->battlemon[BATTLER_ALLY(defenderSlot)].hp) {
        switch (GetBattlerAbility(sp, BATTLER_ALLY(defenderSlot))) {
        case ABILITY_DAZZLING:
        case ABILITY_QUEENLY_MAJESTY:
        case ABILITY_ARMOR_TAIL:
            return TRUE;
        default:
            break;
        }
    }

    if (!attacker->hasMoldBreaker) {
        switch (defender->ability) {
        case ABILITY_FLASH_FIRE:
        case ABILITY_WELL_BAKED_BODY:
            if (movetype == TYPE_FIRE) {
                return TRUE;
            }
            break;
        case ABILITY_LIGHTNING_ROD:
        case ABILITY_VOLT_ABSORB:
        case ABILITY_MOTOR_DRIVE:
            if (movetype == TYPE_ELECTRIC) {
                return TRUE;
            }
            break;
        case ABILITY_WATER_ABSORB:
        case ABILITY_STORM_DRAIN:
        case ABILITY_DRY_SKIN:
            if (movetype == TYPE_WATER) {
                return TRUE;
            }
            break;
        case ABILITY_SAP_SIPPER:
            if (movetype == TYPE_GRASS) {
                return TRUE;
            }
            break;
        case ABILITY_LEVITATE:
        case ABILITY_EELEVATE:
            // Gravity, Iron Ball, Smack Down etc
            if (movetype == TYPE_GROUND && !defender->isGrounded) {
                return TRUE;
            }
            break;
        case ABILITY_EARTH_EATER:
            if (movetype == TYPE_GROUND) {
                return TRUE;
            }
            break;
        case ABILITY_BULLETPROOF:
            if (IsBallOrBombMove(moveno)) {
                return TRUE;
            }
            break;
        case ABILITY_DAZZLING:
        case ABILITY_QUEENLY_MAJESTY:
        case ABILITY_ARMOR_TAIL:
            if (moveHasPriority) {
                return TRUE;
            }
            break;
        case ABILITY_SOUNDPROOF:
            if (IsMoveSoundBased(moveno)) {
                return TRUE;
            }
            break;
        default:
            break;
        }
    }

    if (movetype == TYPE_GROUND && !defender->isGrounded
        && (defender->item_held_effect == HOLD_EFFECT_UNGROUND_DESTROYED_ON_HIT // Air Balloon
            || (!defender->isSwitching && sp->battlemon[defenderSlot].moveeffect.magnetRiseTurns))) {
        return TRUE;
    }
    return FALSE;
}

u16 LONG_CALL GetCappedDamagePercent(u32 damage, u32 hp)
{
    u32 percent = 100 * damage / hp;
    return percent > 100 ? 100 : percent;
}


BOOL LONG_CALL AI_MonHasType(struct AI_sDamageCalc *mon, int type)
{
    if (mon->type1 == type || mon->type2 == type || mon->type3 == type) {
        return TRUE;
    }
    return FALSE;
}


BOOL LONG_CALL AI_IsClientGrounded(struct BattleStruct *sp, struct AI_sDamageCalc *monStruct, int client_no)
{
    if ((monStruct->ability != ABILITY_LEVITATE
            && monStruct->ability != ABILITY_EELEVATE
            && monStruct->item_held_effect != HOLD_EFFECT_UNGROUND_DESTROYED_ON_HIT // not holding Air Balloon
            && (sp->battlemon[client_no].moveeffect.magnetRiseTurns) == 0 && !AI_MonHasType(monStruct, TYPE_FLYING))
        || (monStruct->item_held_effect == HOLD_EFFECT_SPEED_DOWN_GROUNDED // holding Iron Ball
            || (monStruct->effect_of_moves & MOVE_EFFECT_FLAG_INGRAIN) // is Ingrained
            || (sp->field_condition & FIELD_CONDITION_GRAVITY)
            || (sp->moveConditionsFlags[client_no].grounded == TRUE))) {
        // not in a semi-vulnerable state
        if ((monStruct->effect_of_moves & (MOVE_EFFECT_FLAG_FLY | MOVE_EFFECT_FLAG_DIG | MOVE_EFFECT_FLAG_DIVE | MOVE_EFFECT_FLAG_PHANTOM_FORCE)) == 0) {
            return TRUE;
        }
    }

    return FALSE;
}
