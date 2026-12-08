#include "../../include/constants/ability.h"
#include "../../include/constants/item.h"
#include "../../include/constants/species.h"
#include "../../include/npc_trade.h"
#include "../../include/pokemon.h"
#include "../../include/save.h"
#include "../../include/types.h"

int getRandomBerry();
void randomIV(struct NPCTrade *trade_dat);

void __attribute__((section(".init"))) CreateTradeMon_Internal(struct PartyPokemon *mon, struct NPCTrade *trade_dat, u32 level, u32 tradeno, u32 mapno, u32 met_level_strat, u32 heapId)
{
    String *name;
    u8 nickname_flag;
    u32 mapsec;
    int heapId_2;
    int ability = -1;
    int nature = -1;

#ifdef CUSTOM_TRADES
    if (tradeno == NPC_TRADE_DORIS_DODRIO) {
        trade_dat->give_species = SPECIES_CLODSIRE;
        ability = ABILITY_UNAWARE;
        if (gf_rand() % 2 == 0) {
            ability = ABILITY_POISON_POINT;
        }
        trade_dat->heldItem = getRandomBerry();
        trade_dat->gender = POKEMON_GENDER_FEMALE;
        // random ability
    } else if (tradeno == NPC_TRADE_MUSCLE_MACHOP) {
        nature = gf_rand() % 3;
        if (nature == 0) {
            trade_dat->give_species = SPECIES_INFERNAPE;
            ability = ABILITY_BLAZE;
            if (gf_rand() % 2 == 0) {
                ability = ABILITY_VITAL_SPIRIT;
            }
        } else if (nature == 1) {
            trade_dat->give_species = SPECIES_HERACROSS;
        } else {
            trade_dat->give_species = SPECIES_ARCANINE;
            ability = ABILITY_INTIMIDATE;
            if (gf_rand() % 2 == 0) {
                ability = ABILITY_ROCK_HEAD;
            }
        }

        trade_dat->heldItem = getRandomBerry();

        // random ability

        trade_dat->gender = POKEMON_GENDER_FEMALE;
        level = 36;
    } else if (tradeno == NPC_TRADE_SHUCKIE_SHUCKLE) {
        trade_dat->give_species = SPECIES_PIDGEY;

        trade_dat->heldItem = getRandomBerry();
        trade_dat->gender = POKEMON_GENDER_MALE;
        level = 5;
    } else if (tradeno == NPC_TRADE_BILLY_VOLTORB) {
        trade_dat->give_species = SPECIES_PAWMOT;
        ability = ABILITY_IRON_FIST;
        trade_dat->heldItem = getRandomBerry();
        trade_dat->gender = POKEMON_GENDER_MALE;
    } else if (tradeno == NPC_TRADE_PAUL_XATU) {
        trade_dat->heldItem = getRandomBerry();
        trade_dat->give_species = SPECIES_LILLIGANT;

        nature = gf_rand() % 2;
        if (nature == 0) {
            trade_dat->give_species = SPECIES_SCOVILLAIN;
        }

        ability = ABILITY_CHLOROPHYLL;
        trade_dat->gender = POKEMON_GENDER_MALE;
    } else if (tradeno == NPC_TRADE_MAGGIE_MAGNETON) {
        trade_dat->give_species = SPECIES_FLUTTER_MANE;
        trade_dat->gender = POKEMON_GENDER_FEMALE;
        trade_dat->heldItem = getRandomBerry();
    }
    else if (tradeno == NPC_TRADE_HORNLETTE_RHYHORN)
    {
        trade_dat->heldItem = getRandomBerry();
        trade_dat->give_species = SPECIES_SLOWKING;
        ability = ABILITY_CURIOUS_MEDICINE;
        if (gf_rand() % 2 == 0) {
            ability = ABILITY_REGENERATOR;
        }
    }
#endif
    randomIV(trade_dat);
    CreateMon(mon, trade_dat->give_species, level, 32, FALSE, gf_rand() /* trade_dat->pid */, OT_ID_PRESET, trade_dat->otId); // OT_ID_PRESET, trade_dat->otId);
    if (trade_dat->give_species == SPECIES_ARCANINE 
        || trade_dat->give_species == SPECIES_ELECTRODE 
        || trade_dat->give_species == SPECIES_SLOWKING 
        || trade_dat->give_species == SPECIES_LILLIGANT) {
        int form = 1;
        SetMonData(mon, MON_DATA_FORM, &form);
    }

    heapId_2 = (int)heapId;
    name = _GetNpcTradeName(heapId_2, tradeno);
    SetMonData(mon, MON_DATA_NICKNAME_3 /*MON_DATA_NICKNAME_STRING = 119*/, name);
    String_Delete(name);

    nickname_flag = TRUE;
    SetMonData(mon, MON_DATA_HAS_NICKNAME, &nickname_flag);

    SetMonData(mon, MON_DATA_HP_IV, &trade_dat->hpIv);
    SetMonData(mon, MON_DATA_ATK_IV, &trade_dat->atkIv);
    SetMonData(mon, MON_DATA_DEF_IV, &trade_dat->defIv);
    SetMonData(mon, MON_DATA_SPEED_IV, &trade_dat->speedIv);
    SetMonData(mon, MON_DATA_SPATK_IV, &trade_dat->spAtkIv);
    SetMonData(mon, MON_DATA_SPDEF_IV, &trade_dat->spDefIv);
    /*
    SetMonData(mon, MON_DATA_COOL, &trade_dat->cool);
    SetMonData(mon, MON_DATA_BEAUTY, &trade_dat->beauty);
    SetMonData(mon, MON_DATA_CUTE, &trade_dat->cute);
    SetMonData(mon, MON_DATA_SMART, &trade_dat->smart);
    SetMonData(mon, MON_DATA_TOUGH, &trade_dat->tough);
    */
    SetMonData(mon, MON_DATA_HELD_ITEM, &trade_dat->heldItem);

    name = _GetNpcTradeName(heapId_2, NPC_TRADE_OT_NUM(tradeno));
    SetMonData(mon, MON_DATA_OT_NAME_2, name);
    String_Delete(name);

    SetMonData(mon, MON_DATA_MET_GENDER, &trade_dat->gender);
    SetMonData(mon, MON_DATA_GAME_LANGUAGE, &trade_dat->language);

    mapsec = MapHeader_GetMapSec(mapno);
    MonSetTrainerMemo(mon, NULL, met_level_strat, mapsec, heapId);

    if (ability != -1) {
        SetMonData(mon, MON_DATA_ABILITY, &ability);
    }

    RecalcPartyPokemonStats(mon); // CalcMonLevelAndStats(mon);
    ResetPartyPokemonAbility(mon);
    // GF_ASSERT(!MonIsShiny(mon));
}

int getRandomBerry()
{
    int i = gf_rand() % 18;
    if (i == 17) {
        return ITEM_ROSELI_BERRY;
    } else {
        return ITEM_OCCA_BERRY + i;
    }
}

void randomIV(struct NPCTrade *trade_dat)
{
    int array[] = { 31, 31, 31, 0, 0, 0 };

    int i = gf_rand();
    array[3] = (i & (0x001f << 0)) >> 0;
    array[4] = (i & (0x001f << 5)) >> 5;
    array[5] = (i & (0x001f << 10)) >> 10;

    arrayShuffle(array, 6);

    trade_dat->hpIv = array[0];
    trade_dat->atkIv = array[1];
    trade_dat->defIv = array[2];
    trade_dat->speedIv = array[3];
    trade_dat->spAtkIv = array[4];
    trade_dat->spDefIv = array[5];
}