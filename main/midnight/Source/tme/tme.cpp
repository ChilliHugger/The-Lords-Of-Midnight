#include <stdio.h>
#include "tme_interface.h"
#include "../system/moonring.h"

using namespace tme;
using namespace chilli::collections;
using namespace tme::scenarios::exports;

mxinterface*    mxi ;
flags32         scenario_flags;

character       cur_Character ;

c_mxid          default_characters ;
c_mxid          recruitable_characters;

c_mxid          location_characters;
u32             location_recruited;
c_mxid          location_strongholds;
mxid            location_infrontid;
mxid            location_lookingatid;
loc_t           location_infront;
loc_t           location_lookingat;
flags32         location_flags;
mxid            location_fightthing;
mxid            location_object;

stronghold      location_stronghold;

mxid            location_stubborn_lord_attack;
mxid            location_stubborn_lord_move;

c_mxid          location_infront_strongholds;
mxid            location_infront_object;

loc_armyinfo_t  location_infront_armies;
loc_armyinfo_t  location_armies;

mxid            location_object_tunnel;

#if defined(_DDR_)
mxid            location_someone_to_give_to;
mxid            location_object_to_take;
#endif

static            variant args[20];


#if defined(_LOM_)
std::string TME_ScenarioDirectory ( void )
{
    return ax::FileUtils::getInstance()->getDefaultResourceRootPath() + TME_ScenarioShortName();
}

std::string TME_ScenarioName ( void )
{
    std::string scenarioName("The Lords of Midnight") ;
    return scenarioName;
}

std::string TME_ScenarioShortName ( void )
{
    std::string shortName("lom");
    return shortName ;
}

#endif

#if defined(_DDR_)
std::string TME_ScenarioDirectory ( void )
{
    return ax::FileUtils::getInstance()->getDefaultResourceRootPath() + TME_ScenarioShortName();
}

std::string TME_ScenarioName ( void )
{
    std::string scenarioName("Doomdark's Revenge") ;
    return scenarioName;
}

std::string TME_ScenarioShortName ( void )
{
    std::string shortName("ddr");
    return shortName ;
}
#endif

#if defined(_CITADEL_)
std::string TME_ScenarioDirectory ( void )
{
    return ax::FileUtils::getInstance()->getDefaultResourceRootPath() + TME_ScenarioShortName();
}

std::string TME_ScenarioName ( void )
{
    std::string scenarioName("The Citadel") ;
    return scenarioName;
}

std::string TME_ScenarioShortName ( void )
{
    std::string shortName("citadel");
    return shortName ;
}

#endif


std::string TME_GetSymbol( mxid id )
{
    return mxi->EntitySymbolById(id);
}

mxid TME_LinkData ( LPCSTR symbol, void* data )
{
    mxid id = mxi->EntityByName(symbol);
    mxi->EntityLinkData( id, data );
    return id ;
}

size TME_MapSize ( void )
{
    if ( MXSUCCESS( mxi->GetProperties ( "MAPSIZE", args, 0 ) ) ) {
        return size((s32)args[1],(s32)args[2]);
    }
    return size(0,0);
}

bool TME_MapInfo ( MapInfo_t* info ) 
{    
    if ( info == NULL )
        return false;
    
    if ( MXSUCCESS( mxi->GetProperties ( "MAPINFO", args, 0 ) ) ) {
        if ( (s32)args[0] < 6 )
            return false;
        
        info->top.x = (s32)args[1];
        info->top.y = (s32)args[2];
        info->bottom.x = (s32)args[3];
        info->bottom.y = (s32)args[4];
        info->size = size((s32)args[5], (s32)args[6]);
        
        return true;
    }
    return false;
}


void TME_PurgeTextCache()
{
    if ( MXSUCCESS( mxi->Text( "Purge", args, 0 ) ) ) {
        //return (LPSTR)args[1];
    }
}

std::string TME_GetNumber(int number)
{
    args[0] = (s32)number ;
    return TME_GetText("NumberPart",args,1);
}

std::string TME_LastActionMsg()
{
    return TME_GetText("LastActionMsg");
}

std::string TME_GetCharacterText ( const character& c, const std::string& command )
{
    args[0] = c.id ;
    return TME_GetText(command,args,1);
}

std::string TME_GetSystemString ( const character& c, int msg )
{
    args[0] = MAKE_ID(IDT_STRING,msg) ;
    args[1] = c.id ;
    return TME_GetText("SpecialStrings",args,2);
}

std::string TME_GetText ( const std::string& command )
{
    return TME_GetText(command,args,0);
}

std::string TME_GetText ( const std::string& command, variant args[], int count )
{
    std::string text;

    if ( MXSUCCESS( mxi->Text( command, args, count ) ) ) {
        text = args[1].vString;
    }else
        text = "";
    
    return text ;
}

std::string TME_GetLocationText ( mxgridref loc )
{
    args[0] = MAKE_LOCID(loc.x,loc.y) ;
    return TME_GetText( "Location", args, 1 );
}

std::string TME_GetObjectText ( mxid id )
{
    args[0] = id ;
    return TME_GetText( "Object", args, 1 );
}

bool TME_GetLocation( maplocation& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_LOCATION );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetLocation( maplocation& out, loc_t loc )
{
    return TME_GetLocation(out,MAKE_LOCID(loc.x,loc.y));
}

bool TME_GetLocationInDirection( maplocation& out, loc_t loc, mxdir_t dir )
{
    mxgridref ref(loc);
    ref.AddDirection(dir);
    return TME_GetLocation(out,MAKE_LOCID(ref.x,ref.y));
}

bool TME_GetMapLocation( maplocation& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_MAPLOCATION );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetMapLocation( maplocation& out, loc_t loc )
{
    return TME_GetLocation(out,MAKE_MAPLOCID(loc.x,loc.y));
}


bool TME_GetCharacter( character& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_CHARACTER );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetRegiment( regiment& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_REGIMENT );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetArmy( army_t& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_ARMY );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}


bool TME_GetStronghold( stronghold& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_STRONGHOLD );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetTerrainInfo( terraininfo& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_TERRAININFO );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetRaceInfo( raceinfo& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_RACEINFO );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetObject( object& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_OBJECT );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

bool TME_GetUnitInfo( unitinfo& out, mxid id )
{
    CLEARINFOSTRUCT ( out, IDT_UNITINFO );
    if ( MXSUCCESS(mxi->EntityById ( id, &out )) )
        return TRUE;
    return FALSE;
}

character& TME_CurrentCharacter ( void )
{
    return cur_Character; 
}

character& TME_RefreshCurrentCharacter ( void )
{
    TME_GetCharacter(cur_Character,cur_Character.id);
    return cur_Character; 
}

character& TME_CurrentCharacter ( mxid characterid )
{
    args[0] = characterid ;
    mxi->Command("CONTROL", args, 1);
    TME_GetCharacter(cur_Character,characterid);
    return cur_Character; 
}

s32 TME_GetProperties( LPCSTR name, c_mxid& collection )
{
    args[0] = &collection ;
    mxi->GetProperties ( name, args, 1 );
    return collection.Count();
}

void TME_GetMemories ( std::vector<tme::memory_item_t>& items )
{
    args[0] = &items ;
    mxi->GetProperties ( "MEMORIES", args, 1 );
}

s32 TME_GetAllRegiments ( c_mxid& collection )
{
    return TME_GetProperties ( "ALLREGIMENTS", collection );
}

s32 TME_GetAllStrongholds (c_mxid& collection )
{
    return TME_GetProperties ( "ALLSTRONGHOLDS", collection );
}

s32 TME_GetAllObjects( c_mxid& collection )
{
    return TME_GetProperties ( "ALLOBJECTS", collection );
}

s32 TME_GetAllCharacters (c_mxid& collection )
{
    return TME_GetProperties ( "ALLCHARACTERS", collection );

}

s32 TME_GetCharacters ( mxid id, c_mxid& collection, u32& recruited )
{
    args[0] = &collection ;
    args[1] = id ;
    mxi->GetProperties ( "CHARACTERS", args, 2 );
    recruited = args[1];
    return collection.Count();
}

s32 TME_GetFollowers ( mxid id, c_mxid& collection )
{
    args[0] = &collection ;
    mxi->GetEntityProperty ( id, "FOLLOWERS", args[0] );
    return collection.Count();
}


s32 TME_GetCharactersAtLocation ( loc_t loc, c_mxid& collection, bool showall )
{
    return TME_GetCharactersAtLocation ( MAKE_LOCID(loc.x,loc.y), collection, showall, false );
}

s32 TME_GetCharactersAtLocation ( mxid id, c_mxid& collection, bool showall, bool showtunnel )
{
    args[0] = &collection ;
    args[1] = id ;
    args[2] = (s32)(showall?slf_all:slf_none)|(s32)(showtunnel?slf_tunnel:slf_none);
    
    mxi->GetProperties ( "CharsAtLoc", args, 3 );
    return collection.Count();
}

bool TME_GetLocationInfo( loc_t loc, bool tunnel )
{
    location_lookingatid = IDT_NONE ;
    location_infrontid = IDT_NONE ;
    location_flags.Clear() ;
    location_fightthing = OB_NONE;
    location_lookingat.x = 0;
    location_lookingat.y = 0;
    location_infront.x = 0;
    location_infront.y = 0;
    location_infront_object = OB_NONE ;
    location_object= OB_NONE ;
    location_object_tunnel = OB_NONE ;
    location_stubborn_lord_attack=IDT_NONE;
    location_stubborn_lord_move=IDT_NONE;
    
    location_armies.foe_warriors = 0;
    location_armies.foe_riders = 0;
    location_armies.friends_warriors = 0;
    location_armies.friends_riders = 0;
    location_armies.regiment_warriors = 0;
    location_armies.regiment_riders = 0;
    
    //
    // Get the info for this location
    //
    std::string properties =  tunnel ? "TUNNELINFO" : "LOCATIONINFO";
    
    if ( MXSUCCESS( mxi->GetEntityProperties ( MAKE_LOCID(loc.x,loc.y), properties, args, 11 ) ) ) {

        location_flags.Set(args[1]);
        location_fightthing = args[2].vSInt32;
        
        location_armies.foe_warriors = args[3];
        location_armies.foe_riders = args[4];
        location_armies.friends_warriors = args[5];
        location_armies.friends_riders = args[6];
        location_armies.regiment_warriors = args[7];
        location_armies.regiment_riders = args[8];
        location_object= args[9].vSInt32; ;
        location_object_tunnel= args[10].vSInt32;
        return true;
    }
    
    return false;
}


bool TME_GetCharacterLocationInfo ( const character& c )
{
    location_lookingatid = IDT_NONE ;
    location_infrontid = IDT_NONE ;
    location_flags.Clear() ;
    location_fightthing = OB_NONE;
    location_lookingat.x = 0;
    location_lookingat.y = 0;
    location_infront.x = 0;
    location_infront.y = 0;
    location_infront_object = OB_NONE ;
    location_object= OB_NONE ;
    location_stubborn_lord_attack=IDT_NONE;
    location_stubborn_lord_move=IDT_NONE;
    
    location_object_tunnel = OB_NONE ;

#if defined(_DDR_)
    location_someone_to_give_to=IDT_NONE;
    location_object_to_take=IDT_NONE;
#endif
    
    location_armies.foe_warriors = 0;
    location_armies.foe_riders = 0;
    location_armies.friends_warriors = 0;
    location_armies.friends_riders = 0;
    location_armies.regiment_warriors = 0;
    location_armies.regiment_riders = 0;
    
    //
    // Get the characters info for this location
    //

    if ( MXSUCCESS( mxi->GetEntityProperties ( c.id, "LOCATIONINFO", args, 17 ) ) ) {
        // dir_t            argv[1]        direction looking
        location_lookingatid = args[2];
        location_infrontid = args[3];

        location_flags.Set(args[4]);
        location_fightthing = args[5].vSInt32;

        location_lookingat.x = GET_LOCIDX(location_lookingatid);
        location_lookingat.y = GET_LOCIDY(location_lookingatid);
        location_infront.x = GET_LOCIDX(location_infrontid);
        location_infront.y = GET_LOCIDY(location_infrontid);
        
        location_armies.foe_warriors = args[6];
        location_armies.foe_riders = args[7];
        location_armies.friends_warriors = args[8];
        location_armies.friends_riders = args[9];
        location_armies.regiment_warriors = args[10];
        location_armies.regiment_riders = args[11];
        
        location_object= args[12].vSInt32;
        
        location_stubborn_lord_attack=args[13].vSInt32;
        location_stubborn_lord_move=args[14].vSInt32;
        
        location_object_tunnel = args[15].vSInt32;

#if defined(_DDR_)
        location_someone_to_give_to = args[16].vSInt32;
        location_object_to_take = args[17].vSInt32;
#endif
        
    }
    
    
    // all characters here
    bool tunnel = Character_IsInTunnel(c);

    mxid locid = MAKE_LOCID( c.location.x, c.location.y );
    TME_GetCharactersAtLocation ( locid, location_characters, true, tunnel );
    
    // characters that could be recruited
    args[0] = &recruitable_characters ;
    args[1] = c.id ;
    mxi->GetProperties ( "RECRUITABLE", args, 2 );
    
    // strongholds here
    args[0] = &location_strongholds ;
    args[1] = c.id ;
    mxi->GetProperties ( "STRONGHOLDS", args, 2 );
    
    CLEARINFOSTRUCT ( location_stronghold, IDT_STRONGHOLD );
    if ( location_strongholds.Count() ) {
        TME_GetStronghold ( location_stronghold, location_strongholds[0] );
    }
    
    if (!tunnel) {
        // strongholds here
        args[0] = &location_strongholds ;
        args[1] = c.id ;
        mxi->GetProperties ( "STRONGHOLDS", args, 2 );
    
        CLEARINFOSTRUCT ( location_stronghold, IDT_STRONGHOLD );
        if ( location_strongholds.Count() ) {
            TME_GetStronghold ( location_stronghold, location_strongholds[0] );
        }
    
        // strongholds in front
        args[0] = &location_infront_strongholds ;
        args[1] = location_infrontid ;
        mxi->GetProperties ( "STRONGHOLDS", args, 2 );
    }
    
    //
    maplocation loc;
    TME_GetLocation ( loc, location_infrontid );
    location_infront_object = loc.object;
    
    //
    // Get the characters info for infront location
    //
    TME_GetArmies ( location_infrontid, tunnel, &location_infront_armies );
    
    
    return TRUE;
}

std::string TME_GetUnitTypeName(mxunit_t type )
{
    defaultexport::unitinfo_t unit;
    
    if ( TME_GetUnitInfo(  unit, MAKE_ID(IDT_UNITINFO,type) ) )
    { 
        return unit.name ;
    }
    return "" ;
}

NightNotificationDelegate* nightDelegate=NULL;

static void NightCallback ( callback_t* ptr )
{
    if ( nightDelegate )
        nightDelegate->OnNightNotification(ptr);

}

InitNotificationDelegate* initDelegate=NULL;

static void InitCallback ( callback_t* ptr )
{
    if ( initDelegate )
        initDelegate->OnInitNotification(ptr);

}


bool TME_Night ( NightNotificationDelegate* delegate )
{
    nightDelegate=delegate;
    args[0] = (void*) &NightCallback ;
    if ( MXSUCCESS(mxi->Command( "NIGHT", args, 1 ) ) ) {
        
        mxi->GetProperty( "CONTROLLED_CHARACTER", args[0] );
        TME_CurrentCharacter ( args[0] );
        TME_RefreshCurrentCharacter ();
        
        return (bool)args[1].vSInt32;
    }

    return FALSE;
}

m_gameover_t TME_CheckWinLose (void)
{
    if ( MXSUCCESS(mxi->Command( "CHECKWINLOSE", args, 0 ) ) ) {
        return (m_gameover_t)args[1].vSInt32;
    }
    
    return MG_NONE;
}


bool TME_Save ( const std::string& filespec, PFNSERIALIZE function )
{
    UIDEBUG( "Save: %s", filespec.c_str() );
    
    args[0] = filespec ;
    args[1] = (void*)function ;
    if ( MXFAILED(mxi->Command( "@SAVE", args, 2 ) ) ) {
        return FALSE;
    }
    return TRUE;
}

bool TME_Load ( const std::string& filespec, PFNSERIALIZE function )
{
    UIDEBUG( "Load: %s", filespec.c_str() );
    
    args[0] = filespec ;
    args[1] = (void*)function ;
    if ( MXFAILED(mxi->Command( "@LOAD", args, 2 ) ) ) {
        return FALSE;
    }

    mxi->GetProperty( "CONTROLLED_CHARACTER", args[0] );
    TME_CurrentCharacter ( args[0] );
    TME_RefreshCurrentCharacter ();
    return TRUE;
}

std::string TME_SaveDescription ( const std::string& filespec )
{
    args[0] = filespec ;
    mxi->Command( "@DESCRIPTION", args, 1 );
    std::string description = args[1].vString;
    return description;
}

bool TME_LoadDiscoveryMap ( const std::string& filespec )
{
    args[0] = filespec ;
    if ( MXFAILED(mxi->Command( "@LOADDISCOVERYMAP", args, 1 ) ) ) {
        return FALSE;
    }
    return TRUE;
}

bool TME_SaveDiscoveryMap ( const std::string&  filespec )
{
    args[0] = filespec ;
    if ( MXFAILED(mxi->Command( "@SAVEDISCOVERYMAP", args, 1 ) ) ) {
        return FALSE;
    }
    return TRUE;
}

bool Character_EnterTunnel ( const character& c )
{
    args[0] = c.id ;
    if ( MXFAILED( mxi->Command("ENTERTUNNEL",args,1) ) )
        return FALSE;
    TME_RefreshCurrentCharacter();
    return TRUE;
}

bool Character_EnterDungeon ( const character& c )
{
    args[0] = c.id ;
    if ( MXFAILED( mxi->Command("ENTERDUNGEON",args,1) ) )
        return FALSE;
    TME_RefreshCurrentCharacter();
    return TRUE;
}

#if defined(_DDR_)
void Character_Rest ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS(mxi->Command("REST",args,1)) ) {
        TME_RefreshCurrentCharacter();
    }
}
#endif //_DDR_

void Character_Lookat ( const character& c, loc_t location )
{
    args[0] = c.id;
    args[1] = MAKE_LOCID(location.x,location.y) ;
    mxi->Command("LOOKAT", args, 2);    
    TME_RefreshCurrentCharacter();
}

void Character_Wait ( const character& c )
{
    u32            mode;
    
    mode = c.wait+1;
    if ( mode>WM_FOREVER ) mode=WM_NONE;
    args[0] = c.id;
    args[1] = mode;
    mxi->Command("WAIT",args,2);
    TME_RefreshCurrentCharacter();
}

bool Character_IsControllable( mxid id )
{
    if ( MXSUCCESS( mxi->GetEntityProperty ( id, "ISCONTROLLABLE", args[0] ) ) ){
        return (bool)(s32)args[0] ;
    }
    return FALSE;
}

void TME_SelectChar ( mxid newid )
{
    if ( Character_IsControllable( newid ) ) {
        TME_CurrentCharacter ( newid );
    }
}

mxid Character_LocationObject (  const character& c )
{
    mxi->GetEntityProperty(c.id,"LOCATIONOBJECT",args[0]);
    return args[0].vSInt32;
}

bool Character_HasBattleInfo ( const character& c )
{
    if ( MXSUCCESS( mxi->GetEntityProperty(c.id,"HASBATTLEINFO",args[0]) ) ) 
        return (bool)(s32)args[0];
    return FALSE;
}

void Character_Look ( const character& c, mxdir_t dir )
{
    args[0] = c.id ;
    args[1] = MAKE_ID(IDT_DIRECTIONINFO,dir) ;
    mxi->Command("LOOK",args,2) ;
    TME_RefreshCurrentCharacter();
}

void Character_LookLeft ( const character& c )
{
    args[0] = c.id ;
    mxi->Command("LOOKLEFT",args,1) ;
    TME_RefreshCurrentCharacter();
}

void Character_LookRight ( const character& c )
{
    args[0] = c.id ;
    mxi->Command("LOOKRIGHT",args,1) ;
    TME_RefreshCurrentCharacter();
}

bool Character_Move ( const character& c )
{
    args[0] = c.id ;
    if ( MXFAILED( mxi->Command("FORWARD",args,1) ) )
        return FALSE;
    TME_RefreshCurrentCharacter();
    return TRUE;
}


bool Character_Place ( const character& c, loc_t location )
{
    args[0] = c.id;
    args[1] = MAKE_LOCID(location.x,location.y) ;
    mxi->Command("PLACE", args, 2);
    TME_RefreshCurrentCharacter();
    return true;
}

bool Character_Approach ( const character& c )
{
    args[0] = c.id ;
    args[1] = recruitable_characters[0] ;
    if ( MXSUCCESS( mxi->Command("APPROACH",args,2) ) ) {
        return true;
    }
    return false;
}

#if defined(_CITADEL_)
bool Character_QuestInfo ( const character& c, questinfo_t& out )
{
    args[0] = c.id ;
    if ( !MXSUCCESS( mxi->Command("QUESTINFO",args,1) ) )
        return false;
    out.quest = (mxquest_t)args[0].vSInt32;
    out.target = args[1].vId;
    out.news = (mxquestnews_t)args[2].vSInt32;
    out.able = args[3].vSInt32 != 0;
    return true;
}

bool Character_SetQuest ( const character& c, mxquest_t quest, mxid target )
{
    args[0] = c.id ;
    args[1] = (s32)quest ;
    args[2] = target ;
    return MXSUCCESS( mxi->Command("QUEST",args,3) );
}

s32 Character_QuestTargets ( const character& c, mxquest_t quest, c_mxid& targets )
{
    args[0] = &targets ;
    args[1] = c.id ;
    args[2] = (s32)quest ;
    mxi->Command("QUESTTARGETS",args,3);
    return targets.Count();
}

s32 TME_QuestNews ( c_mxid& lords )
{
    args[0] = &lords ;
    mxi->Command("QUESTNEWS",args,1);
    return lords.Count();
}

s32 Character_Recruits ( const character& c, std::vector<company_t>& recruits )
{
    recruits.clear();
    TME_GetCharacterLocationInfo ( c );
    args[0] = &recruits ;
    args[1] = c.id ;
    args[2] = location_stronghold.id;
    mxi->Command("RECRUITS",args,3);
    return (s32)recruits.size();
}

bool Character_ChooseRecruits ( const character& c, mxrace_t people )
{
    TME_GetCharacterLocationInfo ( c );
    args[0] = c.id ;
    args[1] = location_stronghold.id;
    args[2] = (s32)people ;
    return MXSUCCESS( mxi->Command("CHOOSERECRUITS",args,3) );
}
#endif

bool Character_Follow ( const character& c, mxid id )
{
    args[0] = c.id ;
    args[1] = id ;
    if ( MXSUCCESS( mxi->Command("FOLLOW",args,2) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

bool Character_UnFollow ( const character& c, mxid id )
{
    args[0] = c.id ;
    args[1] = id ;
    if ( MXSUCCESS( mxi->Command("UNFOLLOW",args,2) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

bool Character_CanFollow( const character& c, mxid id )
{
    args[0] = id ; 
    if ( MXSUCCESS( mxi->GetEntityProperty ( c.id, "CANFOLLOW", args[0] ) ) ){
        return (bool)(s32)args[0] ;
    }
    return FALSE;
}

bool Character_Disband ( const character& c )
{
    args[0] = c.id ;
    if ( MXSUCCESS( mxi->Command("DISBANDGROUP",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

bool Character_SwapGroupLeader ( const character& c, mxid id )
{
    args[0] = id ;      // new leader
    args[1] = c.id ;    // old leader
    if ( MXSUCCESS( mxi->Command("SWAPGROUPLEADER",args,2) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}



bool Character_RecruitMen ( const character& c )
{
    TME_GetCharacterLocationInfo ( c );
    args[0] = c.id ;
    args[1] = location_stronghold.id;
    args[2] = (s32)0 ; // default
    if ( MXSUCCESS( mxi->Command("RECRUITMEN",args,3) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

bool Character_PostMen ( const character& c )
{
    TME_GetCharacterLocationInfo ( c );
    args[0] = c.id ;
    args[1] = location_stronghold.id;
    args[2] = (s32)0 ; // default
    if ( MXSUCCESS( mxi->Command("POSTMEN",args,3) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

bool Character_Hide ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS(mxi->Command("HIDE",args,1))) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return false;
}

bool Character_UnHide ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS(mxi->Command("UNHIDE",args,1)) ) {
        TME_RefreshCurrentCharacter();
        return true;
    }
    return false;
}

mxid Character_Fight ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS( mxi->Command("FIGHT",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return args[1].vSInt32;
    }
    return IDT_NONE ;
}

bool Character_Attack ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS( mxi->Command("ATTACK",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

mxid Character_Seek ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS( mxi->Command("SEEK",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return args[1].vSInt32;
    }
    return IDT_NONE ;
}

#if defined(_DDR_)
bool Character_Use ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS( mxi->Command("USE",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

bool Character_Give ( const character& c, mxid to )
{
    args[0] = c.id;
    args[1] = to;
    if ( MXSUCCESS( mxi->Command("GIVE",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

bool Character_Take ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS( mxi->Command("TAKE",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}
#endif

bool Character_Dismount ( const character& c )
{
    args[0] = c.id;
    if ( MXSUCCESS(mxi->Command("DISMOUNT",args,1)) ) {
        TME_RefreshCurrentCharacter();
        return true;
    }
    return false;
}

bool Character_Army ( mxid id, army_t& out )
{
    CLEARINFOSTRUCT ( out, IDT_ARMY );
    
    if ( MXSUCCESS( mxi->EntityById(id, &out) ) ) {
        return TRUE;
    }
    return FALSE ;
}

void TME_GetArmies ( mxid loc, bool tunnel, loc_armyinfo_t* armyinfo )
{
    args[0] = &armyinfo->armies ;
    args[1] = loc; 
    args[2] = tunnel;
    
    armyinfo->foe_warriors = 0;
    armyinfo->foe_riders = 0;
    armyinfo->friends_warriors = 0 ;
    armyinfo->friends_riders = 0 ;
    armyinfo->regiment_warriors = 0;
    armyinfo->regiment_riders = 0;
    armyinfo->friends_armies = 0;
    armyinfo->foes_armies = 0;
    
    if ( MXSUCCESS( mxi->GetProperties ( "ARMIES", args, 3 ) ) ) {
        armyinfo->foe_warriors = args[1];
        armyinfo->foe_riders = args[2];
        armyinfo->friends_warriors = args[3] ;
        armyinfo->friends_riders = args[4] ;
        armyinfo->regiment_warriors = args[5];
        armyinfo->regiment_riders = args[6];
        armyinfo->foes_armies = args[8];
        armyinfo->friends_armies = args[7];
    }
    
}



mxid TME_GetId( LPCSTR symbol, id_type_t type )
{
    return mxi->EntityByName(symbol, type);
}

void* TME_GetEntityUserData ( mxid id) 
{
    return mxi->EntityUserData(id);
}


bool TME_Init ( mxscenarioid scenarioId, u64 flags, mxdifficulty_t difficulty, MXVoidCallback afterCreate, InitNotificationDelegate* delegate )
{
    initDelegate = delegate;

    // first we need an interface object
    mxi = new mxinterface ;
    
    scenario_flags.Clear();
    
    args[0] = mxi;
    
    // A scenario must provide a create function
#if defined(_LOM_)
    if ( scenarioId == mxscenarioid::DEFAULT || scenarioId == mxscenarioid::LOM ) {
        if ( MXFAILED( tme::lom::Create( mxi ) ) ) {
            return false;
        }
    }
    else if ( scenarioId == mxscenarioid::LOM_NOVEL ) {
        if ( MXFAILED( tme::lom_novel::Create( mxi ) ) ) {
            return false;
        }
    }
    else {
        return false;
    }
#endif

#if defined(_DDR_)
    if ( scenarioId == mxscenarioid::DEFAULT || scenarioId == mxscenarioid::DDR ) {
        if ( MXFAILED( tme::ddr::Create( mxi ) ) ) {
            return false;
        }
    } else {
        return false;
    }
#endif
    

#if defined(_CITADEL_)
    if ( scenarioId == mxscenarioid::DEFAULT || scenarioId == mxscenarioid::CITADEL ) {
        if ( MXFAILED( tme::citadel::Create( mxi ) ) ) {
            return false;
        }
    } else {
        return false;
    }
#endif
   

    randomno::instance = new randomno();
    randomno::instance->randomize();
    
    if ( afterCreate != nullptr ) {
        afterCreate();
    }
    
    // Tell the engine where to find its data
    auto directory = TME_ScenarioDirectory();
    args[0] = directory ;
    if ( MXFAILED ( mxi->Command("@SETDATABASEDIRECTORY",args,1) ) ) {
        return false ;
    }
    
    
    // initialise the engine
    args[0] = flags ;
    args[1] = (u32)difficulty ;
    args[2] = (void*) &InitCallback ;
    if ( MXFAILED ( mxi->Command("@INIT", args, 3) ) ) {
        return false ;
    }
    
    scenario_flags = TME_GetScenarioFeatures();
    
    // get the default characters
    args[0] = &default_characters ;
    if ( MXFAILED ( mxi->GetProperties("DEFAULTCHARACTERS", args, 1 ) ) ) {
        return FALSE ;
    }
    
    TME_CurrentCharacter ( default_characters[0] );
    
    return TRUE ;
}

bool TME_DeInit ( void )
{
    if ( mxi ) {
        
        mxi->Command("@DEINIT");
        
        SAFEDELETE ( mxi );
        
    }
    
    default_characters.Clear() ;
    recruitable_characters.Clear();
    location_characters.Clear();
    location_strongholds.Clear();
    location_infront_strongholds.Clear();

    location_infront_armies.armies.Clear();
    location_armies.armies.Clear();
    scenario_flags.Clear();

    return TRUE ;
    
}

mxdifficulty_t TME_GetDifficulty()
{
    if ( MXSUCCESS( mxi->Command("@GETDIFFICULTY", args, 0) ) ) {
        return (mxdifficulty_t)(u32)args[0];
    }
    return DF_NORMAL;
}

bool TME_DebugInstallMap( void* map )
{
    args[0] = map ;
    if ( MXSUCCESS( mxi->Command("@SETMAP",args,1) ) ) {
        TME_RefreshCurrentCharacter();
        return TRUE;
    }
    return FALSE;
}

flags32 TME_GetScenarioFeatures()
{
    if ( MXSUCCESS( mxi->Command("@GETSCENARIOFEATURES", args, 0) ) ) {
        return flags32( args[0] );
    }
    return flags32();
}
