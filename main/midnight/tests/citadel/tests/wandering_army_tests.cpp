//
//  wandering_army_tests.cpp
//  citadel
//
//  Boroth the Wolfheart's host marches the map, takes keeps and fights the lords it finds. Who
//  it counts as an enemy, and who is at war with it, are The Citadel's answers, not Lords of
//  Midnight's: citadel_stronghold, citadel_character and citadel_battle.
//
#include "../../steps/tme_steps.h"

namespace {

    // a keep of some other realm, which Boroth's host can take
    mxstronghold* AKeepOfTheRealms()
    {
        for ( auto stronghold : tme::mx->objStrongholds ) {
            if ( stronghold->OccupyingRace() != RA_DARK_FEY )
                return stronghold;
        }
        return nullptr;
    }

    // one of the Dark Fey's own keeps, which is not at war until the host is in it - not the Dark Citadel, which always is
    mxstronghold* ADarkFeyKeep()
    {
        auto maranor = static_cast<citadel_x*>(tme::mx->scenario)->maranor;
        for ( auto stronghold : tme::mx->objStrongholds ) {
            if ( stronghold->OccupyingRace() == RA_DARK_FEY && stronghold != maranor )
                return stronghold;
        }
        return nullptr;
    }

    mxregiment* AWanderingArmy()
    {
        for ( auto regiment : tme::mx->objRegiments ) {
            if ( regiment->Race() == RA_DARK_FEY && regiment->Total() > 0 )
                return regiment;
        }
        return nullptr;
    }

    // a lord of the realms the night can see, who is neither Dark Fey nor a hostage
    mxcharacter* ALordOfTheRealms()
    {
        for ( auto character : tme::mx->objCharacters ) {
            if ( character->Race() != RA_DARK_FEY && !character->IsPrisoner()
                 && !character->IsDead() && !character->IsHidden() )
                return character;
        }
        return nullptr;
    }

    const mxgridref nowhere = mxgridref(0,0);
}

SCENARIO("Only a keep Boroth's host has taken is held against you")
{
    TMEStep::NewStory();

    auto boroth = GetCharacter("CH_BOROTH");
    REQUIRE( boroth != nullptr );

    GIVEN("one of the Dark Fey's own keeps")
    {
        auto keep = ADarkFeyKeep();
        REQUIRE( keep != nullptr );

        THEN("it is not at war, though the Dark Fey hold it")
        {
            REQUIRE( keep->OccupyingRace() == RA_ENEMY );
            REQUIRE_FALSE( keep->IsEnemy() );
        }
    }

    GIVEN("a keep of one of the realms")
    {
        auto keep = AKeepOfTheRealms();
        REQUIRE( keep != nullptr );
        REQUIRE_FALSE( keep->IsEnemy() );

        WHEN("Boroth's host takes it")
        {
            keep->MakeChangeSides( RA_ENEMY, boroth );

            THEN("it is held against you")
            {
                REQUIRE( keep->Occupier() == boroth );
                REQUIRE( keep->IsEnemy() );
            }
        }
    }
}

SCENARIO("Who is at war with Boroth")
{
    TMEStep::NewStory();

    auto lord = ALordOfTheRealms();
    REQUIRE( lord != nullptr );

    THEN("a lord who has joined you is")
    {
        lord->Flags().Set(cf_recruited);
        REQUIRE( lord->TakesPartInBattle() );
    }

    THEN("a lord who has not joined you, and has no homeland to defend, is not")
    {
        lord->Flags().Reset(cf_recruited);
        static_cast<citadel_character*>(lord)->Purpose(PU_NONE);
        REQUIRE_FALSE( lord->TakesPartInBattle() );
    }

    THEN("a lord of the realms born to defend his homeland is, joined or not (#9)")
    {
        lord->Flags().Reset(cf_recruited);
        static_cast<citadel_character*>(lord)->Purpose(PU_DEFEND_HOMELAND);
        REQUIRE( lord->TakesPartInBattle() );
    }

    THEN("a hostage in the dungeons is not")
    {
        lord->Flags().Set(cf_recruited);
        lord->Flags().Set(cf_prisoner);
        REQUIRE_FALSE( lord->TakesPartInBattle() );
    }

    THEN("Boroth's own Dark Fey are not")
    {
        auto boroth = GetCharacter("CH_BOROTH");
        REQUIRE( boroth != nullptr );
        boroth->Flags().Set(cf_recruited);
        REQUIRE_FALSE( boroth->TakesPartInBattle() );
    }
}

SCENARIO("Your lord can attack a keep Boroth's host has taken")
{
    TMEStep::NewStory();

    auto keep = GetStronghold("SH_CASTLE_MARALAN");
    REQUIRE( keep != nullptr );
    keep->MakeChangeSides(RA_DARK_FEY, GetCharacter("CH_BOROTH"));
    REQUIRE( keep->IsEnemy() );

    GIVEN("one of your lords, out of the dungeons, beside it and facing it")
    {
        auto here = keep->Location();
        auto lord = TMEStep::PlaceLordAt("CH_CORLETH", loc_t(here.x, here.y + 1), DR_NORTH);
        lord->Flags().Reset(cf_dungeon);

        THEN("he is no coward, and the attack goes in")
        {
            REQUIRE( lord->GetLocInfo()->flags.Is(lif_enterbattle) );
            REQUIRE_FALSE( lord->IsCoward() );
            REQUIRE( lord->Cmd_Attack() == MX_OK );
            REQUIRE( lord->Location() == here );
            REQUIRE( lord->IsInBattle() );
        }
    }
}

SCENARIO("A wandering army brings battle only where someone stands against it")
{
    TMEStep::NewStory();

    auto army = AWanderingArmy();
    auto lord = ALordOfTheRealms();
    REQUIRE( army != nullptr );
    REQUIRE( lord != nullptr );

    GIVEN("an army where a lord who has not joined you, and has nothing to defend, stands")
    {
        lord->Flags().Reset(cf_recruited);
        static_cast<citadel_character*>(lord)->Purpose(PU_NONE);
        lord->Location( army->Location() );
        lord->battleloc = nowhere;

        WHEN("the night passes over them")
        {
            tme::mx->battle->ProcessLocation( army->Location() );

            THEN("it passes him by")
            {
                REQUIRE( lord->battleloc == nowhere );
                REQUIRE( !lord->IsInBattle() );
            }
        }

        AND_GIVEN("that he was born to defend his homeland")
        {
            static_cast<citadel_character*>(lord)->Purpose(PU_DEFEND_HOMELAND);

            WHEN("the night passes over them")
            {
                tme::mx->battle->ProcessLocation( army->Location() );

                THEN("he stands against it")
                {
                    REQUIRE( lord->IsInBattle() );
                }
            }
        }

        AND_GIVEN("that he has joined you")
        {
            lord->Flags().Set(cf_recruited);

            WHEN("the night passes over them")
            {
                tme::mx->battle->ProcessLocation( army->Location() );

                THEN("battle is joined")
                {
                    REQUIRE( lord->IsInBattle() );
                }
            }
        }
    }
}

SCENARIO("A lord of the Dark Fey stands with Boroth's host when it is fought, and fights for it")
{
    TMEStep::NewStory();

    auto army = AWanderingArmy();
    REQUIRE( army != nullptr );
    auto here = army->Location();
    auto fey = GetCharacter("CH_YRGRETH");
    fey->Location(here);
    fey->battleloc = nowhere;
    fey->battleslew = 0;
    auto lord = GetCharacter("CH_CORLETH");
    lord->Flags().Reset(cf_dungeon);

    WHEN("no one stands against the host")
    {
        tme::mx->battle->ProcessLocation(here);

        THEN("he is no reason for a battle")
        {
            REQUIRE( fey->battleloc == nowhere );
            REQUIRE_FALSE( fey->IsInBattle() );
        }
    }

    WHEN("your lord stands against it with no men of his own")
    {
        lord->Location(here);
        lord->warriors.Total(0);
        lord->riders.Total(0);
        tme::mx->battle->ProcessLocation(here);

        THEN("he fights, and does not turn on the host for want of yours")
        {
            REQUIRE( fey->IsInBattle() );
            REQUIRE( fey->battleslew == 0 );
        }
    }

    WHEN("your lord's army cuts the host down")
    {
        army->Total(5);
        fey->warriors.Total(0);
        lord->Location(here);
        lord->warriors.Total(3000);
        tme::mx->battle->ProcessLocation(here);

        THEN("your lord has won, and he has lost: fled the field, or fallen")
        {
            REQUIRE( lord->Flags().Is(cf_wonbattle) );
            REQUIRE_FALSE( fey->Flags().Is(cf_wonbattle) );
            REQUIRE( ( fey->IsDead() || fey->Location() != here ) );
        }
    }
}
