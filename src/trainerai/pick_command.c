#include "../../include/types.h"
#include "../../include/config.h"
#include "../../include/battle.h"
#include "../../include/mega.h"
#include "../../include/pokemon.h"
#include "../../include/trainer_ai.h"
#include "../../include/constants/ability.h"
#include "../../include/constants/species.h"
#include "../../include/constants/battle_script_constants.h"
#include "../../include/constants/battle_message_constants.h"
#include "../../include/constants/file.h"
#include "../../include/custom/custom_ai.h"


u8 LONG_CALL FindTargets(struct BattleStruct *ctx, u8 attacker, int targets[4], s16 moveScores[4][4], int damages[4][4], int highestScoredMove);
u8 LONG_CALL ChooseMove(struct BattleSystem *bsys, int target, s16 moveScores[4][4], int highestScoredMove);
BOOL LONG_CALL CalculateSwitch(struct BattleSystem *bsys, u32 attacker, u32 defender, struct AIContext *ai);
void LONG_CALL CalcTurnStateDamagesAndScores(struct BattleSystem *bsys, u32 attacker, u32 defender, struct AIContext *aiOp1, struct AIContext *aiOp2, struct AI_turnState *turnState, struct AI_sDamageCalc battlerMons[4]);
int LONG_CALL OverrideWrongTargetForMove(int move, u8 target, int attacker);


#define AI_SLOT(battler) ((battler) / 2)

struct AI_PickCommandWork {
    struct AIContext aiContext[2][2];
    struct AI_turnState turnStateStruct[2];
    struct AI_sDamageCalc battlerMons[4];
};

int TrainerAI_PickCommand(struct BattleSystem *bsys, int attacker)
{
#ifdef DEBUG_AI_SCORING
    debug_printf("\nTrainerAI_PickCommand: %d\n", attacker);
#endif // DEBUG_AI_SCORING
    struct BattleStruct *ctx = bsys->sp;
    BOOL isTagPartner = FALSE;
    if (attacker == 2) {
        isTagPartner = TRUE;
    }

    if (BattleTypeGet(bsys) == BATTLE_TYPE_SAFARI || BattleTypeGet(bsys) == BATTLE_TYPE_ROAMER) {
        return PLAYER_INPUT_FIGHT;
    }
    if ((BattleTypeGet(bsys) & BATTLE_TYPE_TRAINER) == 0) {
        return PLAYER_INPUT_FIGHT;
    }
    if (ctx->aiTurnScoring.calcState == CalcedEnemy_1_and_3 && !isTagPartner) {
        return PLAYER_INPUT_FIGHT;
    }

    int targets[4] = { 0 };
    int targetsAlly[4] = { 0 };
    enum AIActionChoice result = AI_ENEMY_ATTACK_1;

    struct AI_PickCommandWork *work = sys_AllocMemory(HEAPID_BATTLE_HEAP, sizeof(struct AI_PickCommandWork));
    memset(work, 0, sizeof(struct AI_PickCommandWork));
    struct AIContext (*aiContext)[2] = work->aiContext;
    struct AI_turnState *turnStateStruct = work->turnStateStruct;
    struct AI_sDamageCalc *battlerMons = work->battlerMons;

    u8 ally = BATTLER_ALLY(attacker);
    u8 defender = BATTLER_OPPONENT(attacker);

    int battlerCount = BattleWorkClientSetMaxGet(bsys);
    for (int i = 0; i < battlerCount; i++) {
        if (ctx->battlemon[i].hp) {
            FillDamageStructFromBattleMon(bsys, ctx, &battlerMons[i], i);
        }
    }

#ifdef DEBUG_AI_SCORING
    if (BattleTypeGet(bsys) & (BATTLE_TYPE_MULTI | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TAG)) {

        debug_printf("att %d(%d), ally %d(%d), defendOp %d(%d), defendCross %d(%d)\n",
            attacker, ctx->battlemon[attacker].species,
            ally, ctx->battlemon[ally].species,
            defender, ctx->battlemon[defender].species,
            BATTLER_ACROSS(attacker), ctx->battlemon[BATTLER_ACROSS(attacker)].species);
    }
    else
    {
        debug_printf("att %d(%d), defendOp %d(%d)\n", attacker, ctx->battlemon[attacker].species, defender, ctx->battlemon[defender].species);
    }
#endif // DEBUG_AI_SCORING

    BOOL canDivert = FALSE;
    if ((BattleTypeGet(bsys) & (BATTLE_TYPE_MULTI | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TAG))
        && ctx->battlemon[attacker].hp
        && ctx->battlemon[ally].hp
        && !isTagPartner)
    {
        canDivert = TRUE;
        // mega speed
        u8 speedCalc = AI_IsClient2Faster(ctx, &battlerMons[attacker], &battlerMons[ally]);
        if (speedCalc == 1) {
            int swap = ally;
            ally = attacker;
            attacker = swap;
            defender = BATTLER_OPPONENT(attacker);
#ifdef DEBUG_AI_SCORING
            debug_printf("swapping attacker(%d) and ally(%d): %d < %d\n", attacker, ally, battlerMons[ally].speed, battlerMons[attacker].speed);
#endif // DEBUG_AI_SCORING
        }
    }

    struct AIContext *ai1 = &aiContext[AI_SLOT(attacker)][0];
    struct AIContext *ai2 = &aiContext[AI_SLOT(attacker)][1];
    struct AIContext *aiAlly1 = &aiContext[AI_SLOT(ally)][0];
    struct AIContext *aiAlly2 = &aiContext[AI_SLOT(ally)][1];
    struct AI_turnState *turnState = &turnStateStruct[AI_SLOT(attacker)];

    CalcTurnStateDamagesAndScores(bsys, attacker, defender, ai1, ai2, turnState, battlerMons);

    u8 attackerTargetSize = FindTargets(ctx, attacker, targets, turnState->moveScores, turnState->damages, turnState->highestScoredMove);
    u8 target = targets[(BattleRand(bsys) % attackerTargetSize)];
    result = ChooseMove(bsys, target, turnState->moveScores, turnState->highestScoredMove);

    u32 attackerMoveno = ctx->battlemon[attacker].move[result];
    struct BattleMove attackerMove = ctx->moveTbl[attackerMoveno];
    aiAlly1->partnerMoveNo = attackerMoveno;
    aiAlly2->partnerMoveNo = attackerMoveno;
    if (attackerMove.split != SPLIT_STATUS && canDivert)
    {
        aiAlly1->partnerClicksAttackingMove = TRUE;
        aiAlly2->partnerClicksAttackingMove = TRUE;
         BOOL bothPlayerMonsUp = ctx->battlemon[defender].hp && ctx->battlemon[BATTLER_ACROSS(attacker)].hp;
        if (bothPlayerMonsUp) {
            // only divert if killing move clicked
            struct AIContext *aiKill = NULL;
            struct AIContext *aiAllyIgnore = NULL;
            if (target == ai1->defender) {
                aiKill = ai1;
                aiAllyIgnore = aiAlly2;
            } else if (target == ai2->defender) {
                aiKill = ai2;
                aiAllyIgnore = aiAlly1;
            }

            if (aiKill != NULL && aiKill->monCanOneShotPlayerWithMove[result] && aiKill->aiMovesFirst) {
#ifdef DEBUG_AI_SCORING
                debug_printf("attacker(%d) goes for fast kill on defender %d. Partner ignores target.\n", attacker, aiKill->defender);
#endif // DEBUG_AI_SCORING
                aiAllyIgnore->ignoreTarget = TRUE;
            }
        }
    }

    u8 allyTarget = 0;
    enum AIActionChoice resultAlly = AI_ENEMY_ATTACK_1;
    if (ai1->isDoubleBattle && ai1->isAllyAlive && (attacker == 1 || attacker == 3)) { // only enemy side
        u8 defenderAlly = BATTLER_OPPONENT(ally);
       
        struct AI_turnState *turnStateAlly = &turnStateStruct[AI_SLOT(ally)];
        CalcTurnStateDamagesAndScores(bsys, ally, defenderAlly, aiAlly1, aiAlly2, turnStateAlly, battlerMons);

        u8 allyTargetSize = FindTargets(ctx, ally, targetsAlly, turnStateAlly->moveScores, turnStateAlly->damages, turnStateAlly->highestScoredMove);
        allyTarget = targetsAlly[(BattleRand(bsys) % allyTargetSize)];
        resultAlly = ChooseMove(bsys, allyTarget, turnStateAlly->moveScores, turnStateAlly->highestScoredMove);
    }

    if (BattleTypeGet(bsys) & BATTLE_TYPE_TRAINER && ai1->isDoubleBattle == FALSE) {
        if (ai1->shouldSwitch 
            && (!ai1->attackerHasValidSwitchingMove || (ai1->playerMovesFirst && ai1->playerCanOneShotMonWithAnyMove)))
        {
            ctx->aiSwitchedPartySlot[attacker] = ai1->postKoScoringPosition;
            sys_FreeMemoryEz(work);
            return PLAYER_INPUT_PARTY;
        }
    }

    ctx->aiTurnScoring.choice[attacker] = result;
    ctx->aiTurnScoring.targets[attacker] = OverrideWrongTargetForMove(ctx->battlemon[attacker].move[result], target, attacker);

    if (ai1->isDoubleBattle && ai1->isAllyAlive && (attacker == 1 || attacker == 3)) {
        ctx->aiTurnScoring.choice[ally] = resultAlly;
        ctx->aiTurnScoring.targets[ally] = OverrideWrongTargetForMove(ctx->battlemon[ally].move[resultAlly], allyTarget, ally);

        ctx->aiTurnScoring.calcState = CalcedEnemy_1_and_3;
    }

    sys_FreeMemoryEz(work);
    return PLAYER_INPUT_FIGHT;
}

int LONG_CALL OverrideWrongTargetForMove(int move, u8 target, int attacker)
{
    switch (move) {
    case MOVE_MILK_DRINK:
    case MOVE_ACUPRESSURE:
        if (target != BATTLER_ALLY(attacker)) {
            return attacker;
        }
        break;
    default:
        break;
    }
    return target;
}

u8 LONG_CALL FindTargets(struct BattleStruct *ctx, u8 attacker, int targets[4], s16 moveScores[4][4], int damages[4][4], int highestScoredMove)
{
    int targetsSize = 0;
    for (u8 k = 0; k < 4; k++) //targets
    {
        for (u8 i = 0; i < 4; i++) // movesScore
        {
            if (moveScores[k][i] == highestScoredMove) {
#ifdef DEBUG_AI_SCORING
                debug_printf("found target %d with score %d, dmg %d\n", k, highestScoredMove, damages[k][i]);
#endif // DEBUG_AI_SCORING
                targets[targetsSize] = k;
                targetsSize++;
                break;
            }
        }
    }
#ifdef DEBUG_AI_SCORING
    debug_printf("attacker %d (%d):\n", attacker, ctx->battlemon[attacker].species);
    u8 j = 0;
    for (int k = 0; k < 4; k++) {
        for (u8 i = 0; i < 4; i++) // movesScore
        {
            debug_printf("%4d/%4d  ", moveScores[k][i], damages[k][i]);
        }

        if (targets[j] == k) {
            j++;
            debug_printf("x");
        }
        debug_printf("\n");
    }
#endif // DEBUG_AI_SCORING

    return targetsSize;
}

u8 LONG_CALL ChooseMove(struct BattleSystem *bsys, int target, s16 moveScores[4][4], int highestScoredMove)
{
    int tieMoveCount = 0;
    int tiedMoveIndices[4] = { 0 };
    for (u8 i = 0; i < 4; i++) { // check for ties
        if (moveScores[target][i] == highestScoredMove) {
            tiedMoveIndices[tieMoveCount] = i;
            tieMoveCount++;
        }
    }
    int rand = BattleRand(bsys);
    u8 tieMoveIndex = (rand % tieMoveCount);
    u8 result = tiedMoveIndices[tieMoveIndex]; // % 4]; // randomly pick a move among the tie
#ifdef DEBUG_AI_SCORING
    debug_printf("got index %d: %d mod %d -> Resulting move: %d\n", tieMoveIndex, rand, tieMoveCount, result);
#endif // DEBUG_AI_SCORING
    return result;
}

int getVarianceFromDamage(struct AIContext *ai)
{
    if (ai->highestDamageHitPrct <= 0) {
        return 20;
    }
    if (ai->highestDamageHitPrct >= 20) {
        return 0;
    }

    return 20 - ai->highestDamageHitPrct;
}

BOOL LONG_CALL CalculateSwitch(struct BattleSystem *bsys, u32 attacker, u32 defender, struct AIContext *ai)
{
    struct BattleStruct *ctx = bsys->sp;
    if (CantEscape(bsys, ctx, attacker, NULL)) {
        return FALSE;
    }

    if (ai->livingMembersAttacker < 2) {
        return FALSE;
    }

    if (ai->monCanOneShotPlayerWithAnyMove && ai->aiMovesFirst) {
        return FALSE;
    }

    if (ai->monCanOneShotPlayerWithAnyMove && ai->playerMovesFirst && !ai->playerCanOneShotMonWithAnyMove) {
        return FALSE;
    }

    if (ai->attackerPositiveStatChangesSum > 0 || ctx->battlemon[attacker].condition2 & STATUS2_SUBSTITUTE) {
        return FALSE;
    }

    if (!ai->attackerHasValidSwitchingMove) {
        if (ai->attackerMon.percenthp < 67) {
            return FALSE;
        }

        if (GetCappedDamagePercent(ai->maxDamageReceived, ai->attackerMon.hp) < GetCappedDamagePercent(ai->attackerMaxRollDamage, ai->defenderMon.hp)) {
            return FALSE;
        }
    }

    BOOL hasPerishSong = FALSE;
    if (ctx->battlemon[attacker].effect_of_moves & MOVE_EFFECT_FLAG_PERISH_SONG) {
        hasPerishSong = TRUE;
    }
    int doublesAddon = 0; // Perish Song
    int switchThreshold = 105;
    if ((BattleTypeGet(bsys) & (BATTLE_TYPE_MULTI | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TAG)) 
        && ctx->battlemon[defender].hp 
        && ctx->battlemon[BATTLER_ALLY(defender)].hp) {
        doublesAddon = 3;
        switchThreshold = 107;
    }

    if (ai->highestPostKoScoreFromParty < 103) {
        return FALSE;
    }

    int switchScore = 0;
    if (hasPerishSong) {
        if (ai->highestPostKoScoreFromParty >= (103 + doublesAddon)) {
            switchScore = 30 * (ai->highestPostKoScoreFromParty - (102 + doublesAddon));
        }
    } else {
        if (ai->highestPostKoScoreFromParty >= switchThreshold) {
            switchScore = getVarianceFromDamage(ai);
        }
    }

    int rand = BattleRand(bsys) % 100;
#ifdef DEBUG_AI_SCORING
    debug_printf("rand %d, switchScore %d\n", rand, switchScore);
#endif // DEBUG_AI_SCORING
    if (rand < switchScore) {
        return TRUE;
    }

    return FALSE;
}

static void SetupTarget(struct BattleSystem *bsys, u32 attacker, u32 defender, struct AIContext *ai, struct AI_turnState *turnState, struct AI_sDamageCalc battlerMons[4])
{
    SetupStateVariables(bsys, attacker, defender, ai, battlerMons);
    for (u8 i = 0; i < 4; i++) {
        turnState->damages[defender][i] = ai->attackerRolledMoveDamages[i];
    }
    ai->shouldSwitch = CalculateSwitch(bsys, attacker, defender, ai);
}

void LONG_CALL CalcTurnStateDamagesAndScores(struct BattleSystem *bsys, u32 attacker, u32 defender, struct AIContext *aiOp1, struct AIContext *aiOp2, struct AI_turnState *turnState, struct AI_sDamageCalc battlerMons[4])
{
    struct BattleStruct *ctx = bsys->sp;
    u32 ally = BATTLER_ALLY(attacker);
    u32 defenderAcross = BATTLER_ACROSS(attacker);
    if (ctx->battlemon[defender].hp > 0 && !aiOp1->ignoreTarget) {
        SetupTarget(bsys, attacker, defender, aiOp1, turnState, battlerMons);
        aiOp2->highestPostKoScoreFromParty = aiOp1->highestPostKoScoreFromParty;
        aiOp2->postKoScoringPosition = aiOp1->postKoScoringPosition;
        aiOp2->highestDamageHitPrct = aiOp1->highestDamageHitPrct; // SetupStateVariables skips the post-KO calc for aiOp2 in thsi case
    } else {
#ifdef DEBUG_AI_SCORING
        debug_printf("attacker(%d) ignores target %d.\n", attacker, defender);
#endif // DEBUG_AI_SCORING
    }
    aiOp2->defenderAllySpeed = aiOp1->defenderMon.speed;

    if (BattleTypeGet(bsys) & (BATTLE_TYPE_MULTI | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TAG)) {
        if (ctx->battlemon[defenderAcross].hp > 0 && !aiOp2->ignoreTarget) {
            SetupTarget(bsys, attacker, defenderAcross, aiOp2, turnState, battlerMons);
        }
    } else {
#ifdef DEBUG_AI_SCORING
        debug_printf("attacker(%d) ignores target %d.\n", attacker, defenderAcross);
#endif // DEBUG_AI_SCORING
    }

    // overrule the diverting vs only immunity
    if (aiOp1->ignoreTarget && !aiOp2->canAffectTarget) {
        aiOp1->ignoreTarget = FALSE;
        aiOp1->highestPostKoScoreFromParty = aiOp2->highestPostKoScoreFromParty;
        aiOp1->postKoScoringPosition = aiOp2->postKoScoringPosition;
        aiOp1->highestDamageHitPrct = aiOp2->highestDamageHitPrct;
        SetupTarget(bsys, attacker, defender, aiOp1, turnState, battlerMons);
        aiOp2->defenderAllySpeed = aiOp1->defenderMon.speed;
    } else if (aiOp2->ignoreTarget && !aiOp1->canAffectTarget) {
        aiOp2->ignoreTarget = FALSE;
        SetupTarget(bsys, attacker, defenderAcross, aiOp2, turnState, battlerMons);
    }
    aiOp1->defenderAllySpeed = aiOp2->defenderMon.speed;

    if (aiOp1->playerCanOneShotMonWithAnyMove || aiOp2->playerCanOneShotMonWithAnyMove) {
        aiOp1->anyPlayerMonCanOneShotMonWithAnyMove = TRUE;
        aiOp2->anyPlayerMonCanOneShotMonWithAnyMove = TRUE;
    }

    u32 setupMaxDamageReceived = aiOp1->maxDamageReceived > aiOp2->maxDamageReceived ? aiOp1->maxDamageReceived : aiOp2->maxDamageReceived;
    BOOL anyPlayerMovesFirst = aiOp1->playerMovesFirst || aiOp2->playerMovesFirst;
    aiOp1->setupMaxDamageReceived = setupMaxDamageReceived;
    aiOp2->setupMaxDamageReceived = setupMaxDamageReceived;
    aiOp1->anyPlayerMovesFirst = anyPlayerMovesFirst;
    aiOp2->anyPlayerMovesFirst = anyPlayerMovesFirst;

    if (ctx->battlemon[defender].hp > 0 && !aiOp1->ignoreTarget) {
        turnState->highestScoredMove = ScoreMovesAgainstDefender(bsys, attacker, defender, turnState->moveScores, aiOp1);
    }

    if (BattleTypeGet(bsys) & (BATTLE_TYPE_MULTI | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TAG)) {
        int highestScoredMoveAcross = 0;
        if (ctx->battlemon[defenderAcross].hp > 0 && !aiOp2->ignoreTarget) {
            highestScoredMoveAcross = ScoreMovesAgainstDefender(bsys, attacker, defenderAcross, turnState->moveScores, aiOp2);
            if (highestScoredMoveAcross > turnState->highestScoredMove) {
                turnState->highestScoredMove = highestScoredMoveAcross;
            }
        }

        // aiOp1 is only set up if its target is alive and not ignored, so fall back to aiOp2
        struct AIContext *aiForAlly = aiOp1->isDoubleBattle ? aiOp1 : aiOp2;
        highestScoredMoveAcross = ScoreMovesAgainstAlly(bsys, attacker, ally, turnState->moveScores, aiForAlly);
        if (highestScoredMoveAcross > turnState->highestScoredMove) {
            turnState->highestScoredMove = highestScoredMoveAcross;
        }
    }
}




