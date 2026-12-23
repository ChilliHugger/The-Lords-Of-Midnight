/*
 * FILE:    citadel_character.cpp
 *
 * PROJECT: citadel
 *
 * PURPOSE: Which lords are at war with Boroth the Wolfheart.
 *
 */

#include "../../baseinc/tme_internal.h"
#include "scenario_citadel_internal.h"
#include "citadel_processor_battle.h"
#include "../../tsv/tsvflags.h"
#include "../../tsv/tsvfields.h"

#include <bit>

#if defined(_CITADEL_)
namespace tme {

void citadel_character::Serialize ( archive& ar )
{
    mxcharacter::Serialize(ar);

    if ( ar.IsStoring() ) {
        ar << qualities ;
        ar << title ;
        WRITE_ENUM(quest);
        ar << questtarget ;
        WRITE_ENUM(purpose);
        WRITE_ENUM(reaction);
        ar << idle ;
        WRITE_ENUM(questnews);
        ar << homestronghold ;
        ar << dungeonloc ;
        WRITE_ENUM(armyrace);
    } else {
        ar >> qualities ;
        ar >> title ;
        READ_ENUM(quest);
        ar >> questtarget ;
        READ_ENUM(purpose);
        READ_ENUM(reaction);
        ar >> idle ;
        READ_ENUM(questnews);
        ar >> homestronghold ;
        ar >> dungeonloc ;
        if ( mx->SaveGameVersion() >= SAVEGAMEVERSION_GARRISONS )
            READ_ENUM(armyrace);
    }
}

void citadel_character::LoadTsv ( const TsvRow& row )
{
    mxcharacter::LoadTsv(row);
    warriors.Energy(energy);
    riders.Energy(energy);

    qualities = ParseCharacterQualities(row.GetString(TsvField::Character::Qualities));
    title = row.GetString(TsvField::Character::Title);
    quest = ParseQuest(row.GetString(TsvField::Character::Quest));
    purpose = ParsePurpose(row.GetString(TsvField::Character::Purpose));
    reaction = ParseReaction(row.GetString(TsvField::Character::Reaction));
    homestronghold = row.GetStronghold(TsvField::Character::Home);
}

bool citadel_character::TakesPartInBattle() const
{
    return mxcharacter::TakesPartInBattle()
        && ( IsRecruited() || purpose == PU_DEFEND_HOMELAND )
        && !IsPrisoner()
        && !IsInDungeon()
        && Race() != RA_ENEMY;
}

mxobjpower_t citadel_character::WeaponPower() const
{
    auto object = static_cast<citadel_object*>(Carrying());
    return object != nullptr ? object->power : OP_NONE;
}

u32 citadel_character::FightStrength() const
{
    auto base = mxcharacter::FightStrength();
    auto race = mx->scenario->toGeneralisedRace(Race());

    switch ( WeaponPower() ) {
        case OP_GIANT_STRENGTH:
            return race == RA_BLOODMARCH_GIANT ? base * 2 : base;
        case OP_FEY_BLADE:
            return race == RA_FEY ? base * 2 : base / 2;
        case OP_BATTLE_TIRELESS:
            return base * 2;
        default:
            return base;
    }
}

bool citadel_character::ShouldDieInFight() const
{
    auto race = mx->scenario->toGeneralisedRace(Race());
    if ( WeaponPower() == OP_DWARF_INVINCIBLE && race == RA_DWARF )
        return false;

    return mxcharacter::ShouldDieInFight();
}

void citadel_character::InitNightProcessing ( void )
{
    bool waited = IsRecruited() && ( quest == QS_NONE || quest == QS_REST ) && IsDawn();
    idle = waited ? idle + 1 : 0;

    mxcharacter::InitNightProcessing();

    if ( WeaponPower() == OP_LONE_SWIFTNESS && !IsFollowing() && !HasFollowers() )
        energy = (u32)sv_energy_max;
}

s32 citadel_character::RecruitScore ( const mxcharacter* other ) const
{
    auto theirs = other->Qualities();
    return std::popcount(qualities & theirs) - std::popcount(qualities & std::rotl(theirs, 32));
}

s32 citadel_character::RecruitThreshold ( const mxrace_t race ) const
{
    return mx->scenario->HostageOfRace(race) != nullptr ? 2 : 1;
}

bool citadel_character::CheckRecruitChar ( mxcharacter* pChar ) const
{
    if ( pChar == nullptr || pChar == this )
        return false;

    if ( pChar->IsPrisoner() )
        return CITADEL_SCENARIO(maranor)->HasFallen();

    if ( pChar->Race() == RA_ENEMY )
        return false;

    if ( WeaponPower() == OP_ARAKAI_LOYALTY
        && pChar->Race() == RA_ARAKAI
        && mx->scenario->HostageOfRace(RA_ARAKAI) == nullptr )
        return true;

    return RecruitScore(pChar) >= RecruitThreshold(pChar->Race());
}

bool citadel_character::IsAllowedWarriors() const
{
    return WeaponPower() == OP_PERSUASION || mxcharacter::IsAllowedWarriors();
}

bool citadel_character::IsAllowedRiders() const
{
    return WeaponPower() == OP_PERSUASION || mxcharacter::IsAllowedRiders();
}

mxrace_t citadel_character::ArmyRace() const
{
    if ( armyrace != RA_NONE )
        return armyrace;
    return CITADEL_SCENARIO(HasKingdom(Race())) ? Race() : RA_FREE;
}

bool citadel_character::CanRaise ( mxrace_t people ) const
{
    if ( Men() > 0 && people != ArmyRace() )
        return false;

    auto luxor = CITADEL_SCENARIO(luxor);
    return people != RA_FREE || Race() != RA_MORKIN || WeaponPower() == OP_PERSUASION
        || ( luxor != nullptr && ( !luxor->IsPrisoner() || luxor->IsDead() ) );
}

bool citadel_character::CanRecruitMen ( const mxstronghold* stronghold ) const
{
    return IsAllowedArmy() && IsAllowedWarriors() && warriors.Total() < (u32)sv_character_max_warriors
        && !static_cast<const citadel_stronghold*>(stronghold)->RecruitsFor(this).empty();
}

bool citadel_character::CanPostMen ( const mxstronghold* stronghold ) const
{
    return warriors.Total() > 0 && stronghold->TotalTroops() < stronghold->MaxTroops()
        && stronghold->CanCharacterRecruitOrPost(this) && stronghold->CanCharacterPost(this);
}

bool citadel_character::ChooseRecruits ( const citadel_stronghold* keep, mxrace_t people )
{
    for ( const auto& company : keep->RecruitsFor(this) ) {
        if ( company.race == people ) {
            armyrace = people;
            return true;
        }
    }
    return false;
}

MXRESULT citadel_character::Cmd_RecruitMen ( mxstronghold* stronghold, u32 qty )
{
    if ( stronghold == nullptr )
        stronghold = GetLocInfo()->objStrongholds.First();

    auto keep = static_cast<citadel_stronghold*>(stronghold);
    if ( keep != nullptr && !ChooseRecruits(keep, ArmyRace()) ) {
        auto recruits = keep->RecruitsFor(this);
        if ( !recruits.empty() )
            armyrace = recruits.front().race;
    }
    return mxcharacter::Cmd_RecruitMen(stronghold, qty);
}

bool citadel_character::Recruited ( mxcharacter* recruiter )
{
    flags.Reset(cf_ai);
    return mxcharacter::Recruited(recruiter);
}

std::unique_ptr<mxlocinfo> citadel_character::GetLocInfo ()
{
    auto info = mxcharacter::GetLocInfo();
    auto& dungeon = CITADEL_SCENARIO(dungeon);
    auto maranor = CITADEL_SCENARIO(maranor);

    if ( IsInDungeon() ) {
        auto wayout = dungeon.IsWayOut(dungeonloc, Looking());
        info->flags.Reset(lif_moveforward|lif_blocked|lif_enterbattle|lif_fight|lif_seek|lif_hide
                          |lif_recruitchar|lif_recruitmen|lif_guardmen|lif_enter_tunnel);
        info->flags.Set(wayout || dungeon.HasPassage(dungeonloc, Looking()) ? lif_moveforward : lif_blocked);
        if ( wayout )
            info->flags.Set(lif_exit_dungeon);
    } else if ( maranor != nullptr && Location() == maranor->Location() && !IsDead() && !IsNight() && !IsFollowing() ) {
        info->flags.Set(lif_enter_dungeon);
    }
    return info;
}

MXRESULT citadel_character::Cmd_EnterDungeon ()
{
    if ( !GetLocInfo()->flags.Is(lif_enter_dungeon) )
        return MX_FAILED;

    flags.Set(cf_dungeon);
    dungeonloc = CITADEL_SCENARIO(dungeon).Entrance();
    looking = DR_NORTH;

    FOR_EACH_FOLLOWER(f) {
        f->Flags().Set(cf_dungeon);
        f->looking = Looking();
        CitadelLord(f)->DungeonLocation(dungeonloc);
    });

    CommandTakesTime(TRUE);
    return MX_OK;
}

MXRESULT citadel_character::Cmd_ExitDungeon ()
{
    if ( !IsInDungeon() || IsFollowing() || !CITADEL_SCENARIO(dungeon).IsWayOut(dungeonloc, Looking()) )
        return MX_FAILED;

    flags.Reset(cf_dungeon);

    FOR_EACH_FOLLOWER(f) {
        f->Flags().Reset(cf_dungeon);
        f->looking = Looking();
    });

    CommandTakesTime(TRUE);
    return MX_OK;
}

MXRESULT citadel_character::Cmd_MoveForward ( void )
{
    if ( !IsInDungeon() )
        return mxcharacter::Cmd_MoveForward();

    SetLastCommand(CMD_MOVE, IDT_NONE);

    if ( IsFollowing() || !CanWalkForward() )
        return MX_FAILED;

    auto stubborn = FIND_FOLLOWER(f) { return !f->CanWalkForward(); });
    if ( stubborn != nullptr )
        return MX_FAILED;

    return Cmd_WalkForward(false, false);
}

mxobject* citadel_character::Cmd_Seek ( void )
{
    return IsInDungeon() ? nullptr : mxcharacter::Cmd_Seek();
}

MXRESULT citadel_character::Cmd_WalkForward ( bool seek, bool approach )
{
    if ( !IsInDungeon() )
        return mxcharacter::Cmd_WalkForward(seek, approach);

    auto& dungeon = CITADEL_SCENARIO(dungeon);
    auto wayout = dungeon.IsWayOut(dungeonloc, Looking());
    if ( !wayout && !dungeon.HasPassage(dungeonloc, Looking()) )
        return MX_FAILED;

    auto cost = (s32)mx->RaceById(Race())->InitialMovementValue();
    time = (mxtime_t)BSub(time, cost, 0);
    DecreaseEnergy(cost);
    flags.Reset(cf_inbattle|cf_preparesbattle);

    if ( wayout )
        return Cmd_ExitDungeon();

    dungeonloc = dungeon.Neighbour(dungeonloc, Looking());
    CommandTakesTime(TRUE);

    std::string found;
    while ( auto hostage = FreeHostageHere() )
        found += mx->text->CookedSystemString(SS_DUNGEON_FOUND, hostage);
    if ( !found.empty() ) {
        SetLastCommand(CMD_SEEK, IDT_NONE);
        mx->SetLastActionMsg(found);
    }

    WalkFollowersForward();
    return MX_OK;
}

bool citadel_character::CanFollow ( const mxcharacter* c ) const
{
    auto leader = static_cast<const citadel_character*>(c);
    return mxcharacter::CanFollow(c)
        && IsInDungeon() == leader->IsInDungeon()
        && ( !IsInDungeon() || dungeonloc == leader->dungeonloc );
}

citadel_character* citadel_character::FreeHostageHere ()
{
    for ( auto hostage : CITADEL_SCENARIO(HostagesHeldAtMaranor()) ) {
        if ( CITADEL_SCENARIO(dungeon).CellOf(hostage) == dungeonloc ) {
            Cmd_Approach(hostage);
            hostage->FlyHome();
            return hostage;
        }
    }
    return nullptr;
}

void citadel_character::FlyHome ()
{
    auto keep = homestronghold;
    if ( keep == nullptr || keep->IsEnemy() )
        keep = CITADEL_SCENARIO(HomeKeep(Race(), homestronghold != nullptr ? homestronghold->Location() : Location()));
    if ( keep != nullptr )
        Location(keep->Location());
}

u32 citadel_character::Might () const
{
    return (u32)( (u64)( FightStrength() + Men() ) * ( energy + 128 ) / ( (u32)sv_energy_max + 128 ) );
}

bool citadel_character::Marches () const
{
    return !( IsKing() && CITADEL_SCENARIO(RealmStatus(Race())) == RS_AT_RANSOM ) && !HasQuality(qf_cowardly);
}

bool citadel_character::IsKing () const
{
    return Home() != nullptr && Home()->Owner() == this && Home()->Terrain() == TN_CITADEL;
}

u32 citadel_character::Rank () const
{
    if ( IsKing() )
        return 2;
    return Home() != nullptr && Home()->Owner() == this ? 1 : 0;
}

bool citadel_character::CanQuest () const
{
    return IsRecruited() && !IsDead() && !IsPrisoner();
}

bool citadel_character::IsAwaitingOrders () const
{
    return !IsDead() && !IsPrisoner() && QuestIdle();
}

bool citadel_character::CanQuest ( mxquest_t newquest, mxid target ) const
{
    if ( !CanQuest() )
        return false;

    auto character = CharacterTarget(target);
    auto other = character != nullptr && character != this && character->IsAlive();

    auto object = ObjectTarget(target);
    auto artefact = object != nullptr && object->IsArtefact();

    switch ( newquest ) {
        case QS_NONE:
        case QS_REST:
            return true;
        case QS_RECRUIT:
        case QS_KILL:
            return other && !character->IsRecruited() && !character->IsPrisoner();
        case QS_RESCUE:
            return IsInDungeon() && other && character->IsPrisoner();
        case QS_JOIN:
        case QS_FOLLOW:
            return other && character->IsRecruited();
        case QS_GOTO:
        case QS_GUARD:
            return ID_TYPE(target) == IDT_LOCATION
                && mx->gamemap->IsLocOnMap(mxgridref(GET_LOCIDX(target), GET_LOCIDY(target)));
        case QS_SEIZE: {
            auto keep = StrongholdTarget(target);
            return keep != nullptr && ( keep->IsEnemy() || keep->Allegiance() != NormalisedLoyalty() );
        }
        case QS_FIND:
            return artefact && object->IsOnMap();
        case QS_TAKE: {
            auto holder = artefact ? mx->objectprocessor->WhoHasObject(object) : nullptr;
            return holder != nullptr && holder != this && holder->IsAlive();
        }
        case QS_DESTROY: {
            auto holder = artefact ? mx->objectprocessor->WhoHasObject(object) : nullptr;
            return artefact && ( object->IsOnMap() || holder == this || ( holder != nullptr && holder->IsAlive() ) );
        }
        default:
            return false;
    }
}

void citadel_character::QuestTargets ( mxquest_t newquest, c_mxid& targets ) const
{
    targets.Clear();
    FOR_EACH_CHARACTER(character) {
        if ( CanQuest(newquest, mxentity::SafeIdt(character)) )
            targets.Add(mxentity::SafeIdt(character));
    }
    FOR_EACH_STRONGHOLD(stronghold) {
        if ( mx->gamemap->IsLocOnMap(stronghold->Location()) && CanQuest(newquest, mxentity::SafeIdt(stronghold)) )
            targets.Add(mxentity::SafeIdt(stronghold));
    }
    FOR_EACH_OBJECT(object) {
        if ( CanQuest(newquest, mxentity::SafeIdt(object)) )
            targets.Add(mxentity::SafeIdt(object));
    }
}

bool citadel_character::SetQuest ( mxquest_t newquest, mxid target )
{
    if ( !CanQuest(newquest, target) )
        return false;

    quest = newquest;
    questtarget = ( newquest == QS_NONE || newquest == QS_REST ) ? IDT_NONE : target;
    idle = 0;
    questnews = QN_NONE;
    return true;
}

mxgridref citadel_character::QuestLocation () const
{
    if ( ID_TYPE(questtarget) == IDT_LOCATION )
        return mxgridref(GET_LOCIDX(questtarget), GET_LOCIDY(questtarget));

    if ( auto object = ObjectTarget(questtarget) ) {
        if ( object->IsOnMap() )
            return object->Location();
        auto holder = mx->objectprocessor->WhoHasObject(object);
        return holder != nullptr ? holder->Location() : Location();
    }

    auto item = static_cast<mxitem*>(mx->EntityByIdt(questtarget));
    return item != nullptr ? item->Location() : Location();
}


//
// TODO: These should be in the string processor
//
std::string citadel_character::QuestText () const
{
    if ( IsDead() )
        return "";
    if ( IsPrisoner() )
        return mx->text->CookedSystemString(SS_QUEST_HELD, this);

    u32 id;
    switch ( quest ) {
        case QS_RECRUIT:    id = SS_QUEST_RECRUIT; break;
        case QS_JOIN:       id = SS_QUEST_JOIN; break;
        case QS_KILL:       id = CharacterTarget(questtarget) != nullptr ? SS_QUEST_KILL_LORD : SS_QUEST_KILL_HOST; break;
        case QS_RESCUE:     id = SS_QUEST_RESCUE; break;
        case QS_FOLLOW:     id = SS_QUEST_FOLLOW; break;
        case QS_GOTO:       id = SS_QUEST_GOTO; break;
        case QS_GUARD:      id = SS_QUEST_GUARD; break;
        case QS_SEIZE:      id = SS_QUEST_SEIZE; break;
        case QS_FIND:       id = SS_QUEST_FIND; break;
        case QS_TAKE:       id = SS_QUEST_TAKE; break;
        case QS_DESTROY:    id = SS_QUEST_DESTROY; break;
        default:            id = SS_QUEST_REST; break;
    }
    return mx->text->CookedSystemString(id, this);
}

std::string citadel_character::NewsText () const
{
    u32 id;
    switch ( questnews ) {
        case QN_DONE:       id = SS_QUEST_NEWS_DONE; break;
        case QN_FAILED:     id = SS_QUEST_NEWS_FAILED; break;
        case QN_REFUSED:    id = SS_QUEST_NEWS_REFUSED; break;
        case QN_OFFENDED:   id = SS_QUEST_NEWS_OFFENDED; break;
        case QN_BLOCKED:    id = SS_QUEST_NEWS_BLOCKED; break;
        case QN_IMPATIENT:  id = SS_QUEST_NEWS_IMPATIENT; break;
        default:            return "";
    }
    return mx->text->CookedSystemString(id, this);
}
// END: TODO

void citadel_character::AssignQuest ( mxquest_t quest, mxid target )
{
    auto leader = Following();
    auto joined = CharacterTarget(target);
    auto rejoins = quest == QS_JOIN && joined != nullptr && ( joined == leader || joined->Following() == leader );
    if ( leader != nullptr && quest != QS_NONE && quest != QS_REST && !rejoins )
        Cmd_UnFollow(leader);

    Quest(quest);
    QuestTarget(target);
}

void citadel_character::EndQuest ( mxquestnews_t news )
{
    Quest(QS_NONE);      // the target stays: the dawn news names it
    if ( IsRecruited() )
        QuestNews(news);
}

void citadel_character::ReportQuestBlocked ( void )
{
    if ( IsRecruited() )
        QuestNews(QN_BLOCKED);
    else
        EndQuest(QN_BLOCKED);
}

u32 citadel_character::StrengthOf ( const mxitem* figure )
{
    if ( figure->IsType(IDT_CHARACTER) )
        return static_cast<const citadel_character*>(figure)->Might();
    return static_cast<const mxregiment*>(figure)->Total();
}

bool citadel_character::IsHostileTo ( const mxitem* figure ) const
{
    return CITADEL_SCENARIO(IsEnemyOf(CITADEL_SCENARIO(Allegiance(figure)), NormalisedLoyalty()));
}

//
// The design's odds a:b: the opponent's strength a times over is no more than his own b times over.
//
bool citadel_character::CanFaceAtOdds ( const mxitem* opponent, u32 a, u32 b ) const
{
    return (u64)StrengthOf(opponent) * a <= (u64)StrengthOf(this) * b;
}

void citadel_character::AttemptToRecruit ( citadel_character* character )
{
    auto score = RecruitScore(character);
    if ( score >= RecruitThreshold(character->Race()) ) {
        if ( character->IsFollowing() )
            character->Cmd_UnFollow(character->Following());
        auto mutual = character->Quest() == QS_RECRUIT && CharacterTarget(character->QuestTarget()) == this;
        if ( mutual && character->Rank() > Rank() && Cmd_Follow(character) == MX_OK ) {
            character->Quest(QS_NONE);
            EndQuest(QN_DONE);
            return;
        }
        if ( character->Cmd_Follow(this) == MX_OK ) {
            character->Quest(QS_JOIN);
            character->QuestTarget(mxentity::SafeIdt(this));
            EndQuest(QN_DONE);
            return;
        }
    } else if ( score <= -1 ) {
        CitadelBattle()->Duel(character, this);
        EndQuest(QN_OFFENDED);
        return;
    }
    EndQuest(QN_REFUSED);
}

void citadel_character::MergeFellowship ( mxcharacter* leader )
{
    if ( leader == this )
        return;
    if ( Rank() > CitadelLord(leader)->Rank() )
        leader->Cmd_Follow(this);
    else
        Cmd_Follow(leader);
}

bool citadel_character::ObtainFrom ( citadel_object* object, mxcharacter* holder )
{
    if ( !IsFriend(holder) && RecruitScore(holder) < RecruitThreshold(holder->Race()) ) {
        CitadelBattle()->Duel(this, holder);
        if ( IsDead() || holder->IsAlive() )
            return false;
    }
    if ( holder->Carrying() == object )
        mx->objectprocessor->Exchange(this, holder);
    else
        Cmd_PickupObject();      // he dropped it as he fell
    return Carrying() == object;
}

bool citadel_character::StandGuard ( void )
{
    if ( !IsRecruited() && !Marches() )
        return false;

    return CitadelBattle()->Guard(this);
}

} // namespace tme
#endif // _CITADEL_
