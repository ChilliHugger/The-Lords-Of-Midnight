#ifndef _LOMXTYPES_H_INCLUDED_
#define _LOMXTYPES_H_INCLUDED_

#include "../../library/inc/library.h"

using namespace chilli::types;

//#define _DDR_
//#define _LOM_
//#define _CITADEL_

// the scenarios that have artefacts: objects with a type and a power, tracked by their own location
#if defined(_DDR_) || defined(_CITADEL_)
#define _ARTEFACTS_
#endif


/* these are the various enums
 * that define variable types used within 
 * the midnight engine
 * these are just the default as used in the LOM and DDR scenarios
 */

//#if _MSC_VER >= 1300
//#define _DEFINE_ENUMS_
//#endif 

// enum control
#define DECLARE_ENUM(x)        namespace x { enum x##_t
#define END_ENUM(x)            }; }


//#ifdef _DEFINE_ENUMS_
#define MXRESULT    mxresult_t
//#else
//#define MXRESULT    int
//#endif

//#ifdef _DEFINE_ENUMS_
//namespace tme {
//    namespace enums {
//#endif

        enum mxresult_t {
            MX_OK                       =    1,
            MX_FAILED                   =    0,
            MX_UNKNOWN                  =    -1,
            MX_NULL_STRUCT_PTR          =    -2,
            MX_INVALID_INFO_TYPE        =    -3,
            MX_INVALID_INFO_SIZE        =    -4,
            MX_INVALID_IDTYPE           =    -5,
            MX_INVALID_ID               =    -6,
            MX_NOT_IMPLEMENTED          =    -7,
            MX_INVALID_ARGUMENT_COUNT   =    -8,
            MX_INVALID_ARGUMENT         =    -9,

            MX_INCORRECT_VERSION        =    -10,
            MX_UNKNOWN_FILE             =    -11,
        };

        enum mxdifficulty_t {
            DF_NORMAL = 0,
            DF_EASY,
            DF_MEDIUM,
            DF_HARD
        };

        enum mxgender_t {
            GD_NONE,
            GD_MALE,
            GD_FEMALE,
        };

        typedef u32 mxtime_t ;

        enum mxrace_t {
            RA_NONE=0,
            RA_DOOMGUARD,
            RA_FREE,
            RA_FEY,
            RA_TARG,
            RA_WISE,
            RA_MORKIN,
            RA_SKULKRIN,
            RA_DRAGON,
            RA_TROLL,

#if defined(_LOM_)  || defined(_CITADEL_)
            RA_MIDWINTER,
#endif
            
            // DDR
            RA_MOONPRINCE,
            RA_BARBARIAN,
            RA_ICELORD,
            RA_GIANT,
            RA_HEARTSTEALER,
            RA_DWARF,
            RA_TARITHEL,
            RA_DOOMDARK,
            //

#if defined(_DDR_)
            RA_MIDWINTER,
#endif

            RA_KITH,
            RA_ATHELING,
            RA_ELDRIN,
            RA_LONG_DWARF,
            RA_ARAKAI,
            RA_DRAGONLORD,
            RA_HIGH_FEY,
            RA_DAWN_FEY,
            RA_USKARG,
            RA_GELMING,
            RA_DEEPING_DWARF,
            RA_BLOODMARCH_GIANT,
            RA_DARK_FEY,
            RA_GOLDEN_FEY,
            RA_CORSAIRS
        };

#if defined(_CITADEL_)
        constexpr mxrace_t RA_ENEMY = RA_DARK_FEY;
#else
        constexpr mxrace_t RA_ENEMY = RA_DOOMGUARD;
#endif

        enum mxunit_t {
            UT_NONE=0,
            UT_WARRIORS=1,
            UT_RIDERS,
        };

        enum mxdir_t {
            DR_NORTH,
            DR_NORTHEAST,
            DR_EAST,
            DR_SOUTHEAST,
            DR_SOUTH,
            DR_SOUTHWEST,
            DR_WEST,
            DR_NORTHWEST,
            DR_NONE=255,
        };

#define IS_DIAGONAL(x) ((x)&1)

        enum mxthing_t {
            OB_NONE=0,
            OB_WOLVES,
            OB_DRAGONS,
            OB_ICETROLLS,
            OB_SKULKRIN,
            OB_WILDHORSES,
            OB_SHELTER,
            OB_GUIDANCE,
            
            OB_SHADOWSOFDEATH,
            OB_WATERSOFLIFE,
            OB_HANDOFDARK,
            OB_CUPOFDREAMS,
            OB_WOLFSLAYER,
            OB_DRAGONSLAYER,
            OB_ICECROWN,
            OB_MOONRING,

            // DDR
            OB_CLAWS,
            OB_FLAMES,
            OB_THORNS,
            OB_BLOOD,
            OB_LANGUOR,
            OB_SPRINGS,
            
            // other
#if defined(_LOM_) || defined(_CITADEL_)
            OB_EYEOFTHEMOON,
#endif
            
#if defined(_DDR_)
            //
            OB_CROWN_VARENAND=22,
            OB_CROWN_CARUDRIUM,
            OB_SPELL_THIGRORN,
            OB_RUNES_FINORN,
            OB_CROWN_IMIRIEL
#endif
            
#if defined(_CITADEL_)
            OB_STORMBLADE=23,
            OB_BLOODBRINGER,
            OB_WIDOWMAKER,
            OB_ARANATH,
            OB_PERSUADER,
            OB_SKULLCRUSHER,
            OB_SWIFTWING
#endif
        };

#define MIN_DESPONDENCY                 0
#define MAX_DESPONDENCY                 255
#define MAX_ENERGY                      255
#define DESPONDENCY_BOOST_KILLED_FOE    32
#define SOLDIERS_RECRUIT_GAP            20
#define MIN_AI_MOVEMENT_ENERGY          96

#define DAWN_ENERGY_BOOST               10
#define DAWN_ENERGY_BOOST_AI            20

        // MAX 128
        enum mxterrain_t {
            
            // lom
            TN_PLAINS           =    0,
            TN_CITADEL          =    1,
            TN_FOREST           =    2,
            TN_HENGE            =    3,
            TN_TOWER            =    4,
            TN_VILLAGE          =    5,
            TN_DOWNS            =    6,
            TN_KEEP             =    7,
            TN_SNOWHALL         =    8,
            TN_LAKE             =    9,
            TN_FROZENWASTE      =    10,
            TN_RUIN             =    11,
            TN_LITH             =    12,
            TN_CAVERN           =    13,
            TN_MOUNTAIN         =    14,
            TN_UNUSED_15        =    15, // Used to be ARMY
            
            // NOTE: There is a mapping problem here between tiled and TME
            // this needs to be resolved and may need to deal
            // with backward compatability issues
            
            // ddr
            TN_PLAINS2          =    16,
            
            TN_MOUNTAIN2        =    17,
            TN_FOREST2          =    18,
            TN_HILLS            =    19,
            TN_GATE             =    20, // tunnel exit/entrance
            TN_TEMPLE           =    21, // tunnel exit/entrance
            TN_PIT              =    22, // tunnel exit/entrance
            TN_PALACE           =    23, // tunnel exit/entrance
            TN_FORTRESS         =    24,
            TN_HALL             =    25,
            TN_HUT              =    26,
            TN_WATCHTOWER       =    27,
            TN_CITY             =    28,
            TN_FOUNTAIN         =    29,
            TN_STONES           =    30,
            TN_ICYWASTE         =    31,
            TN_UNUSED_32        =    32, // MIST
            //TN_UNUSED_33        =    33, // ARMY2
                
            // citadel
            TN_LAND             =    33,
            TN_ISLE             =    34,
            TN_LAKELAND         =    35,
            TN_PLAIN            =    36,
            TN_PLAINS3          =    37,
            TN_FOREST3          =    38,
            TN_CASTLE           =    39,
            TN_TREES            =    40,
            TN_MOUNTAIN3        =    41,
            TN_ICY_MOUNTAIN     =    42,
            TN_DOWNS3           =    43,
            TN_HILLS3           =    44,
            TN_FOOTHILLS        =    45,
            TN_VALLEY           =    46,
            TN_BAY              =    47,
            TN_SEA              =    48,
            TN_RIVER            =    49,
            TN_MARSH            =    50,
            TN_LAKE3            =    51,
            TN_UNUSED_52        =    52,
            TN_UNUSED_53        =    53,
            TN_UNUSED_54        =    54,
            TN_MIST             =    55,
            TN_DOCK             =    56,

            TN_NONE             =    127,

        };

        enum mxbattlestatus_t {
            BA_NONE,
            BA_CONTINUES,
            BA_FRIEND,
            BA_FOE,
        };

        enum mxwait_t {
            WM_NONE,
            WM_OVERNIGHT,
            WM_FOREVER,
        };

        enum command_t {
            CMD_NONE,
            CMD_MOVE,
            CMD_APPROACH,
            CMD_RECRUITMEN,
            CMD_POSTMEN,
            CMD_ATTACK,
            CMD_FIGHT,
            CMD_REST,
            CMD_HIDE,
            CMD_UNHIDE,
            CMD_SEEK,
            CMD_TAKEOBJECT,
            CMD_DROPOBJECT,
            CMD_WAIT,
            CMD_APPROACHED,
        };

        enum mxcommanding_t {
            CMDG_ALL,
            CMDG_AVAILABLE,
            CMDG_WAITING,
            CMDG_CURRENTLOC,
            CMDG_LOYAL,
        };

        enum mxarmytype_t {
            AT_NONE,
            AT_CHARACTER,
            AT_REGIMENT,
            AT_STRONGHOLD,
        };

        enum mxorders_t {
            OD_NONE                     =    0,
            // regiment
            OD_GOTO                     =    1,
            OD_WANDER                   =    2,
            OD_FOLLOW                   =    3,
            OD_ROUTE                    =    4,
            OD_DELAYED_WANDER           =    5,
            OD_HOLD                     =    6,
#if defined(_DDR_)
            // character
            OD_FOLLOW_LIEGE             =    7,  // 0
            OD_FOLLOW_FOE               =    8,  // 1
            OD_FIND_OBJECT              =    9,  // 2
            OD_HOME                     =    10, // 3
#endif
        };

        enum m_objective_t    {
            MO_NONE                     =    0,
            MO_MINOR                    =    1,
            MO_MAJOR                    =    2,
            MO_FLAG                     =    3,
        };

        enum m_condition_t {
            MC_NONE                     =    0,
            MC_STRONGHOLD_TAKEN         =    1,
            MC_DESTROY_OBJECT           =    2,
            MC_CHARACTER_DEAD           =    3,
            MC_MISSION_COMPLETE         =    4,
            MC_STRONGHOLD_FALLEN        =    5,
            MC_SAME_LOCATION            =    6,
        };

        enum m_action_t {
            MA_NONE                     =    0,
            MA_DISABLE                  =    1,
            MA_ENABLE                   =    2,
        };

        enum m_gameover_t {
            MG_NONE                     =    0,
            MG_WIN                      =    1,
            MG_LOSE                     =    2
        };

#if defined(_CITADEL_)
        enum mxquest_t {
            QS_NONE                     =    0,
            QS_RECRUIT,
            QS_JOIN,
            QS_KILL,
            QS_RESCUE,
            QS_FOLLOW,
            QS_GOTO,
            QS_GUARD,
            QS_SEIZE,
            QS_FIND,
            QS_TAKE,
            QS_DESTROY,
            QS_REST,
        };

        enum mxpurpose_t {
            PU_NONE                     =    0,
            PU_DEFEND_HOMELAND,
            PU_DARK_FEY,
            PU_RANDOMLY_WANDER,
            PU_BE_A_HOSTAGE,
        };

        enum mxreaction_t {
            RE_RETURN_HOME              =    0,
            RE_STAND_FIRM,
            RE_TAKE_BACK_STRONGHOLD,
            RE_ATTACK_ENEMY,
            RE_HELP_NEIGHBOUR,
            RE_RETREAT,
            RE_GATHER_STRENGTH,
            RE_COUNTER_THREAT,
            RE_LEND_SERVICE,
        };

        enum mxdanger_t {
            LS_AT_PEACE                 =    0,
            LS_TROUBLED,
            LS_THREATENED,
            LS_MENACED,
            LS_IN_DANGER,
            LS_IN_PERIL,
            LS_UNDER_ATTACK,
            LS_SUBJUGATED,
        };

        enum mxrealmstatus_t {
            RS_UNFETTERED               =    0,
            RS_AT_RANSOM,
            RS_BLOOD_FEUD,
            RS_INTERREGNUM,
        };

        enum mxquestnews_t {
            QN_NONE                     =    0,
            QN_DONE,                    // the quest is over, and he waits for orders
            QN_FAILED,                  // what he went for is gone - dead, taken, or out of reach
            QN_REFUSED,                 // the lord he went to recruit would not be persuaded
            QN_OFFENDED,                // ...and was offended, and set upon him
            QN_BLOCKED,                 // the enemy stands in his road
            QN_IMPATIENT,               // left waiting too long, he has set out on a quest of his own
        };
#endif

#if defined(_DDR_) || defined(_CITADEL_)
        enum mxobjpower_t {
            OP_NONE                     =   0,
            OP_PERSUASION               =   1,
            OP_PROTECTION               =   2,
            OP_BATTLE                   =   3,
            OP_SWIFTNESS                =   4,
            OP_CONTROL                  =   5, // mooon ring
            OP_FEAR                     =   6, // ice crown
            
            OP_ATTACK,
            OP_ATTACK_DDR,
            OP_SHELTER,
            OP_SHELTER_DDR,
            OP_GUIDANCE,
            OP_GUIDANCE_DDR,
            OP_NO_ENERGY,
            OP_FULL_ENERGY,
            OP_NIGHT,
            OP_DAWN,
            OP_HORSE,
            OP_FULL_DESPONDANCE,
            OP_NO_DESPONDANCE,
            OP_FULL_TIREDNESS,
            OP_NO_TIREDNESS,
            OP_DWARF_INVINCIBLE,        // Widowmaker
            OP_FEY_BLADE,               // Aranath
            OP_GIANT_STRENGTH,          // Skullcrusher
            OP_LONE_SWIFTNESS,          // Swiftwing
            OP_BATTLE_TIRELESS,         // Stormblade
            OP_ARAKAI_LOYALTY,          // Bloodbringer
        };

        enum mxobjtype_t {
            OT_NONE                     =   0,
            OT_CROWN,
            OT_RUNES,
            OT_BOW,
            OT_SPEAR,
            OT_SWORD,
            OT_AXE,
            OT_SPELL,
            OT_HAMMER,
            OT_RING,
        };
        
        enum mxkilledby_t {
            KB_NONE,
            KB_LORD,
            KB_LORD_OBJECT,
            KB_NASTY,
            KB_ARMY,
        };

#endif

        enum infotype_t {
            INFO_NONE                   =    0,
            INFO_AREAINFO               =    1,
            INFO_ATTRIBUTEINFO          =    2,
            INFO_DIRECTIONINFO          =    3,
            INFO_GENDERINFO             =    4,
            INFO_OBJECT                 =    5,
            INFO_RACEINFO               =    6,
            INFO_TERRAININFO            =    7,
            INFO_UNITINFO               =    8,
            INFO_ARMY                   =    9,
            INFO_CHARACTER              =    10,
            INFO_LOCATIONINFO           =    11,
            INFO_REGIMENT               =    12,
            INFO_ROUTENODE              =    13,
            INFO_STRONGHOLD             =    14,
            //INFO_OBJECT               =    15,
            INFO_UNIT                   =    16,
            INFO_ARMYTOTAL              =    17,
            INFO_MAPLOCATION            =    18,
            INFO_STRING                 =    19,
            INFO_MEMORYITEM             =    20,
            INFO_COMMANDINFO            =    21,
            INFO_PLACE                  =    22,
            // skip 23
            // skip 24
            // skip 25
#if defined(_DDR_)
            INFO_OBJECT_POWER           =    26,
            INFO_OBJECT_TYPE            =    27,
#endif
};

        enum id_type_t {
            IDT_NONE                    =    0,
            IDT_AREAINFO                =    1,
            IDT_ATTRIBUTEINFO           =    2,
            IDT_DIRECTIONINFO           =    3,
            IDT_GENDERINFO              =    4,
            IDT_OBJECT                  =    5,
            IDT_RACEINFO                =    6,
            IDT_TERRAININFO             =    7,
            IDT_UNITINFO                =    8,
            IDT_ARMY                    =    9,
            IDT_CHARACTER               =    10,
            IDT_LOCATIONINFO            =    11,
            IDT_REGIMENT                =    12,
            IDT_ROUTENODE               =    13,
            IDT_STRONGHOLD              =    14,
            //IDT_OBJECT                =    15,
            IDT_UNIT                    =    16,
            IDT_ARMYTOTAL               =    17,
            IDT_LOCATION                =    18,
            IDT_STRING                  =    19,
            IDT_MEMORYITEM              =    20,
            IDT_COMMANDINFO             =    21,
            IDT_PLACE                   =    22,
            IDT_MISSION                 =    23,
            IDT_VICTORY                 =    24,
            IDT_MAPLOCATION             =   25,
            
#if defined(_DDR_) || defined(_CITADEL_)
            IDT_OBJECT_POWER            =   26,
            IDT_OBJECT_TYPE             =   27,
#endif
        };

        enum SYSTEMSTRING {
        
        
        
            SS_ADVERBS,             //0
            SS_NUMBERS,
            SS_ENERGYTOKENS,
            SS_FEARTOKENS,
            SS_COURAGETOKENS,
            SS_DEFAULT_TERRAIN,
            SS_LOCATION_DOMAIN,
            SS_LOCATION_NOTDOMAIN,
            SS_DAWN,
            SS_NIGHT,
            SS_THINGATLOCATION,     // 10
            SS_RECRUITMEN,
            SS_POSTMEN,
            SS_ITISNIGHT,
            SS_ITISDAWN,
            SS_LESSTHAN,
            SS_HOURSOFDAY,
            SS_CHARACTER_ENERGY,
            SS_CHARACTER_FEAR,
            SS_CHARACTER_COURAGE,
            SS_CARRYNOTHING,        // 20
            SS_CARRYING,
            SS_KILLED_OBJECT,
            SS_KILLED_BATTLE,
            SS_HIDDEN,
            SS_MUSTFIGHT,
            SS_MESSAGE1,
            SS_MESSAGE2,
            SS_MESSAGE3,
            SS_MESSAGE4,
            SS_MESSAGE5,            // 30
            SS_MESSAGE6,
            SS_SEEK,
            SS_FIGHT,
            SS_GUIDANCE1,
            SS_GUIDANCE2,
            SS_SEEK_NOTHING,
            SS_BATTLE1,
            SS_BATTLE_NONE,
            SS_BATTLE_WARRIORS,
            SS_BATTLE_RIDERS,           // 40
            SS_BATTLE_WARRIORS_RIDERS,
            SS_BATTLE_CHARACTER_SLEW,
            SS_BATTLE_WARRIORS_SLEW,
            SS_BATTLE_RIDERS_SLEW,
            SS_BATTLE_VICTORY_FREE,
            SS_BATTLE_VICTORY_ENEMY,
            SS_BATTLE_VICTORY_NONE,
            SS_ARMY_CHARACTER_COMMANDS,
            SS_ARMY_CHARACTER_WARRIORS,
            SS_ARMY_CHARACTER_RIDERS,   // 50
            SS_ARMY_NONE,
            SS_ARMY_WARRIORS,
            SS_ARMY_RIDERS,
            SS_ARMY_WARRIORS_RIDERS,
            SS_TERRAIN_PLURAL,
            SS_TERRAIN_SINGLE,
            SS_AREA_PREFIXED,
            SS_DEFEAT1,
            SS_DEFEAT2,                 // Luxor Dead, Game Over
            SS_DEFEAT3,                 // 60
            SS_VICTORY1,
            SS_VICTORY2,
            SS_VICTORY3,
            SS_VICTORY4,
            SS_VICTORY5,
            SS_VICTORY6,
            SS_ZEROTOKENS,
            SS_WARRIORS_RIDERS,
            SS_MESSAGE7,
            SS_BATTLE2,                 // 70
            SS_BATTLE3,
            SS_PLURALTOKENS,
            SS_STRONGHOLD1,
            SS_STRONGHOLD2,
            SS_STRONGHOLD3,
            SS_FIGHT2,
            SS_FIGHT3,
            SS_FIGHT4,
            SS_PREFIX_HERE,
            SS_PREFIX_AHEAD,        // 80
            SS_PREFIX_DIRECTION,
            SS_SEEK_MSG1,
            SS_SEEK_MSG2,
            SS_SEEK_MSG3,
            SS_SEEK_MSG4,
            SS_OBJECT_NAME,
            SS_OBJECT_POWER,
            SS_OBJECT_FULL_DESCRIPTION,
            SS_VICTORY7,
            SS_MESSAGE8,
            SS_CHARACTER_CANNOT_CONTINUE,
            
            // DDR
            SS_DESPONDENTTOKENS=92,
            SS_RECKLESSTOKENS=93,
            SS_CHAR_DESPONDENCY_TIRED=94,
            SS_LIEGE=95,
            SS_FOE=96,
            SS_TRAITS=97,
            SS_TUNNEL=98,
            SS_GROUP_LEADER=99,
            SS_GROUP_FOLLOWER=100,
            
            SS_LOYAL_TO=101,
            SS_BATTLE_PREPARES_BATTLE=102,
            SS_KILLED_BY=103,
            SS_KILLED_IN_BATTLE=104,
            
            SS_KILLED_BY_OBJECT=105,
            SS_KILLED_BY_BATTLE_OBJECT=106,
            SS_KILLED_BY_LORD=107,
            SS_THINK_AGAIN=108,
            SS_SPARE_5=109,
            SS_SEES_1=110,
            SS_SEES_2=111,
            SS_SEES_3=112,
            SS_LOCATION_PREP_1=113,
            SS_LOCATION_PREP_2=114,
            SS_CHARACTER_DEAD=115,          // Morkin, Shareth dead - game over
            SS_CHARACTER_HERE=116,
            SS_SHARETH_DEAD=117,
            SS_OBJECT_USE_1=118,
            SS_OBJECT_USE_2=119,
            SS_OBJECT_USE_3=120,
            SS_OBJECT_USE_4=121,
            SS_MESSAGE_MIST=122,
            SS_TOKENS_VICTORY=123,
            SS_PRISONER=124,                // a lord held hostage, said in place of SS_MESSAGE7
            SS_CHARACTER_TITLE=125,         // "{char:name} is {char:title}", for a lord with a title

            SS_QUEST_RECRUIT=126,
            SS_QUEST_JOIN,
            SS_QUEST_KILL_LORD,
            SS_QUEST_KILL_HOST,
            SS_QUEST_RESCUE,
            SS_QUEST_FOLLOW,
            SS_QUEST_GOTO,
            SS_QUEST_GUARD,
            SS_QUEST_SEIZE,
            SS_QUEST_FIND,
            SS_QUEST_TAKE,
            SS_QUEST_DESTROY,
            SS_QUEST_REST,

            SS_QUEST_NEWS_DONE,
            SS_QUEST_NEWS_FAILED,
            SS_QUEST_NEWS_REFUSED,
            SS_QUEST_NEWS_OFFENDED,
            SS_QUEST_NEWS_BLOCKED,
            SS_QUEST_NEWS_IMPATIENT,
            SS_QUEST_NEWS_REPORT,
            SS_QUEST_NEWS_LINE,
            SS_QUEST_NEWS_TITLE,
            SS_QUEST_NEWS_HEADING,

            SS_QUEST_PICK_GOTO,
            SS_QUEST_PICK_GUARD,

            SS_QUEST_ASK_RECRUIT,
            SS_QUEST_ASK_JOIN,
            SS_QUEST_ASK_KILL,
            SS_QUEST_ASK_RESCUE,
            SS_QUEST_ASK_FOLLOW,
            SS_QUEST_ASK_SEIZE,
            SS_QUEST_ASK_FIND,
            SS_QUEST_ASK_TAKE,
            SS_QUEST_ASK_DESTROY,

            SS_QUEST_NAME_RECRUIT,
            SS_QUEST_NAME_JOIN,
            SS_QUEST_NAME_KILL,
            SS_QUEST_NAME_RESCUE,
            SS_QUEST_NAME_FOLLOW,
            SS_QUEST_NAME_GOTO,
            SS_QUEST_NAME_GUARD,
            SS_QUEST_NAME_SEIZE,
            SS_QUEST_NAME_FIND,
            SS_QUEST_NAME_TAKE,
            SS_QUEST_NAME_DESTROY,
            SS_QUEST_NAME_REST,
            SS_QUEST_STRONGHOLD,
            SS_QUEST_BACK,
            SS_QUEST_HELD,
            SS_QUEST_STATUS,
            SS_WRAITH,
            SS_DUNGEON_FREED,
            SS_DUNGEON_FOUND,
            SS_QUEST_ACTION,
            SS_QUEST_CHOOSE,
            SS_LUXOR_EXECUTED,
            SS_FREE_MUSTER,
            SS_DUNGEON,
            SS_DUNGEON_PREP,
            SS_GARRISON,
            SS_RECRUIT_CHOOSE,
            SS_RECRUIT_PEOPLE,

            SS_MAX_STRINGS = 255
        };

        enum PLURAL {
            PLURAL_HAS=0,
            PLURAL_DAY=2,
            };

        enum RULEFLAGS : u64 {
            RF_IMPASSABLE_MOUNTAINS         = MXBIT(0),
            RF_AI_IMPASSABLE_MOUNTAINS      = MXBIT(1),
            RF_ADD_MOUNTAIN_PASSES          = MXBIT(2),
            RF_SOLE_MOUNTAINEER             = MXBIT(3),
            RF_LOM_FEY_RECRUIT_OFF          = MXBIT(4),
            RF_FAST_TUNNELS                 = MXBIT(5),
            RF_DDR_MOVEMENT_SPECTRUM        = MXBIT(6),
            RF_DDR_MOVEMENT_C64             = MXBIT(7),
            RF_DDR_BETTER_ARMIES            = MXBIT(8),
            RF_LOM_FEY_RECRUIT_NOVEL        = MXBIT(9),
            RF_DDR_CIRCULAR_LIEGE_FIX       = MXBIT(10),
            RF_DDR_LORD_DEATH_LOM           = MXBIT(11),
            RF_LOM_REPLENISH_THINGS         = MXBIT(12),
            RF_LOM_REPLENISH_RANDOM         = MXBIT(13),
            RF_DDR_TUNNEL_SEARCH            = MXBIT(14),
            RF_NONE                         = 0,
#if defined(_DDR_)
            RF_DEFAULT                      = RF_DDR_CIRCULAR_LIEGE_FIX | RF_DDR_TUNNEL_SEARCH,
#else
            RF_DEFAULT                      = RF_NONE,
#endif
            RF_DDR_MOVEMENT_MASK            = RF_DDR_MOVEMENT_SPECTRUM|RF_DDR_MOVEMENT_C64,
            RF_LOM_FEY_RECRUIT_MASK         = RF_LOM_FEY_RECRUIT_OFF | RF_LOM_FEY_RECRUIT_NOVEL,
        };

#ifdef _DEFINE_ENUMS_
    }
    // namespace enums
}
// namespace tme
#endif


namespace tme {

// Foward Prototypes
    
    mxid MakeLocId(s16 x, s16 y);
    mxid MakeMapLocId(s16 x, s16 y);
    s16 GetLocX(mxid id);
    s16 GetLocY(mxid id);
    

#define MXSUCCESS(x)                    (x > 0)
#define MXFAILED(x)                     (x <= 0)

// normal idt
#define MAKE_ID(type,id)                (mxid)(((type)<<24)|id)
#define ID_TYPE(id)                     (id_type_t)((id>>24)&0xff)
#define GET_ID(id)                      (id&0x00ffffff)
// army idt
#define MAKE_ARMYID(x,y)                MAKE_ID(IDT_ARMY,((x<<16)|y))
#define GET_ARMYIDTYPE(id)              ((id>>16)&0xff)
#define GET_ARMYID(id)                  (id&0xffff)
// location idt

#define PREV_DIRECTION(x)               ((mxdir_t)((x-1)&7))
#define NEXT_DIRECTION(x)               ((mxdir_t)((x+1)&7))

#define MAKE_MAPLOCID(x,y)              MakeMapLocId((s16)x,(s16)y)
#define MAKE_LOCID(x,y)                 MakeLocId((s16)x,(s16)y)
#define GET_LOCIDX(id)                  GetLocX(id)
#define GET_LOCIDY(id)                  GetLocY(id)

#define CLEARINFOSTRUCT(x,t)            x = {}; x.id = MAKE_ID(t,0); x.size = sizeof(x);
#define CLEARINFOSTRUCTPTR(ptr,t,s) \
        memset(ptr,0,sizeof(s)); \
        ptr->id = MAKE_ID(t,0); \
        ptr->size = sizeof(s);
    
#define ID_4CC(ch0,ch1,ch2,ch3) \
        (u32)((DWORD)(BYTE)(ch0) \
        | ((DWORD)(BYTE)(ch1) << 8) \
        | ((DWORD)(BYTE)(ch2) << 16) \
        | ((DWORD)(BYTE)(ch3) << 24 ))
        
#define TERRAIN_VARIANT(x,y)            (x|(y*<<6))

    typedef struct callback_t {
        enum type_t {
            none    = 0,
            //msg     = 1,
            gameover= 2,
            //battle    = 4,
            initprogress = 5,
        };

        type_t    type;
    } callback_t ;

    typedef struct battle_callback_t : callback_t {
        int             initiative;
        int             idChar;
        int             idFriend;
        int             idFoe;
        int             amount;
        void*           armyFriend;
        void*           armyFoe;
    } battle_callback_t ;

    typedef struct message_callback_t : callback_t {
        char*           message;
    } message_callback_t ;

    typedef struct gameover_callback_t : callback_t {
        m_gameover_t    condition;
    } gameover_callback_t ;

    typedef struct init_callback_t : callback_t {
        const char*     stage;
    } init_callback_t ;

    typedef void (*PFNNIGHTCALLBACK)( callback_t* );
    typedef void (*PFNINITCALLBACK)( callback_t* );
    typedef bool (*PFNSERIALIZE)( u32 version, chilli::lib::archive& ar );
    typedef MXRESULT (*PFNCOMMAND)( const std::string& arg, variant argv[], u32 argc);
    
    
//
    typedef struct loc_t {
        static const loc_t ZERO;
        static const loc_t INVALID;
        
        s32                x;
        s32                y;
        
        loc_t()                             { this->x=0; this->y=0; }
        loc_t(s32 x, s32 y )                { this->x=x; this->y=y; }
    
        void operator+=(loc_t value)        { x += value.x; y += value.y; }
        void operator-=(loc_t value)        { x -= value.x; y -= value.y; }
        
        loc_t operator+(loc_t value) const  { return loc_t(x + value.x, y + value.y); }
        loc_t operator-(loc_t value) const  { return loc_t(x - value.x, y - value.y); }

        bool operator==(const loc_t value) const  { return (x == value.x && y == value.y); }
        
        s32 distance ( const loc_t& loc )
        {
        s32 high, low;
            high = ABS((s32)x - (s32)loc.x);
            low = ABS((s32)y - (s32)loc.y);
            high += low;
            return high;
        }
        
    
    } loc_t ;

    typedef struct panloc_t {
        loc_t               location;        // location
        u32                 size;            // size of location 0-7
        f32                 scale;           // float scaling version of size based on 1.0 = 128x128
        point               screen;          // screen position when rendered in a 512x384 screen
    } panloc_t ;

    typedef struct info_t {
        size_t              size;           // size of structure
        mxid                id;             //
    } info_t ;

    typedef struct mxinfo_t : public tme::info_t {
        flags64             flags;
        std::string         name;
        void*               userdata;
    } mxinfo_t ;

    typedef struct mxitem_t : public tme::info_t {
        loc_t               location;
        flags64             flags;
        void*               userdata;
    } mxitem_t ;

    //typedef struct charimages_t {
    //    u32                shield;
    //    u32                face;
    //    u32                body;
    //} charimages_t ;

    typedef struct battle_t {
        loc_t               location;
        u32                 killed;
        mxbattlestatus_t    status;
    } battle_t ;

    typedef struct recruitment_t {
        u32                group;
        u32                by;
    } recruitment_t ;
    
    namespace flags {

        // interface flags
        enum SELECTIONFLAGS {
            slf_none            = 0,
            slf_all             = MXBIT(1),
            slf_tunnel          = MXBIT(2),
            slf_dead            = MXBIT(3),
        };

        enum ENTITYFLAGS {
            et_disabled         = MXBIT(31),
        };

        enum MISSIONFLAGS {
            mf_complete         = MXBIT(0),     // this score has been completed
            //mf_enabled        = MXBIT(1),     // this score is enabled
            mf_any              = MXBIT(2),     // any reference will do
        };
        enum VICTORYFLAGS {
            vf_gameover         = MXBIT(0),     // this victory condition triggers game over
            //vf_enabled        = MXBIT(1),     // this victory condition is enabled
            vf_complete         = MXBIT(2),
        };

        enum LOCATIONINFOFLAGS {
            lif_moveforward     = MXBIT(0),     // can we move into the location we are looking at?
            lif_seek            = MXBIT(1),     // can we do a search - always true at present
            lif_hide            = MXBIT(2),     // can the character hide here?
            lif_fight           = MXBIT(3),     // is there anything to fight, and can the <character> do it?
            lif_recruitchar     = MXBIT(4),     // is there a lord to fight?
            lif_recruitmen      = MXBIT(5),     // are there any soldiers to recruit, and can the <character> do it
            lif_guardmen        = MXBIT(6),     // could the <character> place and men on guard
            lif_enterbattle     = MXBIT(7),     // can we enter into battle?
            lif_enter_tunnel    = MXBIT(8),     // can we enter tunnel
            lif_exit_tunnel     = MXBIT(9),     // can we exit tunnel
            lif_rest            = MXBIT(10),    // can we rest
            lif_give            = MXBIT(11),    // can we give
            lif_take            = MXBIT(12),    // can we take
            lif_use             = MXBIT(13),    // can we use
            lif_blocked         = MXBIT(14),    // way forward is blocked
            lif_unhide          = MXBIT(15),    // hidden and can unhide
            lif_dismount        = MXBIT(16),    // can dismount from horse
            lif_enter_dungeon   = MXBIT(17),    // can we enter dungeon
            lif_exit_dungeon    = MXBIT(18),    // can we exit dungeon
        };

        enum MAPFLAGS {
            mf_tunnnelendpoints = MXBIT(1),     // map supports tunnel entrance/exit flags
            mf_impassablelocations = MXBIT(2),  // map supports impassable locations
        };

        enum LOCATIONFLAGS { // 28 bits
            lf_mist             = MXBIT(0),     // location has mist
            lf_tunnel           = MXBIT(1),     // location has tunnel
            lf_creature         = MXBIT(2),     // location has creature - Deprecate
            lf_character        = MXBIT(3),     // character in location
            lf_army             = MXBIT(4),     // army at location
            lf_seen             = MXBIT(5),     // has been seen by the mapper
            lf_domain           = MXBIT(6),     // special domain
            lf_special          = MXBIT(7),     // is interesting
            lf_impassable       = MXBIT(8),     // location is impassable
            lf_stronghold       = MXBIT(9),     // stronghold at location
            lf_routenode        = MXBIT(10),    // routenode at location
            lf_respawn          = MXBIT(11),    // thing will respawn at location
            lf_unused13         = MXBIT(12),    // ** currently not used **
            lf_tunnel_small     = MXBIT(13),    // tunnel is a confined space
            lf_tunnel_exit      = MXBIT(14),    // can exit tunnel here
            lf_tunnel_entrance  = MXBIT(15),    // can enter tunnel here
            lf_looked_at        = MXBIT(16),    // has been stood in front of
            lf_visited          = MXBIT(17),    // player has visited this location
            lf_tunnel_looked_at = MXBIT(18),    // player has seen the tunnel
            lf_tunnel_visited   = MXBIT(19),    // player has visited the tunnel location
            lf_tunnel_object    = MXBIT(20),    // object/thing is in tunnel
            lf_object           = MXBIT(21),    // object to take

            lf_unused23         = MXBIT(22),    // ** currently not used **
            lf_unused24         = MXBIT(23),    // ** currently not used **
            lf_unused25         = MXBIT(24),    // ** currently not used **
            lf_unused26         = MXBIT(25),    // ** currently not used **
            lf_unused27         = MXBIT(26),    // ** currently not used **
            lf_unused28         = MXBIT(27),    // ** currently not used **
            
            lf_tunnel_flags_mask = lf_tunnel
                | lf_tunnel_small
                | lf_tunnel_exit
                | lf_tunnel_entrance
                | lf_tunnel_looked_at
                | lf_tunnel_visited
                | lf_tunnel_object
        };

        enum CHARACTERFLAGS : u64 {
            cf_hidden           = MXBIT(0),     // currently hiding
            cf_riding           = MXBIT(1),     // currently riding
            cf_alive            = MXBIT(2),     // alive
            cf_recruited        = MXBIT(3),     // currently recruited
            cf_army             = MXBIT(4),     // allowed an army
            cf_hide             = MXBIT(5),     // allowed to hide
            cf_horse            = MXBIT(6),     // allowed a horse
            cf_moonring         = MXBIT(7),     // allowed the moonring

            // these should be user defined for the scenario
            // lom
            cf_icecrown         = MXBIT(8),     // allowed the icecrown
            cf_destroyicecrown  = MXBIT(9),     // can destroy the ice crown
            // lom
            
            // ddr
            cf_allowedwarriors  = MXBIT(10),    // can have warriors
            cf_allowedriders    = MXBIT(11),    // can have riders
            // ddr

            cf_ai               = MXBIT(12),    // character is an AI character
            cf_killed_foe       = MXBIT(13),    // character killed his foe
            
            // citadel
            cf_major            = MXBIT(14),    // is a major character
            cf_location         = MXBIT(15),    // has a fixed location
            // citadel
            
            cf_resting          = MXBIT(16),    // currently resting
            cf_inbattle         = MXBIT(17),    // currently in battle
            cf_wonbattle        = MXBIT(18),    // just won a battle
            cf_tunnel           = MXBIT(19),    // currently in a tunnel
            cf_usedobject       = MXBIT(20),    // has used his special object (DDR)
            cf_followers        = MXBIT(21),    // has followers
            cf_preparesbattle   = MXBIT(22),    // prepares to do battle
            cf_approaching      = MXBIT(23),    // we are approaching a lord (DDR)
            cf_battleover       = MXBIT(24),    // character will not fight again this round
            
            // citadel
            cf_prisoner         = MXBIT(25),    // held hostage, and freed by being recruited
            cf_friendly         = MXBIT(26),    // is friendly
            cf_interest         = MXBIT(27),    // is of interest
            cf_knowledge        = MXBIT(28),    // has special knowledge
            cf_control          = MXBIT(29),    // is under control
            cf_watch            = MXBIT(30),    // is being watched
            cf_dungeon          = MXBIT(31),    // currently in a dungeon
            cf_available        = MXBIT(32),    // 
            // citadel
            
        };

        enum CHARACTERTRAITS {
            // +ve
            ct_good             = MXBIT(0),
            ct_strong           = MXBIT(1),
            ct_forceful         = MXBIT(2),
            ct_generous         = MXBIT(3),
            ct_stubborn         = MXBIT(4),
            ct_brave            = MXBIT(5),
            ct_swift            = MXBIT(6),
            ct_loyal            = MXBIT(7),
            // -ve
            ct_evil             = MXBIT(8),
            ct_weak             = MXBIT(9),
            ct_reticent         = MXBIT(10),
            ct_greedy           = MXBIT(11),
            ct_fawning          = MXBIT(12),
            ct_coward           = MXBIT(13),
            ct_slow             = MXBIT(14),
            ct_treacherous      = MXBIT(15),
        };

        enum REGIMENTFLAGS {
            rf_direct           = MXBIT(0),     // regiment will directly do their command
            rf_inbattle         = MXBIT(17),    // currently in battle
            rf_tunnel           = MXBIT(19),    // currently in a tunnel
        };

        enum OBJECTFLAGS {
            of_fight            = MXBIT(0),     // object can be fought
            of_pickup           = MXBIT(1),     // object can be picked up
            of_drop             = MXBIT(2),     // object can be dropped
            of_weapon           = MXBIT(3),     // object is a weapon
            of_see              = MXBIT(4),     // object can be seen
            of_remove           = MXBIT(5),     // object is removed from map when found
            of_unique           = MXBIT(6),     // object is unique
            of_enabled          = MXBIT(7),     // object is enabled
            of_recruitment      = MXBIT(8),     // object can help with recruitment
            of_randomstart      = MXBIT(9),     // object starts randomly on map
            of_respawn          = MXBIT(10),    // object respawns on the map once removed
            of_destroyed        = MXBIT(11),    // object has been destroyed
        };

        enum TERRAININFOFLAGS {
            tif_plural          = MXBIT(0),     // terrain has plural
            tif_block           = MXBIT(1),     // terrain blocks movement? ( not implemented )
            tif_interesting     = MXBIT(2),     // terrain is interesting
            tif_army            = MXBIT(3),     // army is visible at terrain
        };
        
        // citadel
        enum CHARACTERQUALITIES : u64 {
            qf_none                = 0,
            // +ve
            qf_brave               = MXBIT(0),
            qf_farsighted          = MXBIT(1),
            qf_selfless            = MXBIT(2),
            qf_bold                = MXBIT(3),
            qf_kind                = MXBIT(4),
            qf_warmhearted         = MXBIT(5),
            qf_gentle              = MXBIT(6),
            qf_generous            = MXBIT(7),
            qf_quickwitted         = MXBIT(8),
            qf_talkative           = MXBIT(9),
            qf_homeloving          = MXBIT(10),
            qf_eager               = MXBIT(11),
            qf_energetic           = MXBIT(12),
            qf_tireless            = MXBIT(13),
            qf_modest              = MXBIT(14),
            qf_passionate          = MXBIT(15),
            qf_reliable            = MXBIT(16),
            qf_gallant             = MXBIT(17),
            qf_charming            = MXBIT(18),
            qf_loyal               = MXBIT(19),
            qf_gregarious          = MXBIT(20),
            qf_peaceable           = MXBIT(21),
            qf_polite              = MXBIT(22),
            qf_submissive          = MXBIT(23),
            qf_patient             = MXBIT(24),
            qf_levelheaded         = MXBIT(25),
            qf_persuasive          = MXBIT(26),
            qf_knowledgeable       = MXBIT(27),
            qf_naive               = MXBIT(28),
            qf_hottempered         = MXBIT(29),
            qf_mightywarrior       = MXBIT(30),
            qf_superbleader        = MXBIT(31),
            // -ve
            qf_cowardly            = MXBIT(32),
            qf_reckless            = MXBIT(33),
            qf_selfish             = MXBIT(34),
            qf_cautious            = MXBIT(35),
            qf_cruel               = MXBIT(36),
            qf_coldhearted         = MXBIT(37),
            qf_vicious             = MXBIT(38),
            qf_greedy              = MXBIT(39),
            qf_slowwitted          = MXBIT(40),
            qf_tightlipped         = MXBIT(41),
            qf_restless            = MXBIT(42),
            qf_apathetic           = MXBIT(43),
            qf_languid             = MXBIT(44),
            qf_easilytired         = MXBIT(45),
            qf_arrogant            = MXBIT(46),
            qf_passionless         = MXBIT(47),
            qf_headstrong          = MXBIT(48),
            qf_malicious           = MXBIT(49),
            qf_repulsive           = MXBIT(50),
            qf_treacherous         = MXBIT(51),
            qf_solitary            = MXBIT(52),
            qf_bloodthirsty        = MXBIT(53),
            qf_provocative         = MXBIT(54),
            qf_domineering         = MXBIT(55),
            qf_impatient           = MXBIT(56),
            qf_mad                 = MXBIT(57),
            qf_unconvincing        = MXBIT(58),
            qf_ignorant            = MXBIT(59),
            qf_sceptical           = MXBIT(60),
            qf_thickskinned        = MXBIT(61),
            qf_feeblewarrior       = MXBIT(62),
            qf_pitifulleader       = MXBIT(63),
        };
        // citadel
    }
    // namespace flags


    // How much of an army Luxor believes he saw. Armies seen at a distance are of unknown size.
    enum mxmemory_size_t {
        MS_UNKNOWN,
        MS_SMALL,
        MS_MEDIUM,
        MS_LARGE
    };

    enum mxmemory_type_t {
        MT_ARMY,        // an enemy army (regiments and/or an enemy stronghold garrison)
        MT_LORD         // a lord not under Luxor's command
    };

    typedef struct memory_item_t {
        mxmemory_type_t     type;
        mxmemory_size_t     size;
        loc_t               location;
        u32                 id;         // the lord (MT_LORD)
        u32                 age;        // days
        u32                 max_age;    // days before it is forgotten
    } memory_item_t;

    typedef struct company_t {
        mxrace_t            race;
        u32                 total;
    } company_t;

    // mxgridref
    class mxgridref : public loc_t
    {
    public:
        mxgridref();
        mxgridref( u32 x, u32 y );
        mxgridref( loc_t loc );
        ~mxgridref();

        chilli::lib::archive& Serialize ( chilli::lib::archive& ar );

        // there are no subtracts
        void AddDirection( mxdir_t dir );
        mxgridref operator + ( mxdir_t dir );
        s32 operator - ( const mxgridref& loc );
        bool operator == ( const mxgridref& loc ) const;
        bool operator != ( const mxgridref& loc ) const;
        void operator += ( mxdir_t dir )                        { AddDirection(dir); }
        mxdir_t DirFromHere ( const mxgridref& loc ) const;
        bool IsNear ( const mxgridref& loc ) const;
  
        static s32 DirectionLookTable[];
        
    };
    // mxgridref


    //namespace types

}
// namespace tme

#define DATABASEHEADER          "MidnightEngineDatabase"
#if defined(_LOM_) || defined(_CITADEL_)
#define DATABASEVERSION         7
#else
#define DATABASEVERSION         11
#endif
#define MAPHEADER               "MidnightEngineMap"
#define MAPVERSION              3

#define DISCOVERYHEADER         "MidnightEngineDiscovery"
#define DISCOVERYVERSION        1

#define SAVEGAMEHEADER          "MidnightEngineSaveGame"

constexpr u32 BaseSaveGameVersion = 18;

#if defined(_CITADEL_)
// CITADEL save game version should always be greater than the base
// during development. If a change is made in the serialisers in the base
// classes then check against the base number.
// If it's a citadel only change then use the citadel number.
// Periodically before public release, reset(remove) any CITADEL save game version checks
// because they will be aligned with base.
// After release, we will revert to a single version.
constexpr u32 SAVEGAMEVERSION = BaseSaveGameVersion+1;
constexpr u32 SAVEGAMEVERSION_GARRISONS = 19;
#else
constexpr u32 SAVEGAMEVERSION = BaseSaveGameVersion;
#endif

#define SAVEGAMEVERSION_MEMORY  18

#define TME_MAGIC_NO            ID_4CC('T','M','E','!')


#endif //_LOMXTYPES_H_INCLUDED_

