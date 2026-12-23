//
//  garrison_tests.cpp
//  citadel
//
#include "../../steps/tme_steps.h"
#include "../../../Source/tme/scenarios/citadel/citadel_processor_battle.h"

namespace {

    const mxrace_t feuds[][2] = {
        { RA_DRAGONLORD,    RA_BLOODMARCH_GIANT },
        { RA_DEEPING_DWARF, RA_LONG_DWARF },
        { RA_DAWN_FEY,      RA_GELMING },
        { RA_ELDRIN,        RA_HIGH_FEY },
        { RA_USKARG,        RA_KITH },
        { RA_ARAKAI,        RA_ATHELING },
    };

    mxstronghold* AKeepHeldBy ( mxrace_t people )
    {
        for ( auto stronghold : tme::mx->objStrongholds ) {
            if ( stronghold->OccupyingRace() == people )
                return stronghold;
        }
        return nullptr;
    }

    mxcharacter* ALordOf ( mxrace_t people )
    {
        for ( auto character : tme::mx->objCharacters ) {
            if ( character->Race() == people )
                return character;
        }
        return nullptr;
    }

    mxcharacter* PersuaderAt ( LPCSTR name, mxstronghold* keep )
    {
        TMEStep::LordCarryingObject(name, "OB_PERSUADER");
        auto lord = GetCharacter(name);
        lord->warriors.Total(500);
        lord->Location(keep->Location());
        keep->TotalTroops(500);
        return lord;
    }

    struct walls : public citadel_battle
    {
        void At ( mxgridref loc )
        {
            info.reset(new mxlocinfo(loc, nullptr, slf_none));
            status = BA_CONTINUES;
        }

        mxarmy* Garrison()
        {
            for ( auto army : info->armies ) {
                if ( army->armytype == AT_STRONGHOLD )
                    return army;
            }
            return nullptr;
        }

        using citadel_battle::PrepareArmies;
        using citadel_battle::UpdateStrongholdArmy;
    };
}

SCENARIO("Six peoples of the Blood March will not stand in each other's garrisons")
{
    TMEStep::NewStory();

    for ( auto& feud : feuds ) {
        for ( int side = 0; side < 2; side++ ) {
            auto lord = ALordOf(feud[side]);
            auto keep = AKeepHeldBy(feud[1-side]);
            REQUIRE( lord != nullptr );
            REQUIRE( keep != nullptr );

            CAPTURE( lord->Symbol(), keep->Symbol() );
            REQUIRE_FALSE( keep->CanCharacterPost(lord) );
        }
    }

    THEN("peoples with no quarrel may")
    {
        auto lord = ALordOf(RA_DRAGONLORD);
        REQUIRE( lord != nullptr );
        REQUIRE( AKeepHeldBy(RA_GELMING)->CanCharacterPost(lord) );
        REQUIRE( AKeepHeldBy(RA_DRAGONLORD)->CanCharacterPost(lord) );
    }

    THEN("the race table records each feud, both ways")
    {
        auto race = [](mxrace_t people) { return static_cast<citadel_race*>(tme::mx->RaceById(people)); };
        for ( auto& feud : feuds ) {
            REQUIRE( race(feud[0])->IsFeudingWith(feud[1]) );
            REQUIRE( race(feud[1])->IsFeudingWith(feud[0]) );
        }
        REQUIRE_FALSE( race(RA_DRAGONLORD)->IsFeudingWith(RA_GELMING) );
    }
}

SCENARIO("The Persuader draws men from a feuding people's keep, but will not leave any there")
{
    TMEStep::NewStory();

    GIVEN("a Dragonlord with the Persuader in a keep of the Giants of the Delve")
    {
        auto keep = GetStronghold("SH_CASTLE_IRON");
        REQUIRE( keep->OccupyingRace() == RA_BLOODMARCH_GIANT );
        auto lord = PersuaderAt("CH_GALAGRIM", keep);
        REQUIRE( lord->Race() == RA_DRAGONLORD );

        auto info = lord->GetLocInfo();

        THEN("he may recruit there")
        {
            REQUIRE( info->flags.Is(lif_recruitmen) );
        }

        THEN("but he may not post men there")
        {
            REQUIRE_FALSE( info->flags.Is(lif_guardmen) );
        }
    }

    GIVEN("the same lord in a keep of the Gelmings, who have no quarrel with Arungor")
    {
        auto keep = GetStronghold("SH_CASTLE_FINFYR");
        REQUIRE( keep->OccupyingRace() == RA_GELMING );
        auto lord = PersuaderAt("CH_GALAGRIM", keep);

        THEN("he may post men there")
        {
            REQUIRE( lord->GetLocInfo()->flags.Is(lif_guardmen) );
        }
    }
}

SCENARIO("A keep's walls multiply its garrison in battle")
{
    TMEStep::NewStory();

    GIVEN("the Citadel of Beomir with 500 men within its walls")
    {
        auto keep = static_cast<citadel_stronghold*>(GetStronghold("SH_CITADEL_BEOMIR"));
        REQUIRE( keep->Terrain() == TN_CITADEL );
        keep->TotalTroops(500);

        walls battle;
        battle.At(keep->Location());
        battle.PrepareArmies();
        auto garrison = battle.Garrison();
        REQUIRE( garrison != nullptr );

        THEN("they fight as 2,000")
        {
            REQUIRE( keep->DefenceMultiplier() == 4 );
            REQUIRE( garrison->total == 2000 );
        }

        WHEN("the battle leaves 1,001 of the 2,000 standing")
        {
            garrison->total = 1001;
            battle.UpdateStrongholdArmy(garrison);

            THEN("251 men are left in the keep")
            {
                REQUIRE( keep->TotalTroops() == 251 );
                REQUIRE( keep->Lost() == 249 );
            }
        }

        WHEN("the battle leaves only the walls' last share of a man")
        {
            garrison->total = 1;
            battle.UpdateStrongholdArmy(garrison);

            THEN("the keep still holds")
            {
                REQUIRE( keep->TotalTroops() == 1 );
            }
        }

        WHEN("the battle leaves no one")
        {
            garrison->total = 0;
            battle.UpdateStrongholdArmy(garrison);

            THEN("all 500 are lost, and the keep keeps only what any emptied keep does")
            {
                REQUIRE( keep->Lost() == 500 );
                REQUIRE( keep->TotalTroops() == (u32)tme::variables::sv_stronghold_default_empty );
            }
        }
    }

    GIVEN("a castle of the Delve with 500 men")
    {
        auto keep = static_cast<citadel_stronghold*>(GetStronghold("SH_CASTLE_IRON"));
        REQUIRE( keep->Terrain() == TN_CASTLE );
        keep->TotalTroops(500);

        walls battle;
        battle.At(keep->Location());
        battle.PrepareArmies();

        THEN("they fight as 1,500")
        {
            REQUIRE( keep->DefenceMultiplier() == 3 );
            REQUIRE( battle.Garrison()->total == 1500 );
        }
    }
}

SCENARIO("A keep that changes hands is garrisoned as a 1995 castle was, by warriors named for their people")
{
    TMEStep::NewStory();

    GIVEN("a castle of the Long Mountains")
    {
        auto keep = GetStronghold("SH_CASTLE_ERENIM");
        REQUIRE( keep != nullptr );
        REQUIRE( keep->OccupyingRace() == RA_LONG_DWARF );

        THEN("its description names the Long Dwarves who hold it")
        {
            REQUIRE_THAT( tme::mx->text->DescribeStronghold(keep), Catch::Matchers::Contains("of the Long Dwarves") );
        }

        WHEN("Boroth's host takes it")
        {
            keep->MakeChangeSides(RA_DARK_FEY, GetCharacter("CH_BOROTH"));

            THEN("the Dark Fey hold it with a castle's garrison, not what an emptied keep is left with")
            {
                REQUIRE( keep->OccupyingRace() == RA_DARK_FEY );
                REQUIRE( keep->TotalTroops() == 47 );   // the median 1995 castle garrison
                REQUIRE( keep->TotalTroops() != (u32)tme::variables::sv_stronghold_default_empty );
                REQUIRE_THAT( tme::mx->text->DescribeStronghold(keep), Catch::Matchers::Contains("of the Dark Fey") );
            }

            AND_WHEN("your lords win it back")
            {
                keep->MakeChangeSides(RA_FREE, GetCharacter(TMEStep::ch_morkin));

                THEN("the Free hold it with a Citadel castle's garrison, not Lords of Midnight's 200")
                {
                    REQUIRE( keep->OccupyingRace() == RA_FREE );
                    REQUIRE( keep->TotalTroops() == 47 );
                    REQUIRE_THAT( tme::mx->text->DescribeStronghold(keep), Catch::Matchers::Contains("of the Free") );
                }
            }
        }
    }
}

SCENARIO("A keep the Dark Fey own is held by the Free once the Alliance takes it, whatever the taker's race")
{
    TMEStep::NewStory();
    auto maranor = GetStronghold("SH_CITADEL_MARANOR");
    REQUIRE( maranor->Owner()->Race() == RA_DARK_FEY );

    WHEN("a night's battle wins it, which names Luxor as the taker")
    {
        auto luxor = GetCharacter("CH_LUXOR");
        maranor->MakeChangeSides(RA_FREE, luxor);

        THEN("the Free hold it for him, not his own Moonprince race")
        {
            REQUIRE( maranor->OccupyingRace() == RA_FREE );
            REQUIRE( maranor->Occupier() == luxor );
        }
    }

    WHEN("Morkin takes it")
    {
        maranor->MakeChangeSides(RA_FREE, GetCharacter(TMEStep::ch_morkin));

        THEN("the Free hold it")
        {
            REQUIRE( maranor->OccupyingRace() == RA_FREE );
        }
    }
}
