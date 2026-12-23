//
//  garrison_tests.cpp
//  citadel
//
#include "../../steps/tme_steps.h"
#include "../../../Source/tme/scenarios/citadel/citadel_processor_battle.h"

#include <filesystem>
#include <map>
#include <vector>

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

    citadel_stronghold* Corelay ()
    {
        return static_cast<citadel_stronghold*>(GetStronghold("SH_CASTLE_CORELAY"));
    }

    // one of yours, at Corelay with this many men
    citadel_character* LordAtCorelay ( LPCSTR name, u32 men )
    {
        TMEStep::LordIsRecruited(name);
        auto lord = static_cast<citadel_character*>(GetCharacter(name));
        lord->loyalty = RA_FREE;
        lord->Location(Corelay()->Location());
        lord->warriors.Total(men);
        return lord;
    }

    std::map<mxrace_t, u32> Peoples ( const std::vector<company_t>& companies )
    {
        std::map<mxrace_t, u32> peoples;
        for ( const auto& company : companies )
            peoples[company.race] = company.total;
        return peoples;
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

        THEN("he may not post his own men there, nor raise Giants to march beside them")
        {
            auto info = lord->GetLocInfo();
            REQUIRE_FALSE( info->flags.Is(lif_guardmen) );
            REQUIRE_FALSE( info->flags.Is(lif_recruitmen) );
        }

        WHEN("he has no men with him")
        {
            lord->warriors.Total(0);
            REQUIRE( lord->GetLocInfo()->flags.Is(lif_recruitmen) );
            REQUIRE( lord->Cmd_RecruitMen(keep) == MX_OK );

            THEN("he raises Giants, and may post those back")
            {
                REQUIRE( lord->ArmyRace() == RA_BLOODMARCH_GIANT );
                REQUIRE( lord->warriors.Total() == 10 );
                REQUIRE( lord->GetLocInfo()->flags.Is(lif_guardmen) );
            }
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

SCENARIO("Men are raised and posted ten at a time, and the last few with them")
{
    TMEStep::NewStory();
    auto keep = Corelay();
    keep->TotalTroops(25);
    auto lord = LordAtCorelay("CH_ARALETH", 0);

    WHEN("he raises men until there are none")
    {
        std::vector<u32> raised;
        while ( lord->GetLocInfo()->flags.Is(lif_recruitmen) ) {
            REQUIRE( lord->Cmd_RecruitMen(keep) == MX_OK );
            raised.push_back(lord->warriors.Total());
        }

        THEN("they come in tens, then the last five, and the keep is empty")
        {
            REQUIRE( raised == std::vector<u32>{ 10, 20, 25 } );
            REQUIRE( keep->TotalTroops() == 0 );
        }

        AND_WHEN("he posts them again")
        {
            while ( lord->GetLocInfo()->flags.Is(lif_guardmen) )
                REQUIRE( lord->Cmd_PostMen(keep) == MX_OK );

            THEN("all go back, and the last message counts the five")
            {
                REQUIRE( lord->warriors.Total() == 0 );
                REQUIRE( keep->TotalTroops() == 25 );
                REQUIRE_THAT( TME_LastActionMsg(), Catch::Matchers::Contains("has placed five warriors of the Free on guard") );
            }
        }
    }

    WHEN("his army has room for fewer than ten")
    {
        lord->warriors.Total((u32)tme::variables::sv_character_max_warriors - 4);
        REQUIRE( lord->Cmd_RecruitMen(keep) == MX_OK );

        THEN("he takes four")
        {
            REQUIRE( lord->warriors.Total() == (u32)tme::variables::sv_character_max_warriors );
            REQUIRE( keep->TotalTroops() == 21 );
            REQUIRE_FALSE( lord->GetLocInfo()->flags.Is(lif_recruitmen) );
        }
    }

    WHEN("the keep has room for fewer than ten")
    {
        lord->warriors.Total(50);
        keep->TotalTroops(keep->MaxTroops() - 3);
        REQUIRE( lord->Cmd_PostMen(keep) == MX_OK );

        THEN("it takes three")
        {
            REQUIRE( lord->warriors.Total() == 47 );
            REQUIRE( keep->TotalTroops() == keep->MaxTroops() );
            REQUIRE_FALSE( lord->GetLocInfo()->flags.Is(lif_guardmen) );
        }
    }
}

SCENARIO("Several peoples share a keep, and a lord with no men chooses whom he raises")
{
    TMEStep::NewStory();
    auto keep = Corelay();
    keep->TotalTroops(40);

    GIVEN("a lord of the Kith who posts his thirty men at Corelay, among forty of the Free")
    {
        auto kith = LordAtCorelay(ALordOf(RA_KITH)->Symbol().c_str(), 30);
        REQUIRE( kith->ArmyRace() == RA_KITH );
        while ( kith->GetLocInfo()->flags.Is(lif_guardmen) )
            kith->Cmd_PostMen(keep);

        THEN("both peoples stand there, and the keep says so")
        {
            REQUIRE( keep->TotalTroops() == 70 );
            REQUIRE( Peoples(keep->Garrison()) == std::map<mxrace_t, u32>{ { RA_FREE, 40 }, { RA_KITH, 30 } } );
            REQUIRE_THAT( tme::mx->text->DescribeStronghold(keep), Catch::Matchers::Contains("holds forty warriors of the Free and thirty warriors of the Kith.") );
        }

        THEN("with no men left he may choose either, and leads the people he chose")
        {
            REQUIRE( Peoples(keep->RecruitsFor(kith)).size() == 2 );
            REQUIRE( kith->ChooseRecruits(keep, RA_FREE) );
            REQUIRE( kith->Cmd_RecruitMen(keep) == MX_OK );
            REQUIRE( Peoples(keep->Garrison()) == std::map<mxrace_t, u32>{ { RA_FREE, 30 }, { RA_KITH, 30 } } );
            REQUIRE( kith->ArmyRace() == RA_FREE );
            REQUIRE_THAT( TME_LastActionMsg(), Catch::Matchers::Contains("has recruited ten warriors of the Free") );
            REQUIRE_THAT( TME_LastActionMsg(), Catch::Matchers::Contains("commands ten warriors of the Free") );

            AND_THEN("he can raise only them while he has them")
            {
                REQUIRE_FALSE( kith->ChooseRecruits(keep, RA_KITH) );
                REQUIRE( Peoples(keep->RecruitsFor(kith)) == std::map<mxrace_t, u32>{ { RA_FREE, 30 } } );
            }
        }

        THEN("the screens are told the same, and choose the same way")
        {
            TMEStep::SetCurrentLord(kith->Symbol());
            std::vector<company_t> recruits;
            REQUIRE( Character_Recruits(TME_CurrentCharacter(), recruits) == 2 );
            REQUIRE( Peoples(recruits) == Peoples(keep->RecruitsFor(kith)) );
            REQUIRE_FALSE( Character_ChooseRecruits(TME_CurrentCharacter(), RA_ELDRIN) );
            REQUIRE( Character_ChooseRecruits(TME_CurrentCharacter(), RA_KITH) );
            REQUIRE( Character_RecruitMen(TME_CurrentCharacter()) );
            REQUIRE( kith->ArmyRace() == RA_KITH );
            REQUIRE( kith->warriors.Total() == 10 );
        }

        THEN("a people that feuds with either is turned away")
        {
            auto uskarg = LordAtCorelay(ALordOf(RA_USKARG)->Symbol().c_str(), 50);
            REQUIRE_FALSE( uskarg->GetLocInfo()->flags.Is(lif_guardmen) );
        }

        THEN("Morkin can raise the Kith while Luxor is held, but not the Free")
        {
            auto morkin = LordAtCorelay(TMEStep::ch_morkin, 0);
            REQUIRE( Peoples(keep->RecruitsFor(morkin)) == std::map<mxrace_t, u32>{ { RA_KITH, 30 } } );
            GetCharacter("CH_LUXOR")->Flags().Reset(cf_prisoner);
            REQUIRE( Peoples(keep->RecruitsFor(morkin)).size() == 2 );
        }

        THEN("new men gather each night for its holder alone")
        {
            keep->Gather();
            REQUIRE( Peoples(keep->Garrison()) == std::map<mxrace_t, u32>{ { RA_FREE, 40 + keep->Respawn() }, { RA_KITH, 30 } } );
        }

        THEN("when it falls, none of them are left")
        {
            keep->MakeChangeSides(RA_DARK_FEY, GetCharacter("CH_BOROTH"));
            REQUIRE( Peoples(keep->Garrison()) == std::map<mxrace_t, u32>{ { RA_DARK_FEY, keep->TotalTroops() } } );
        }
    }

    GIVEN("eight peoples in one keep")
    {
        for ( auto people : { RA_KITH, RA_ATHELING, RA_LONG_DWARF, RA_DRAGONLORD, RA_HIGH_FEY, RA_DAWN_FEY, RA_GOLDEN_FEY } )
            keep->Add(people, UT_WARRIORS, 10);
        REQUIRE( keep->Garrison().size() == 8 );

        THEN("a ninth is turned away, though no one there feuds with it, and a people already there is not")
        {
            auto lord = LordAtCorelay("CH_ARALETH", 10);
            auto others = LordAtCorelay(ALordOf(RA_BLOODMARCH_GIANT)->Symbol().c_str(), 10);
            keep->Remove(RA_DRAGONLORD, UT_WARRIORS, 10);
            REQUIRE( others->GetLocInfo()->flags.Is(lif_guardmen) );
            keep->Add(RA_CORSAIRS, UT_WARRIORS, 10);
            REQUIRE( keep->Garrison().size() == 8 );
            REQUIRE_FALSE( others->GetLocInfo()->flags.Is(lif_guardmen) );
            REQUIRE( lord->GetLocInfo()->flags.Is(lif_guardmen) );
        }
    }
}

SCENARIO("A lord raises men at a keep on his side or his own people's, and nowhere else")
{
    TMEStep::NewStory();
    auto kithkeep = static_cast<citadel_stronghold*>(GetStronghold("SH_CITADEL_ERIFEL"));
    REQUIRE( kithkeep->Allegiance() == RA_KITH );

    auto free = LordAtCorelay("CH_ARALETH", 0);
    auto kith = LordAtCorelay(ALordOf(RA_KITH)->Symbol().c_str(), 0);
    for ( auto lord : { free, kith } )
        lord->Location(kithkeep->Location());

    REQUIRE_FALSE( free->GetLocInfo()->flags.Is(lif_recruitmen) );
    REQUIRE( kith->GetLocInfo()->flags.Is(lif_recruitmen) );

    WHEN("its king joins you")
    {
        kithkeep->Occupier()->loyalty = RA_FREE;

        THEN("any of your lords may")
        {
            REQUIRE( free->GetLocInfo()->flags.Is(lif_recruitmen) );
        }
    }
}

SCENARIO("A mixed garrison shares its battle losses, and no people gains by them")
{
    TMEStep::NewStory();
    auto keep = static_cast<citadel_stronghold*>(GetStronghold("SH_CITADEL_BEOMIR"));
    auto holder = keep->OccupyingRace();
    keep->TotalTroops(300);
    keep->Add(RA_FREE, UT_WARRIORS, 150);
    keep->Add(RA_GOLDEN_FEY, UT_WARRIORS, 50);
    auto before = Peoples(keep->Garrison());
    REQUIRE( before.size() == 3 );

    WHEN("half of them fall")
    {
        walls battle;
        battle.At(keep->Location());
        battle.PrepareArmies();
        auto garrison = battle.Garrison();
        garrison->total = 1000;
        battle.UpdateStrongholdArmy(garrison);

        THEN("half of each are left")
        {
            REQUIRE( Peoples(keep->Garrison()) == std::map<mxrace_t, u32>{ { holder, 150 }, { RA_FREE, 75 }, { RA_GOLDEN_FEY, 25 } } );
        }
    }

    THEN("however many fall, the shares add up")
    {
        for ( u32 left = 499; left > 0; left-- ) {
            auto was = Peoples(keep->Garrison());
            auto total = keep->TotalTroops();
            keep->TotalTroops(left);
            keep->ShareLosses(total);
            u32 sum = 0;
            for ( auto [people, men] : Peoples(keep->Garrison()) ) {
                REQUIRE( men <= was[people] );
                sum += men;
            }
            REQUIRE( sum == left );
        }
    }
}

SCENARIO("Who stands in a garrison, and whose men a lord leads, survive a saved game")
{
    TMEStep::NewStory();
    Corelay()->Add(RA_KITH, UT_WARRIORS, 30);
    auto lord = LordAtCorelay("CH_ARALETH", 0);
    REQUIRE( lord->ChooseRecruits(Corelay(), RA_KITH) );
    REQUIRE( lord->Cmd_RecruitMen(Corelay()) == MX_OK );
    auto before = Peoples(Corelay()->Garrison());

    auto path = (std::filesystem::temp_directory_path() / "garrison_tests.sav").string();
    REQUIRE( tme::mx->SaveGame(path, nullptr) == MX_OK );
    Corelay()->Remove(RA_KITH, UT_WARRIORS, 20);
    auto result = tme::mx->LoadGame(path, nullptr);
    std::filesystem::remove(path);

    REQUIRE( result == MX_OK );
    REQUIRE( before.at(RA_KITH) == 20 );
    REQUIRE( Peoples(Corelay()->Garrison()) == before );
    REQUIRE( GetCharacter("CH_ARALETH")->ArmyRace() == RA_KITH );
}

SCENARIO("Every army begins the story as rested as its lord")
{
    TMEStep::NewStory();
    for ( auto lord : tme::mx->objCharacters ) {
        INFO( lord->Symbol() );
        REQUIRE( lord->energy == (u32)tme::variables::sv_energy_max );
        REQUIRE( lord->warriors.Energy() == lord->energy );
        REQUIRE( lord->riders.Energy() == lord->energy );
    }
    REQUIRE_THAT( tme::mx->text->DescribeCharacterArmy(GetCharacter(TMEStep::ch_morkin)), !Catch::Matchers::Contains("cannot continue") );

    WHEN("a lord with no men raises some that day")
    {
        auto lord = LordAtCorelay("CH_RORTHRON", 0);
        Corelay()->TotalTroops(100);
        REQUIRE( lord->Cmd_RecruitMen(Corelay()) == MX_OK );

        THEN("they are fresh too")
        {
            REQUIRE( lord->warriors.Total() == 10 );
            REQUIRE_THAT( TME_LastActionMsg(), !Catch::Matchers::Contains("tired") );
        }
    }
}
