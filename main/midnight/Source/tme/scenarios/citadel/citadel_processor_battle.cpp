/*
 * FILE:    citadel_processor_battle.cpp
 *
 * PROJECT: citadel
 *
 * PURPOSE: The Citadel's battle, which is Lords of Midnight's with the bystanders left out.
 *
 */

#include "../../baseinc/tme_internal.h"
#include "citadel_processor_battle.h"

#include <memory>
#include <vector>

#if defined(_CITADEL_)
namespace tme {

//
// Is anyone here to stand against Boroth's host? A garrison counts even when it has been emptied -
// that is how an undefended keep falls - but a lord who takes no part does not, and nor do his
// men. Without this, a place holding only the enemy and bystanders (the Dark Fey keeps, and the
// dungeons of Maranor) announced a battle every night.
//
bool citadel_battle::HasDefenders() const
{
    if ( !lom_battle::HasDefenders() )
        return false;

    for ( auto army : info->armies ) {
        if ( army->race != RA_ENEMY && TakesPart(army) )
            return true;
    }

    for ( auto character : info->objCharacters ) {
        if ( character->Race() != RA_ENEMY && TakesPart(character) )
            return true;
    }

    return false;
}

bool citadel_battle::TakesPart ( const mxarmy* army ) const
{
    return army->armytype != AT_CHARACTER
        || TakesPart(static_cast<const mxcharacter*>(army->parent));
}

bool citadel_battle::TakesPart ( const mxcharacter* character ) const
{
    if ( character->Race() == RA_ENEMY )
        return character->mxcharacter::TakesPartInBattle() && !character->IsPrisoner() && !character->IsInDungeon();
    return character->TakesPartInBattle();
}

bool citadel_battle::MakeFriendOrFoeList ( const mxcharacter* character )
{
    auto both = lom_battle::MakeFriendOrFoeList(character);
    if ( character != nullptr && character->Race() == RA_ENEMY )
        std::swap(friends, foes);
    return both;
}

void citadel_battle::UpdateCharacters ()
{
    for ( auto character : info->objCharacters ) {
        CONTINUE_IF( !TakesPart(character) );
        CharacterLosesEnergy(character);

        auto result = status;
        if ( character->Race() == RA_ENEMY && status == BA_FRIEND )
            result = BA_FOE;
        else if ( character->Race() == RA_ENEMY && status == BA_FOE )
            result = BA_FRIEND;

        if ( result == BA_CONTINUES )
            CharacterContinuesBattle(character);
        else if ( result == BA_FRIEND )
            CharacterWinsBattle(character);
        else if ( result == BA_FOE )
            CharacterLosesBattle(character);
    }
}

static u32 Walls ( const mxarmy* army )
{
    return static_cast<const citadel_stronghold*>(army->parent)->DefenceMultiplier();
}

void citadel_battle::PrepareArmies()
{
    for ( auto army : info->armies ) {
        if ( army->armytype == AT_STRONGHOLD )
            army->total *= Walls(army);
    }
}

void citadel_battle::UpdateStrongholdArmy ( mxarmy* army )
{
    auto walls = Walls(army);
    army->total = (army->total + walls - 1) / walls;

    auto keep = static_cast<citadel_stronghold*>(army->parent);
    auto before = keep->TotalTroops();
    lom_battle::UpdateStrongholdArmy(army);
    keep->ShareLosses(before);
}

mxcharacter* citadel_battle::Liberator() const
{
    mxcharacter* lord = nullptr;
    for ( auto character : info->objCharacters ) {
        CONTINUE_IF( !TakesPart(character) || character->Race() == RA_ENEMY );
        if ( character->IsRecruited() )
            return lom_battle::Liberator();
        if ( lord == nullptr )
            lord = character;
    }
    return lord != nullptr ? lord : lom_battle::Liberator();
}

void citadel_battle::Enlist ( side_t& side, u32 total, mxunit_t type, s32 success )
{
    if ( total == 0 )
        return;
    auto army = new mxarmy();
    army->armytype = AT_CHARACTER;
    army->parent = side.lord;
    army->race = side.lord->Race();
    army->type = type;
    army->total = total;
    army->success = success;
    army->killed = 0;
    army->loyalto = side.lord->NormalisedLoyalty();
    side.armies.emplace_back(army);
    side.standing.push_back(army);
}

citadel_battle::side_t citadel_battle::Muster ( mxcharacter* lord )
{
    side_t side { lord, {}, {} };
    auto info = lord->GetLocInfo();
    Enlist(side, lord->warriors.Total(), UT_WARRIORS, lord->warriors.BattleSuccess(*info, lord));
    Enlist(side, lord->riders.Total(), UT_RIDERS, lord->riders.BattleSuccess(*info, lord));
    return side;
}

void citadel_battle::Strike ( side_t& from, side_t& at )
{
    if ( from.lord != nullptr )
        from.lord->battleslew += Fight(from.lord->FightStrength(), from.lord->energy + 128, at.standing);
    for ( auto& army : from.armies ) {
        if ( army->total )
            army->killed += Fight(army->total / 5, army->success, at.standing);
    }
}

void citadel_battle::Duel ( mxcharacter* attacker, mxcharacter* defender )
{
    CITADEL_SCENARIO(DeclareWar(defender->NormalisedLoyalty(), attacker->NormalisedLoyalty()));

    auto a = Muster(attacker);
    auto d = Muster(defender);

    for ( auto lord : { attacker, defender } ) {
        lord->EnterBattle();
        lord->battleloc = defender->Location();
    }

    Strike(a, d);
    Strike(d, a);

    for ( auto side : { &a, &d } ) {
        for ( auto& army : side->armies )
            UpdateCharacterArmy(army.get());
        CharacterLosesEnergy(side->lord);
    }

    mxcharacter* loser = nullptr;
    if ( !a.standing.empty() && d.standing.empty() )
        loser = defender;
    else if ( a.standing.empty() && !d.standing.empty() )
        loser = attacker;
    else if ( a.standing.empty() && d.standing.empty() ) {
        auto might = attacker->FightStrength() + defender->FightStrength();
        loser = might == 0 || mxrandom(0, (int)might - 1) < (int)attacker->FightStrength() ? defender : attacker;
    }

    if ( loser == nullptr ) {
        CharacterContinuesBattle(attacker);
        CharacterContinuesBattle(defender);
    } else {
        CharacterWinsBattle(loser == attacker ? defender : attacker);
        CharacterLosesBattle(loser);
    }

    Announce(defender->Location());
}

bool citadel_battle::Siege ( mxcharacter* attacker, citadel_stronghold* keep )
{
    if ( sieged )
        return false;
    sieged = true;

    CITADEL_SCENARIO(DeclareWar(keep->Allegiance(), attacker->NormalisedLoyalty()));

    auto ruler = keep->Occupier();
    auto defends = ruler != nullptr && ruler != attacker && ruler->IsAlive() && !ruler->IsPrisoner()
        && ruler->Location() == keep->Location();
    auto a = Muster(attacker);
    auto d = defends ? Muster(ruler) : side_t { nullptr, {}, {} };

    auto walls = keep->DefenceMultiplier();
    auto garrison = new mxarmy();
    garrison->armytype = AT_STRONGHOLD;
    garrison->parent = keep;
    garrison->race = keep->OccupyingRace();
    garrison->type = keep->Type();
    garrison->total = keep->TotalTroops() * walls;
    garrison->success = keep->BattleSuccess(*attacker->GetLocInfo());
    garrison->killed = 0;
    garrison->loyalto = keep->Allegiance();
    d.armies.emplace_back(garrison);
    if ( garrison->total > 0 )
        d.standing.push_back(garrison);

    attacker->EnterBattle();
    attacker->battleloc = keep->Location();
    if ( defends ) {
        ruler->EnterBattle();
        ruler->battleloc = keep->Location();
    }

    Strike(a, d);
    Strike(d, a);

    for ( auto side : { &a, &d } ) {
        for ( auto& army : side->armies ) {
            if ( army->armytype == AT_CHARACTER )
                UpdateCharacterArmy(army.get());
        }
        if ( side->lord != nullptr )
            CharacterLosesEnergy(side->lord);
    }
    auto left = ( garrison->total + walls - 1 ) / walls;
    auto before = keep->TotalTroops();
    keep->Lost(before - left);
    keep->TotalTroops(left);
    keep->ShareLosses(before);
    keep->Killed(garrison->killed);

    auto stands = !a.standing.empty();
    auto holds = !d.standing.empty();
    if ( stands && holds ) {
        CharacterContinuesBattle(attacker);
        if ( defends )
            CharacterContinuesBattle(ruler);
    } else {
        auto won = stands;
        if ( !stands && !holds ) {
            auto might = attacker->FightStrength() + ( defends ? ruler->FightStrength() : 0 );
            won = !defends || might == 0 || mxrandom(0, (int)might - 1) < (int)attacker->FightStrength();
        }
        if ( won ) {
            if ( defends )
                CharacterLosesBattle(ruler);
            CharacterWinsBattle(attacker);
            keep->Conquer(attacker);
        } else {
            CharacterLosesBattle(attacker);
            if ( defends )
                CharacterWinsBattle(ruler);
        }
    }

    Announce(keep->Location());
    return true;
}

void citadel_battle::Reset ()
{
    lom_battle::Reset();
    sieged = false;
}

void citadel_battle::Attack ( mxcharacter* lord )
{
    if ( !lord->IsAIControlled() ) {
        lord->Cmd_Attack();
        return;
    }

    if ( lord->Cmd_WalkForward(false, false) == MX_OK )
        lord->EnterBattle();
}

//
// A lord on guard falls on any lord at war with his side, and on any of their armies he has the men to beat,
// on his own square or the eight around it.
//
bool citadel_battle::Guard ( mxcharacter* lord )
{
    auto here = lord->Location();
    FOR_EACH_CHARACTER(foe) {
        CONTINUE_IF( foe == lord || foe->IsDead() || foe->IsPrisoner() || foe->IsInBattle() || !here.IsNear(foe->Location())
                     || !CITADEL_SCENARIO(IsEnemyOf(foe->NormalisedLoyalty(), lord->NormalisedLoyalty())) );
        Duel(lord, foe);
        return true;
    }

    FOR_EACH_REGIMENT(regiment) {
        CONTINUE_IF( !CITADEL_SCENARIO(IsEnemyOf(regiment->Race(), lord->NormalisedLoyalty())) || regiment->Total() == 0
                     || !mx->gamemap->IsLocOnMap(regiment->Location())
                     || regiment->Location() == here || !here.IsNear(regiment->Location()) || lord->Men() < regiment->Total() );
        lord->looking = here.DirFromHere(regiment->Location());
        Attack(lord);
        return true;
    }
    return false;
}

void citadel_battle::CharacterLosesEnergy ( mxcharacter* character )
{
    auto lord = CitadelLord(character);

    if ( lord != nullptr && lord->WeaponPower() == OP_BATTLE_TIRELESS )
        return;

    lom_battle::CharacterLosesEnergy(character);
}

} // namespace tme
#endif // _CITADEL_
