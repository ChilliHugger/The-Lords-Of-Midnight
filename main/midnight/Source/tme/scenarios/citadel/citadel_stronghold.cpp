/*
 * FILE:    citadel_stronghold.cpp
 *
 * PROJECT: citadel
 *
 * PURPOSE: Which keeps are held against the player.
 *
 */

#include "../../baseinc/tme_internal.h"
#include "scenario_citadel_internal.h"

#include <algorithm>
#include <string>
#include <vector>

#if defined(_CITADEL_)
namespace tme {

//
// A keep Boroth's host has TAKEN is his to hold, and so is the Dark Citadel, where only Corleth and
// Arin may go (#25) - they and the hostages sit its battles out. The Dark Fey's other keeps stay out
// of the war: some fifty lords of the realms start in Castle Burning, and a hostile keep would fight
// all of them on the first night, before they can march home (#9).
//
bool citadel_stronghold::IsEnemy() const
{
    return mxstronghold::IsEnemy()
        && ( this == CITADEL_SCENARIO(maranor)
             || ( Occupier() != nullptr && Occupier() == CITADEL_SCENARIO(boroth) ) );
}

void citadel_stronghold::Serialize ( archive& ar )
{
    mxstronghold::Serialize(ar);

    if ( ar.IsStoring() )
        ar << guests;
    else if ( mx->SaveGameVersion() >= SAVEGAMEVERSION_GARRISONS )
        ar >> guests;
    else
        guests.clear();
}

void citadel_stronghold::MakeChangeSides ( mxrace_t newrace, mxcharacter* newoccupier )
{
    totaltroops = Men(OccupyingRace());
    guests.clear();

    if ( newoccupier == nullptr || newoccupier->IsRecruited() || newoccupier->Race() == RA_ENEMY ) {
        mxstronghold::MakeChangeSides(newrace, newoccupier);
        if ( newoccupier != nullptr && newoccupier->IsRecruited() && OccupyingRace() != RA_FREE ) {
            occupyingrace = RA_FREE;
            totaltroops = mx->RaceById(RA_FREE)->StrongholdStartups();
            occupier = newoccupier;
            CheckForZero();
        }
        return;
    }

    if ( Race() != OccupyingRace() ) {
        occupyingrace = Race();
        totaltroops = mx->RaceById(occupyingrace)->StrongholdStartups();
        occupier = newoccupier;
    }
}

bool citadel_stronghold::CanCharacterRecruitOrPost ( const mxcharacter* character ) const
{
    auto lord = static_cast<const citadel_character*>(character);

    return lord != nullptr && !IsEnemy()
        && ( lord->WeaponPower() == OP_PERSUASION || Allegiance() == lord->NormalisedLoyalty()
             || mxstronghold::CanCharacterRecruitOrPost(lord) );
}

bool citadel_stronghold::CanCharacterPost ( const mxcharacter* character ) const
{
    auto men = character->ArmyRace();
    auto feuding = [men]( mxrace_t people ) {
        return CitadelRace(men)->IsFeudingWith(people) || CitadelRace(people)->IsFeudingWith(men);
    };

    auto known = men == OccupyingRace();
    if ( feuding(OccupyingRace()) )
        return false;
    for ( const auto& guest : guests ) {
        if ( feuding(guest.race) )
            return false;
        known = known || guest.race == men;
    }
    return known || guests.size() + 1 < MAX_PEOPLES;
}

mxrace_t citadel_stronghold::Allegiance () const
{
    return Occupier() != nullptr ? Occupier()->NormalisedLoyalty() : OccupyingRace();
}

bool citadel_stronghold::Subjugated () const
{
    if ( Owner() == nullptr || Occupier() == Owner() )
        return false;
    return CITADEL_SCENARIO(IsEnemyOf(Allegiance(), Owner()->NormalisedLoyalty()));
}

void citadel_stronghold::Conquer ( mxcharacter* lord )
{
    occupyingrace = lord->IsRecruited() ? RA_FREE : lord->Race();
    occupier = lord;
    totaltroops = 0;
    guests.clear();
    CheckForZero();
}

void citadel_stronghold::Gather ()
{
    Add(OccupyingRace(), Type(), Respawn());
}

u32 citadel_stronghold::Men ( mxrace_t people ) const
{
    u32 others = 0;
    for ( const auto& guest : guests ) {
        if ( guest.race == people )
            return guest.total;
        others += guest.total;
    }
    return people == OccupyingRace() && totaltroops > others ? totaltroops - others : 0;
}

u32 citadel_stronghold::Spare () const
{
    auto guard = this == CITADEL_SCENARIO(maranor) ? citadel_x::MARANOR_GUARD : MinTroops();
    auto men = Men(OccupyingRace());
    return men > guard ? men - guard : 0;
}

u32 citadel_stronghold::Remove ( mxrace_t race, mxunit_t type, u32 amount )
{
    amount = std::min(amount, Men(race));
    totaltroops -= amount;
    for ( auto& guest : guests ) {
        if ( guest.race == race )
            guest.total -= amount;
    }
    std::erase_if(guests, []( const company_t& guest ) { return guest.total == 0; });
    return amount;
}

u32 citadel_stronghold::Add ( mxrace_t race, mxunit_t type, u32 amount )
{
    amount = mxstronghold::Add(race, type, amount);
    if ( race == OccupyingRace() || amount == 0 )
        return amount;

    auto guest = std::find_if(guests.begin(), guests.end(), [race]( const company_t& guest ) { return guest.race == race; });
    if ( guest != guests.end() )
        guest->total += amount;
    else
        guests.push_back({ race, amount });
    return amount;
}

std::vector<company_t> citadel_stronghold::Garrison () const
{
    auto garrison = guests;
    auto men = Men(OccupyingRace());
    if ( men > 0 )
        garrison.insert(garrison.begin(), { OccupyingRace(), men });
    return garrison;
}

std::vector<company_t> citadel_stronghold::RecruitsFor ( const citadel_character* lord ) const
{
    if ( !CanCharacterRecruitOrPost(lord) )
        return {};

    auto recruits = Garrison();
    std::erase_if(recruits, [lord]( const company_t& company ) { return !lord->CanRaise(company.race); });
    return recruits;
}

std::string citadel_stronghold::GarrisonText () const
{
    auto garrison = Garrison();
    if ( garrison.empty() )
        garrison.push_back({ OccupyingRace(), 0 });

    std::string text;
    for ( size_t i = 0; i < garrison.size(); i++ ) {
        if ( i > 0 )
            text += i + 1 == garrison.size() ? " and " : ", ";
        text += StringExtensions::Format(mx->text->SystemString(SS_GARRISON),
                                         mx->text->DescribeNumber(garrison[i].total).c_str(),
                                         mx->UnitById(Type())->Name().c_str(),
                                         mx->RaceById(garrison[i].race)->SoldiersName().c_str());
    }
    return text;
}

void citadel_stronghold::ShareLosses ( u32 before )
{
    if ( totaltroops >= before )
        return;

    u32 counted = 0;
    u32 left = 0;
    for ( auto& guest : guests ) {
        counted += guest.total;
        auto upto = (u32)( (u64)counted * totaltroops / before );
        guest.total = upto - left;
        left = upto;
    }
    std::erase_if(guests, []( const company_t& guest ) { return guest.total == 0; });
}

u32 citadel_stronghold::DefenceMultiplier() const
{
    switch ( Terrain() ) {
        case TN_CITADEL:
            return 4;
        case TN_CASTLE:
            return 3;
        default:
            return 1;
    }
}

} // namespace tme
#endif // _CITADEL_
