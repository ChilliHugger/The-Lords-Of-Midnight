//
//  terrain_tests.cpp
//  citadel
//
#include "../../steps/tme_steps.h"
#include "../../steps/map_steps.h"
#include "../../../Source/system/helpmanager.h"
#include "../../../Source/tme/baseinc/regiment_turn_processor.h"
#include "../../../Source/tme/scenarios/citadel/citadel_processor_quest.h"

#include <filesystem>
#include <fstream>
#include <set>

SCENARIO("Every terrain on the Citadel's map has a name and a help text")
{
    TMEStep::NewStory();

    std::set<mxterrain_t> used;
    auto size = tme::mx->gamemap->Size();
    for ( s32 y=0; y<size.cy; y++ )
        for ( s32 x=0; x<size.cx; x++ )
            used.insert( (mxterrain_t)tme::mx->gamemap->GetAt(mxgridref(x,y)).terrain );

    REQUIRE( used.count(TN_FOOTHILLS_MOUNTAIN) == 1 );
    REQUIRE( used.count(TN_HILLS_CRAGGY) == 1 );
    REQUIRE( used.count(TN_FOOTHILLS_HILLS) == 1 );
    REQUIRE( used.count(TN_DOCK) == 1 );

    helpmanager help;
    for ( auto terrain : used ) {
        INFO( "terrain " << (int)terrain );
        REQUIRE( !tme::mx->TerrainById(terrain)->Name().empty() );
        REQUIRE_FALSE( help.isShown((helpid_t)(HELP_NONE+1+(int)terrain)) ); // true when there is no text
    }
}

SCENARIO("The Citadel's hills cost a march what the downs of Midnight cost")
{
    TMEStep::NewStory();
    auto cost = [](mxrace_t race, mxterrain_t terrain) { return tme::mx->scenario->TerrainMovementModifier(race, terrain); };

    for ( auto terrain : { TN_DOWNS3, TN_HILLS3, TN_FOOTHILLS, TN_FOOTHILLS_MOUNTAIN, TN_HILLS_CRAGGY, TN_FOOTHILLS_HILLS } ) {
        INFO( "terrain " << (int)terrain );
        REQUIRE( cost(RA_FREE, terrain) == 1 );
        REQUIRE( cost(RA_ENEMY, terrain) == 0 );
    }

    REQUIRE( cost(RA_FREE, TN_ICY_MOUNTAIN) == 4 );
    REQUIRE( cost(RA_FREE, TN_PLAINS3) == 0 );
}

SCENARIO("Rivers and marshes slow a lord down but a dock does not")
{
    TMEStep::NewStory();
    auto lord = GetCharacter("CH_RORTHRON");

    // an open plain, turned into each terrain in turn
    auto timeToEnter = [&](mxterrain_t terrain) {
        TMEStep::PlaceLordAt("CH_RORTHRON", loc_t(100,100), DR_EAST);
        MapStep::ResetLocation(loc_t(101,100), terrain);
        auto before = (s32)lord->time;
        REQUIRE( lord->Cmd_MoveForward() == MX_OK );
        REQUIRE( lord->Location() == mxgridref(101,100) );
        return before - (s32)lord->time;
    };

    auto plain = timeToEnter(TN_PLAINS3);
    REQUIRE( timeToEnter(TN_RIVER) == plain + 4 );
    REQUIRE( timeToEnter(TN_MARSH) == plain + 3 );
    REQUIRE( timeToEnter(TN_DOCK) == plain );
}

SCENARIO("No lord walks into a lake, a bay or the sea")
{
    TMEStep::NewStory();

    // an open plain with each terrain in turn ahead of him
    auto walkInto = [](mxterrain_t terrain, mxterrain_t from = TN_PLAINS3) {
        auto lord = TMEStep::PlaceLordAt("CH_RORTHRON", loc_t(100,100), DR_EAST);
        MapStep::ResetLocation(loc_t(100,100), from);
        MapStep::ResetLocation(loc_t(101,100), terrain);
        auto moved = lord->Cmd_MoveForward() == MX_OK;
        REQUIRE( lord->Location() == mxgridref(moved ? 101 : 100, 100) );
        return moved;
    };

    for ( auto terrain : { TN_LAKE, TN_LAKE3, TN_BAY, TN_SEA } ) {
        INFO( "terrain " << (int)terrain );
        REQUIRE_FALSE( walkInto(terrain) );
    }

    THEN("rivers, marshes, docks and the shore of a lake are open to him")
    {
        for ( auto terrain : { TN_RIVER, TN_MARSH, TN_DOCK, TN_LAKELAND } )
            REQUIRE( walkInto(terrain) );
    }

    THEN("a lord an older story left on the water can walk ashore")
    {
        REQUIRE( walkInto(TN_SEA, TN_SEA) );
        REQUIRE( walkInto(TN_PLAINS3, TN_SEA) );
    }
}

SCENARIO("A ferry carries a lord between two docks that face each other")
{
    TMEStep::NewStory();
    auto lord = GetCharacter("CH_RORTHRON");
    auto standAt = [&](mxgridref dock, mxdir_t looking) {
        lord->Location(dock);
        lord->looking = looking;
        lord->time = (mxtime_t)sv_time_dawn;
        lord->energy = 100;
    };

    mxgridref mainland(211,84), arungor(215,88), northshore(37,59), immiel(44,66);

    THEN("he sails to Arungor and back, and it takes longer than a step")
    {
        standAt(mainland, DR_SOUTHEAST);
        REQUIRE( tme::mx->scenario->FindLookingTowards(mainland, DR_SOUTHEAST) == arungor );
        REQUIRE( lord->Cmd_MoveForward() == MX_OK );
        REQUIRE( lord->Location() == arungor );
        REQUIRE( (s32)lord->time == sv_time_dawn - 6 - 3 );

        standAt(arungor, DR_NORTHWEST);
        REQUIRE( lord->Cmd_MoveForward() == MX_OK );
        REQUIRE( lord->Location() == mainland );
    }

    THEN("he sails to Immiel and back")
    {
        standAt(northshore, DR_SOUTHEAST);
        REQUIRE( lord->Cmd_MoveForward() == MX_OK );
        REQUIRE( lord->Location() == immiel );

        standAt(immiel, DR_NORTHWEST);
        REQUIRE( lord->Cmd_MoveForward() == MX_OK );
        REQUIRE( lord->Location() == northshore );
    }

    THEN("his followers sail with him")
    {
        TMEStep::LordHasFollowers("CH_RORTHRON", { "CH_LUXOR" });
        standAt(mainland, DR_SOUTHEAST);
        GetCharacter("CH_LUXOR")->Location(mainland);
        GetCharacter("CH_LUXOR")->time = (mxtime_t)sv_time_dawn;
        REQUIRE( lord->Cmd_MoveForward() == MX_OK );
        REQUIRE( GetCharacter("CH_LUXOR")->Location() == arungor );
    }

    THEN("no ferry sails where no dock faces him, or the far one is too far")
    {
        standAt(mainland, DR_EAST);
        REQUIRE( lord->Cmd_MoveForward() == MX_FAILED );

        REQUIRE( tme::mx->gamemap->GetAt(mxgridref(78,217)).terrain == TN_DOCK );
        standAt(mxgridref(78,179), DR_SOUTH);
        REQUIRE( lord->Cmd_MoveForward() == MX_FAILED );
    }

    THEN("an army on the far dock has to be fought")
    {
        TMEStep::RegimentAtLocation(arungor);
        standAt(mainland, DR_SOUTHEAST);
        REQUIRE( lord->GetLocInfo()->flags.Is(lif_enterbattle) );
        REQUIRE( lord->Cmd_MoveForward() == MX_FAILED );
    }
}

SCENARIO("Computer lords and Boroth's armies take the ferry")
{
    TMEStep::NewStory();
    auto citadel = static_cast<citadel_x*>(tme::mx->scenario);
    auto ashnar = GetStronghold("SH_CITADEL_ASHNAR")->Location();
    mxgridref mainland(211,84), arungor(215,88), step;

    THEN("an army sails to Arungor on its way to Ashnar, and back again, in a night")
    {
        auto regiment = tme::mx->objRegiments[0];
        regiment->Total(1000);
        regiment->Location(mainland);
        REQUIRE( citadel->RegimentStep(regiment, ashnar, step) );
        REQUIRE( step == arungor );

        const auto& costs = citadel->StepsFrom(ashnar, regiment);
        auto width = tme::mx->gamemap->Size().cx;
        auto rinfo = tme::mx->RaceById(regiment->Race());
        REQUIRE( costs[mainland.y * width + mainland.x] - costs[arungor.y * width + arungor.x]
                 == (s32)rinfo->InitialMovementValue() + rinfo->DiagonalMovementModifier() + 3 );

        regiment->Orders(OD_GOTO);
        regiment->TargetId(mxentity::SafeIdt(GetStronghold("SH_CITADEL_ASHNAR")));
        regiment->Delay(0);
        tme::mx->gamemap->SetLocationSpecial(ashnar, TRUE);     // the night marks every keep
        RegimentTurnProcessor().Process(regiment);
        REQUIRE( regiment->Location() != mainland );
        REQUIRE( citadel->StepsFrom(ashnar, regiment)[regiment->Location().y * width + regiment->Location().x]
                 <= costs[arungor.y * width + arungor.x] );

        regiment->Location(arungor);
        REQUIRE( citadel->RegimentStep(regiment, GetStronghold("SH_CITADEL_MARANOR")->Location(), step) );
        REQUIRE( step == mainland );
    }

    THEN("a computer lord sails to Ashnar on his quest")
    {
        auto lord = static_cast<citadel_character*>(GetCharacter("CH_ANDERLANE"));
        REQUIRE( lord != nullptr );
        lord->Location(mainland);
        lord->time = (mxtime_t)sv_time_dawn;
        lord->energy = 127;
        REQUIRE( citadel->Reachable(lord, mainland, ashnar) );
        lord->AssignQuest(QS_GOTO, mxentity::SafeIdt(GetStronghold("SH_CITADEL_ASHNAR")));
        citadel_quest_processor().Process(lord);
        const auto& costs = citadel->StepsFrom(ashnar, lord);
        auto width = tme::mx->gamemap->Size().cx;
        REQUIRE( costs[lord->Location().y * width + lord->Location().x] <= costs[arungor.y * width + arungor.x] );
    }
}

SCENARIO("Luxor pays for his steps like any other lord")
{
    TMEStep::NewStory();

    THEN("the same step costs him the same time and energy as Rorthron, riding or on foot")
    {
        for ( bool riding : { true, false } ) {
            CAPTURE( riding );
            std::vector<std::pair<s32,s32>> spent;
            for ( auto name : { "CH_LUXOR", "CH_RORTHRON" } ) {
                auto lord = GetCharacter(name);
                lord->Location(mxgridref(60,100));
                lord->looking = DR_EAST;
                lord->time = (mxtime_t)sv_time_dawn;
                lord->energy = 100;
                if ( riding ) lord->Flags().Set(cf_riding); else lord->Flags().Reset(cf_riding);
                REQUIRE( lord->Cmd_MoveForward() == MX_OK );
                spent.push_back({ sv_time_dawn - (s32)lord->time, 100 - (s32)lord->energy });
            }
            REQUIRE( spent[0].first > 0 );
            REQUIRE( spent[0] == spent[1] );
        }
    }

    THEN("no lord in the story belongs to a race that walks for free")
    {
        for ( auto c : tme::mx->objCharacters ) {
            CAPTURE( c->Symbol() );
            REQUIRE( tme::mx->RaceById(static_cast<mxcharacter*>(c)->Race())->MovementMax() > 0 );
        }
    }
}

SCENARIO("Help already seen in an older story stays seen")
{
    auto folder = std::filesystem::path( moonring::mikesingleton()->stories->getFolder(99) );
    std::filesystem::create_directories(folder);

    // version 2 had no ids for the last five terrains
    const s32 saved[] = { 2, 2, HELP_TN_LAKE3, HELP_THINKING-5 };
    std::ofstream(folder / "help", std::ios::binary).write((const char*)saved, sizeof(saved));

    helpmanager help;
    help.InjectMoonRing(moonring::mikesingleton());
    auto loaded = help.Load(99);
    std::filesystem::remove_all(folder);

    REQUIRE( loaded );
    REQUIRE( help.isShown(HELP_TN_LAKE3) );
    REQUIRE( help.isShown(HELP_THINKING) );
    REQUIRE_FALSE( help.isShown(HELP_TN_DOCK) );
    REQUIRE_FALSE( help.isShown(HELP_OVERVIEW_MAP) );
}
