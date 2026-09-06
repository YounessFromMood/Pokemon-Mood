#include "constants/abilities.h"
#include "species_info/shared_dex_text.h"
#include "species_info/shared_front_pic_anims.h"

// Macros for ease of use.

#define EVOLUTION(...) (const struct Evolution[]) { __VA_ARGS__, { EVOLUTIONS_END }, }
#define CONDITIONS(...) ((const struct EvolutionParam[]) { __VA_ARGS__, {CONDITIONS_END} })

#define ANIM_FRAMES(...) (const union AnimCmd *const[]) { sAnim_GeneralFrame0, (const union AnimCmd[]) { __VA_ARGS__ ANIMCMD_END, }, }

#if P_FOOTPRINTS
#define FOOTPRINT(sprite) .footprint = gMonFootprint_## sprite,
#else
#define FOOTPRINT(sprite)
#endif
 
#if B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE
#define SHADOW(x, y, size)  .enemyShadowXOffset = x, .enemyShadowYOffset = y, .enemyShadowSize = size,
#define NO_SHADOW           .suppressEnemyShadow = TRUE,
#else
#define SHADOW(x, y, size)  .enemyShadowXOffset = 0, .enemyShadowYOffset = 0, .enemyShadowSize = 0,
#define NO_SHADOW           .suppressEnemyShadow = FALSE,
#endif

#define SIZE_32x32 1
#define SIZE_64x64 0

// Set .compressed = OW_GFX_COMPRESS
#define COMP OW_GFX_COMPRESS

#if OW_POKEMON_OBJECT_EVENTS
#if OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE
#define OVERWORLD_PAL(...)                                  \
    .overworldPalette = DEFAULT(NULL, __VA_ARGS__),         \
    .overworldShinyPalette = DEFAULT_2(NULL, __VA_ARGS__),
#if P_GENDER_DIFFERENCES
#define OVERWORLD_PAL_FEMALE(...)                                 \
    .overworldPaletteFemale = DEFAULT(NULL, __VA_ARGS__),         \
    .overworldShinyPaletteFemale = DEFAULT_2(NULL, __VA_ARGS__),
#else
#define OVERWORLD_PAL_FEMALE(...)
#endif //P_GENDER_DIFFERENCES
#else
#define OVERWORLD_PAL(...)
#define OVERWORLD_PAL_FEMALE(...)
#endif //OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE

#define OVERWORLD_DATA(picTable, _size, shadow, _tracks, _anims)                                                                     \
{                                                                                                                                       \
    .tileTag = TAG_NONE,                                                                                                                \
    .paletteTag = OBJ_EVENT_PAL_TAG_DYNAMIC,                                                                                            \
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,                                                                                     \
    .size = (_size == SIZE_32x32 ? 512 : 2048),                                                                                         \
    .width = (_size == SIZE_32x32 ? 32 : 64),                                                                                           \
    .height = (_size == SIZE_32x32 ? 32 : 64),                                                                                          \
    .paletteSlot = PALSLOT_NPC_1,                                                                                                       \
    .shadowSize = shadow,                                                                                                               \
    .inanimate = FALSE,                                                                                                                 \
    .compressed = COMP,                                                                                                                 \
    .tracks = _tracks,                                                                                                                  \
    .oam = (_size == SIZE_32x32 ? &gObjectEventBaseOam_32x32 : &gObjectEventBaseOam_64x64),                                             \
    .subspriteTables = (_size == SIZE_32x32 ? sOamTables_32x32 : sOamTables_64x64),                                                     \
    .anims = _anims,                                                                                                                    \
    .images = picTable,                                                                                                                 \
    .affineAnims = gDummySpriteAffineAnimTable,                                                                                         \
}

#define OVERWORLD(objEventPic, _size, shadow, _tracks, _anims, ...)                                 \
    .overworldData = OVERWORLD_DATA(objEventPic, _size, shadow, _tracks, _anims),                   \
    OVERWORLD_PAL(__VA_ARGS__)

#if P_GENDER_DIFFERENCES
#define OVERWORLD_FEMALE(objEventPic, _size, shadow, _tracks, _anims, ...)                          \
    .overworldDataFemale = OVERWORLD_DATA(objEventPic, _size, shadow, _tracks, _anims),             \
    OVERWORLD_PAL_FEMALE(__VA_ARGS__)
#else
#define OVERWORLD_FEMALE(...)
#endif //P_GENDER_DIFFERENCES

#else
#define OVERWORLD(...)
#define OVERWORLD_FEMALE(...)
#define OVERWORLD_PAL(...)
#define OVERWORLD_PAL_FEMALE(...)
#endif //OW_POKEMON_OBJECT_EVENTS

// Maximum value for a female Pokémon is 254 (MON_FEMALE) which is 100% female.
// 255 (MON_GENDERLESS) is reserved for genderless Pokémon.
#define PERCENT_FEMALE(percent) min(254, ((percent * 255) / 100))

#define MON_TYPES(type1, ...) { type1, DEFAULT(type1, __VA_ARGS__) }
#define MON_EGG_GROUPS(group1, ...) { group1, DEFAULT(group1, __VA_ARGS__) }

#define FLIP    0
#define NO_FLIP 1

const struct SpeciesInfo gSpeciesInfo[] =
{
    [SPECIES_NONE] =
    {
        .speciesName = _("??????????"),
        .cryId = CRY_NONE,
         //.natDexNum = NATIONAL_DEX_NONE,
        .categoryName = _("Unknown"),
        .height = 0,
        .weight = 0,
        .description = gFallbackPokedexText,
        .pokemonScale = 256, 
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 12,
        .frontAnimFrames = sAnims_TwoFramePlaceHolder,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(40, 40),
        .backPicYOffset = 12,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .pokemonJumpType = PKMN_JUMP_TYPE_NONE,
        FOOTPRINT(QuestionMark)
        SHADOW(-1, 0, SHADOW_SIZE_M)
    #if OW_POKEMON_OBJECT_EVENTS
        .overworldData = {
            .tileTag = TAG_NONE,
            .paletteTag = OBJ_EVENT_PAL_TAG_SUBSTITUTE,
            .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
            .size = 512,
            .width = 32,
            .height = 32,
            .paletteSlot = PALSLOT_NPC_1,
            .shadowSize = SHADOW_SIZE_M,
            .inanimate = FALSE,
            .compressed = COMP,
            .tracks = TRACKS_FOOT,
            .oam = &gObjectEventBaseOam_32x32,
            .subspriteTables = sOamTables_32x32,
            .anims = sAnimTable_Following,
            .images = sPicTable_Substitute,
            .affineAnims = gDummySpriteAffineAnimTable,
        },
    #endif
        .levelUpLearnset = sNoneLevelUpLearnset,
        .teachableLearnset = sNoneTeachableLearnset,
        .eggMoveLearnset = sNoneEggMoveLearnset,
    },

    #include "species_info/gen_1_families.h"
    #include "species_info/gen_2_families.h"
    #include "species_info/gen_3_families.h"
    #include "species_info/gen_4_families.h"
    #include "species_info/gen_5_families.h"
    #include "species_info/gen_6_families.h"
    #include "species_info/gen_7_families.h"
    #include "species_info/gen_8_families.h"
    #include "species_info/gen_9_families.h"

    [SPECIES_EGG] =
    {
        .frontPic = gMonFrontPic_Egg,
        .frontPicSize = MON_COORDS_SIZE(24, 24),
        .frontPicYOffset = 20,
        .backPic = gMonFrontPic_Egg,
        .backPicSize = MON_COORDS_SIZE(24, 24),
        .backPicYOffset = 20,
        .palette = gMonPalette_Egg,
        .shinyPalette = gMonPalette_Egg,
        .iconSprite = gMonIcon_Egg,
        .iconPalIndex = 1,
    },


    // ==== Joviah Dex ====

    [SPECIES_LILICHEN] =
    {
        .baseHP        = 50,
        .baseAttack    = 50,
        .baseDefense   = 71,
        .baseSpAttack  = 50,
        .baseSpDefense = 60,
        .baseSpeed     = 39,
        .types = MON_TYPES(TYPE_GRASS),
        .catchRate = 45,
        .expYield = 90,
        .evYield_Defense = 1,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_GRASS),
        .abilities = { ABILITY_OVERGROW, ABILITY_NONE, ABILITY_GRASSY_SURGE},
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Lilichen"),
        .categoryName = _("Lichen"),
        .height = 4,
        .weight = 10,
        .description = COMPOUND_STRING(
            "A sa naissance, il reçoit son tronc de\n"
            "la part de son Roi. Les deux organismes\n"
            "coissent en symbiose."),
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_NOBLICHEN}),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_LILICHEN,
        .pokemonScale = 356,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Lilichen,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 9,
        .backPic = gMonBackPic_Lilichen,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
    
        .palette = gMonPalette_Lilichen,
        .shinyPalette = gMonShinyPalette_Lilichen,
        .iconSprite = gMonIcon_Lilichen,
        .iconPalIndex = 1,

        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_NOBLICHEN] = 
    {
        .baseHP        = 65,
        .baseAttack    = 69,
        .baseDefense   = 91,
        .baseSpAttack  = 62,
        .baseSpDefense = 78,
        .baseSpeed     = 40,
        .types = MON_TYPES(TYPE_GRASS),
        .catchRate = 45,
        .expYield = 142,
        .evYield_Defense = 2,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_GRASS),
        .abilities = { ABILITY_OVERGROW, ABILITY_NONE, ABILITY_GRASSY_SURGE},
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Noblichen"),
        .categoryName = _("Lichen"),
        .height = 10,
        .weight = 200,
        .description = COMPOUND_STRING(
            "Lorsque qu'il évolue, il quitte\n"
            "directement son groupe pour créer sa\n"
            "propre colonie. Ce Pokémon a mauvais\n"
            "caractère."),
        .evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_MONARCHEN}),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NOBLICHEN,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Noblichen,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Noblichen,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Noblichen,
        .shinyPalette = gMonShinyPalette_Noblichen,
        .iconSprite = gMonIcon_Noblichen,
        .iconPalIndex = 4,

        .levelUpLearnset = sNoblichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        //-------------------------------------------------------------//
        
    },

    [SPECIES_MONARCHEN] =
    {   

        .baseHP        = 85,
        .baseAttack    = 86,
        .baseDefense   = 122,
        .baseSpAttack  = 87,
        .baseSpDefense = 100,
        .baseSpeed     = 45,
        .types = MON_TYPES(TYPE_GRASS, TYPE_POISON),
        .catchRate = 45,
        .expYield = 263,
        .evYield_Defense = 3,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_GRASS),
        .abilities = { ABILITY_OVERGROW, ABILITY_NONE, ABILITY_GRASSY_SURGE},
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Monarchen"),
        .categoryName = _("Monarque"),
        .height = 20,
        .weight = 4000,
        .description = COMPOUND_STRING(
            "Monarchen dirige sa colonie avec\n"
            "fermeté. Malgré sa froideur, il aime sa\n"
            "colonie bien plus que sa propre vie."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_MONARCHEN,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        
        .frontPic = gMonFrontPic_Monarchen,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Monarchen,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Monarchen,
        .shinyPalette = gMonShinyPalette_Monarchen,
        .iconSprite = gMonIcon_Monarchen,
        .iconPalIndex = 4,

        .levelUpLearnset = sMonarchenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BEEMBER] =
    {
        .baseHP        = 44,
        .baseAttack    = 45,
        .baseDefense   = 51,
        .baseSpAttack  = 72,
        .baseSpDefense = 48,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_FIRE, TYPE_BUG),
        .catchRate = 45,
        .expYield = 87,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = { ABILITY_BLAZE, ABILITY_NONE, ABILITY_TINTED_LENS },
        
        .speciesName = _("Beember"),
        .categoryName = _("Boulet"),
        .height = 3,
        .weight = 30,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Souvent la cible de pokémon oiseaux, il\n"
            "se défend en projetant des flammes sur\n"
            "ses adversaires pour pouvoir s'enfuir."),
        .natDexNum = NATIONAL_DEX_BEEMBER,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 255,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Beember,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 10,
         
        .backPic = gMonBackPic_Beember,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Beember,
        .shinyPalette = gMonShinyPalette_Beember,
        .iconSprite = gMonIcon_Beember,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sBeemberLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_DETOPTERE}),
    },

    [SPECIES_DETOPTERE] =
    {
        .baseHP        = 65,
        .baseAttack    = 55,
        .baseDefense   = 65,
        .baseSpAttack  = 80,
        .baseSpDefense = 50,
        .baseSpeed     = 90,
        .types = MON_TYPES(TYPE_FIRE, TYPE_BUG),
        .catchRate = 45,
        .expYield = 140,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = { ABILITY_BLAZE, ABILITY_NONE, ABILITY_TINTED_LENS },
        
        .speciesName = _("Detoptere"),
        .categoryName = _("Cannonier"),
        .height = 11,
        .weight = 190,
        //data
        .natDexNum = NATIONAL_DEX_DETOPTERE,
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Des chercheurs ont déjà surpris ces\n"
            "pokémons entrain d'orgamiser des\n"
            "compétitions d'explosion pour savoir qui\n"
            "est le Detoptere le plus fort du groupe."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 255,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Detoptere,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Detoptere,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Detoptere,
        .shinyPalette = gMonShinyPalette_Detoptere,
        .iconSprite = gMonIcon_Detoptere,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sDetoptereLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_ACIDOPTE}),
    },

    [SPECIES_ACIDOPTE] =
    {
        .baseHP        = 74,
        .baseAttack    = 60,
        .baseDefense   = 91,
        .baseSpAttack  = 117,
        .baseSpDefense = 68,
        .baseSpeed     = 115,
        .types = MON_TYPES(TYPE_FIRE, TYPE_STEEL),
        .catchRate = 45,
        .expYield = 230,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = { ABILITY_BLAZE, ABILITY_NONE, ABILITY_TINTED_LENS },
        
        .speciesName = _("Acidopte"),
        .categoryName = _("Bombardier"),
        .height = 16,
        .weight = 2400,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Malgré sa très lourde carapace, Acidopte\n"
            "arrive à se déplacer avec agilité durant\n"
            "ses combats. La puissance de frappe de\n"
            "son canon est phénoménale."),
        .natDexNum = NATIONAL_DEX_ACIDOPTE,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 255,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Acidopt,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Acidopt,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Acidopt,
        .shinyPalette = gMonShinyPalette_Acidopt,
        .iconSprite = gMonIcon_Acidopt,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sAcidoptLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_WOOPEEL] =
    {
        .baseHP        = 43,
        .baseAttack    = 54,
        .baseDefense   = 48,
        .baseSpAttack  = 52,
        .baseSpDefense = 53,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 45,
        .expYield = 67,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = { ABILITY_TORRENT, ABILITY_NONE, ABILITY_SHEER_FORCE },
        
        .speciesName = _("Woopeel"),
        .categoryName = _("MiniAnguille"),
        .height = 5,
        .weight = 30,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Mignon mais dangereux, des dresseurs\n"
            "imprudents ont perdu la vie en se\n"
            "baignant trop près d’eux, victimes de\n"
            "décharges électriques."),
        .natDexNum = NATIONAL_DEX_WOOPEEL,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 255,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Woopeel,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 15,
        .enemyMonElevation = 14,
         
        .backPic = gMonBackPic_Woopeel,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Woopeel,
        .shinyPalette = gMonShinyPalette_Woopeel,
        .iconSprite = gMonIcon_Woopeel,
        .iconPalIndex = 2,
        //learnsets
        .levelUpLearnset = sWoopeelLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_CRUEEL}),
    },

    [SPECIES_CRUEEL] =
    {
        .baseHP        = 49,
        .baseAttack    = 90,
        .baseDefense   = 65,
        .baseSpAttack  = 62,
        .baseSpDefense = 65,
        .baseSpeed     = 74,
        .types = MON_TYPES(TYPE_WATER, TYPE_ELECTRIC),
        .catchRate = 45,
        .expYield = 150,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = { ABILITY_TORRENT, ABILITY_NONE, ABILITY_SHEER_FORCE },
        
        .speciesName = _("Crueel"),
        .categoryName = _("Anguille"),
        .height = 10,
        .weight = 250,
        //data
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Probablement le meilleur ami des\n"
            "pêcheurs. En plongeant sa queue dans\n"
            "l’eau il déverse de l’électricité qui\n"
            "fait remonter des poissons grillés à la\n"
            "surface."),
        .natDexNum = NATIONAL_DEX_CRUEEL,        
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 255,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Crueel,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 12,
        .enemyMonElevation = 14,
         
        .backPic = gMonBackPic_Crueel,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Crueel,
        .shinyPalette = gMonShinyPalette_Crueel,
        .iconSprite = gMonIcon_Crueel,
        .iconPalIndex = 2,
        //learnsets
        .levelUpLearnset = sCrueelLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_HORRIFEEL}),
    },

    [SPECIES_HORRIFEEL] =
    {
        .baseHP        = 83,
        .baseAttack    = 114,
        .baseDefense   = 75,
        .baseSpAttack  = 84,
        .baseSpDefense = 75,
        .baseSpeed     = 94,
        .types = MON_TYPES(TYPE_WATER, TYPE_ELECTRIC),
        .catchRate = 45,
        .expYield = 210,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = { ABILITY_TORRENT, ABILITY_NONE, ABILITY_SHEER_FORCE },
        
        .speciesName = _("Horrifeel"),
        .categoryName = _("Prédateur"),
        .height = 20,
        .weight = 1300,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Horrifeel est un superprédateur. Ce\n"
            "chasseur patient ne laisse aucune chance\n"
            "à ses victimes. Sa deuxième bouche\n"
            "possède son propre estomac."),
        .natDexNum = NATIONAL_DEX_HORRIFEEL,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 255,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Horrifeel,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Horrifeel,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Horrifeel,
        .shinyPalette = gMonShinyPalette_Horrifeel,
        .iconSprite = gMonIcon_Horrifeel,
        .iconPalIndex = 2,
        //learnsets
        .levelUpLearnset = sHorrifeelLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        },

    [SPECIES_CATERPILE] =
    {
        .baseHP        = 40,
        .baseAttack    = 20,
        .baseDefense   = 20,
        .baseSpAttack  = 50,
        .baseSpDefense = 75,
        .baseSpeed     = 30,
        .types = MON_TYPES(TYPE_BUG, TYPE_ELECTRIC),
        .catchRate = 255,
        .expYield = 42,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = { ABILITY_SWARM, ABILITY_STATIC, ABILITY_ILLUMINATE },
        
        .speciesName = _("Caterpile"),
        .categoryName = _("Ver Pile"),
        .height = 4,
        .weight = 30,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Ces insectes branchent leurs antennes en\n"
            "forme de câble à des arbres pour s'y\n"
            "connecter et charger leurs énergie."),
        .natDexNum = NATIONAL_DEX_CATERPILE,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Caterpile,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
         
        .backPic = gMonBackPic_Caterpile,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 7,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Caterpile,
        .shinyPalette = gMonShinyPalette_Caterpile,
        .iconSprite = gMonIcon_Caterpile,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sCaterpileLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 15, SPECIES_COCAMPER}),
    },

    [SPECIES_COCAMPER] =
    {
        .baseHP        = 30,
        .baseAttack    = 10,
        .baseDefense   = 60,
        .baseSpAttack  = 40,
        .baseSpDefense = 80,
        .baseSpeed     = 20,
        .types = MON_TYPES(TYPE_BUG, TYPE_ELECTRIC),
        .catchRate = 140,
        .expYield = 75,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = { ABILITY_SWARM, ABILITY_STATIC, ABILITY_ILLUMINATE },
        
        .speciesName = _("Cocamper"),
        .categoryName = _("Générateur"),
        .height = 5,
        .weight = 100,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Les Comcamper sont de petites batteries\n"
            "sur pattes, elles sont capables de\n"
            "délivrer jusqu'à 5000volts."),
        .natDexNum = NATIONAL_DEX_COCAMPER,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Cocamper,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 10,
        
         
        .backPic = gMonBackPic_Cocamper,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 3,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Cocamper,
        .shinyPalette = gMonShinyPalette_Cocamper,
        .iconSprite = gMonIcon_Cocamper,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sCocamperLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 23, SPECIES_LAMPIPOSA}),
    },

    [SPECIES_LAMPIPOSA] =
    {
        .baseHP        = 80,
        .baseAttack    = 60,
        .baseDefense   = 40,
        .baseSpAttack  = 100,
        .baseSpDefense = 102,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_BUG, TYPE_ELECTRIC),
        .catchRate = 100,
        .expYield = 179,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = { ABILITY_FLASH_FIRE, ABILITY_NONE, ABILITY_ILLUMINATE },
        
        .speciesName = _("Lampiposa"),
        .categoryName = _("Mite Lumière"),
        .height = 16,
        .weight = 400,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "On dit que c'est grâce au pouvoir que\n"
            "Lampiposa possède, a savoir la\n"
            "génération de la lumière que la fibre\n"
            "optique a pu voir le jour dans nos\n"
            "ménages."),
        .natDexNum = NATIONAL_DEX_LAMPIPOSA,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Lampiposa,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 3,
         
        .backPic = gMonBackPic_Lampiposa,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Lampiposa,
        .shinyPalette = gMonShinyPalette_Lampiposa,
        .iconSprite = gMonIcon_Lampiposa,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLampiposaLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_SCARABEBE] =
    {
        .baseHP        = 20,
        .baseAttack    = 58,
        .baseDefense   = 22,
        .baseSpAttack  = 45,
        .baseSpDefense = 33,
        .baseSpeed     = 89,
        .types = MON_TYPES(TYPE_BUG, TYPE_STEEL),
        .catchRate = 255,
        .expYield = 50,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {  ABILITY_SWARM, ABILITY_SHELL_ARMOR, ABILITY_WEAK_ARMOR },
        
        .speciesName = _("Scarabébé"),
        .categoryName = _("Pion"),
        .height = 2,
        .weight = 40,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "De nature très territoriale, les\n"
            "Scarabébé étaient autrefois en conflit\n"
            "avec une autre espèce de Pokémon venant\n"
            "d'une autre région"),
        .natDexNum = NATIONAL_DEX_SCARABEBE,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Scarabebe,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 13,
         
        .backPic = gMonBackPic_Scarabebe,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Scarabebe,
        .shinyPalette = gMonShinyPalette_Scarabebe,
        .iconSprite = gMonIcon_Scarabebe,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sScarabebeLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 15, SPECIES_SCARACIER}),
    },

    [SPECIES_SCARACIER] =
    {
        .baseHP        = 65,
        .baseAttack    = 80,
        .baseDefense   = 100,
        .baseSpAttack  = 48,
        .baseSpDefense = 55,
        .baseSpeed     = 71,
        .types = MON_TYPES(TYPE_BUG, TYPE_STEEL),
        .catchRate = 140,
        .expYield = 101,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = { ABILITY_SWARM, ABILITY_SHELL_ARMOR, ABILITY_WEAK_ARMOR },
        
        .speciesName = _("Scaracier"),
        .categoryName = _("Chariot"),
        .height = 4,
        .weight = 200,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "La charge de ce pokémon est capable de\n"
            "déraciner un chêne. Ils forment aussi\n"
            "une légion impénétrable autour des\n"
            "Scarabébé pour les protéger de tout\n"
            "danger"),
        .natDexNum = NATIONAL_DEX_SCARACIER,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Scaracier,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Scaracier,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Scaracier,
        .shinyPalette = gMonShinyPalette_Scaracier,
        .iconSprite = gMonIcon_Scaracier,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sScaracierLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_METAL_COAT, SPECIES_SCABUTO}),
    },

    [SPECIES_SCABUTO] =
    {
        .baseHP        = 80,
        .baseAttack    = 105,
        .baseDefense   = 115,
        .baseSpAttack  = 75,
        .baseSpDefense = 60,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_BUG, TYPE_STEEL),
        .catchRate = 35,
        .expYield = 250,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = { ABILITY_SWARM, ABILITY_SHELL_ARMOR, ABILITY_SUPREME_OVERLORD },
        
        .speciesName = _("Scabuto"),
        .categoryName = _("Roi Regnant"),
        .height = 11,
        .weight = 1000,
        //data
        .evYield_Attack = 2,
        .evYield_Defense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Scabuto est capable de diriger une armée\n"
            "de 50 Scarabébé à lui tout seul. S'il\n"
            "rencontre un autre Scabuto, ils\n"
            "s'allient pour agrandir leurs\n"
            "territoires et devenir plus puissants."),
        .natDexNum = NATIONAL_DEX_SCABUTO,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Scabuto,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Scabuto,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Scabuto,
        .shinyPalette = gMonShinyPalette_Scabuto,
        .iconSprite = gMonIcon_Scabuto,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sScabutoLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_FUKUNNY] =
    {
        .baseHP        = 65,
        .baseAttack    = 32,
        .baseDefense   = 35,
        .baseSpAttack  = 32,
        .baseSpDefense = 35,
        .baseSpeed     = 67,
        .types = MON_TYPES(TYPE_GRASS, TYPE_ICE),
        .catchRate = 255,
        .expYield = 48,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = { ABILITY_RUN_AWAY, ABILITY_ICE_BODY, ABILITY_SNOW_CLOAK },
        
        .speciesName = _("Fukunny"),
        .categoryName = _("Lapin Mochi"),
        .height = 4,
        .weight = 10,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .natDexNum = NATIONAL_DEX_FUKUNNY,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Fukunny,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 11,
         
        .backPic = gMonBackPic_Fukunny,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 10,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Fukunny,
        .shinyPalette = gMonShinyPalette_Fukunny,
        .iconSprite = gMonIcon_Fukunny,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sFukunnyLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_USAGUNNY}),
    },

    [SPECIES_USAGUNNY] =
    {
        .baseHP        = 71,
        .baseAttack    = 68,
        .baseDefense   = 57,
        .baseSpAttack  = 55,
        .baseSpDefense = 52,
        .baseSpeed     = 52,
        .types = MON_TYPES(TYPE_GRASS, TYPE_ICE),
        .catchRate = 127,
        .expYield = 130,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = { ABILITY_RUN_AWAY, ABILITY_ICE_BODY, ABILITY_SNOW_CLOAK },
        
        .speciesName = _("Usagunny"),
        .categoryName = _("Gros Lapin"),
        .height = 11,
        .weight = 800,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .natDexNum = NATIONAL_DEX_USAGUNNY,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Usagunny,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Usagunny,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Usagunny,
        .shinyPalette = gMonShinyPalette_Usagunny,
        .iconSprite = gMonIcon_Usagunny,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sUsagunnyLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 31, SPECIES_YUKIGORI}),
    },

    [SPECIES_YUKIGORI] =
    {
        .baseHP        = 88,
        .baseAttack    = 75,
        .baseDefense   = 75,
        .baseSpAttack  = 64,
        .baseSpDefense = 74,
        .baseSpeed     = 85,
        .types = MON_TYPES(TYPE_GRASS, TYPE_ICE),
        .catchRate = 100,
        .expYield = 203,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = { ABILITY_SNOW_CLOAK, ABILITY_THICK_FAT, ABILITY_GORILLA_TACTICS },
        
        .speciesName = _("Yukigori"),
        .categoryName = _("LapinGorille"),
        .height = 19,
        .weight = 2510,
        //data
        .evYield_Speed = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .natDexNum = NATIONAL_DEX_YUKIGORI,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Yukigori,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Yukigori,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Yukigori,
        .shinyPalette = gMonShinyPalette_Yukigori,
        .iconSprite = gMonIcon_Yukigori,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sYukigoriLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_GRALIBRI] =
    {
        .baseHP        = 40,
        .baseAttack    = 59,
        .baseDefense   = 48,
        .baseSpAttack  = 29,
        .baseSpDefense = 35,
        .baseSpeed     = 73,
        .types = MON_TYPES(TYPE_ROCK, TYPE_FLYING),
        .catchRate = 255,
        .expYield = 80,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = { ABILITY_RUN_AWAY, ABILITY_OVERCOAT, ABILITY_INNER_FOCUS },
        
        .speciesName = _("Gralibri"),
        .categoryName = _("Oizo Granite"),
        .height = 3,
        .weight = 50,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
         .natDexNum = NATIONAL_DEX_GRALIBRI,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Gralibri,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 15,
         
        .backPic = gMonBackPic_Gralibri,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 15,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Gralibri,
        .shinyPalette = gMonShinyPalette_Gralibri,
        .iconSprite = gMonIcon_Gralibri,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sGralibriLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 20, SPECIES_STALIBRI}),
    },

    [SPECIES_STALIBRI] =
    {
        .baseHP        = 70,
        .baseAttack    = 75,
        .baseDefense   = 55,
        .baseSpAttack  = 40,
        .baseSpDefense = 40,
        .baseSpeed     = 120,
        .types = MON_TYPES(TYPE_ROCK, TYPE_FLYING),
        .catchRate = 127,
        .expYield = 140,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = { ABILITY_KEEN_EYE, ABILITY_OVERCOAT, ABILITY_INNER_FOCUS },
        
        .speciesName = _("Stalibri"),
        .categoryName = _("Stalactite"),
        .height = 14,
        .weight = 500,
        //data
        .evYield_Speed = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
         .natDexNum = NATIONAL_DEX_STALIBRI,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Stalibri,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Stalibri,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Stalibri,
        .shinyPalette = gMonShinyPalette_Stalibri,
        .iconSprite = gMonIcon_Stalibri,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sStalibriLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 37, SPECIES_ZARDOPIUM}),
    },

    [SPECIES_ZARDOPIUM] =
    {
        .baseHP        = 100,
        .baseAttack    = 75,
        .baseDefense   = 70,
        .baseSpAttack  = 120,
        .baseSpDefense = 75,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_ROCK, TYPE_FLYING),
        .catchRate = 50,
        .expYield = 197,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_KEEN_EYE, ABILITY_OVERCOAT, ABILITY_FUR_COAT },
        
        .speciesName = _("Zardopium"),
        .categoryName = _("Casanier"),
        .height = 24,
        .weight = 1500,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
         .natDexNum = NATIONAL_DEX_ZARDOPIUM,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Zardopium,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Zardopium,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Zardopium,
        .shinyPalette = gMonShinyPalette_Zardopium,
        .iconSprite = gMonIcon_Zardopium,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sZardopiumLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_STALLA] =
    {
        .baseHP        = 40,
        .baseAttack    = 10,
        .baseDefense   = 13,
        .baseSpAttack  = 65,
        .baseSpDefense = 32,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_ICE),
        .catchRate = 180,
        .expYield = 64,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SNOW_WARNING, ABILITY_ICE_BODY, /*ABILITY_CRISTALINE*/},
        
        .speciesName = _("Stalla"),
        .categoryName = _("Cristal"),
        .height = 7,
        .weight = 10,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Née d'une Stalactite particulière.\n"
            "Stalla à un comportement juvénile\n"
            "typique d'une fillette humaine en bas\n"
            "âge. Stalla aime pousser la chansonnette\n"
            "pour s'occuper."),
         .natDexNum = NATIONAL_DEX_STALLA,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Stalla,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 12,
        .enemyMonElevation = 14,
         
        .backPic = gMonBackPic_Stalla,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Stalla,
        .shinyPalette = gMonShinyPalette_Stalla,
        .iconSprite = gMonIcon_Stalla,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sStallaLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 18, SPECIES_STARLING}),
    },

    [SPECIES_STARLING] =
    {
        .baseHP        = 71,
        .baseAttack    = 30,
        .baseDefense   = 30,
        .baseSpAttack  = 90,
        .baseSpDefense = 81,
        .baseSpeed     = 95,
        .types = MON_TYPES(TYPE_ICE, TYPE_FAIRY),
        .catchRate = 127,
        .expYield = 139,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SNOW_WARNING, ABILITY_ICE_BODY, /*ABILITY_CRISTALINE*/},
        
        .speciesName = _("Starling"),
        .categoryName = _("Nourrice"),
        .height = 11,
        .weight = 50,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Elle consacre son existence à\n"
            "l'éducation des Stalla. Mais son devoir\n"
            "est aussi de maintenir la beauté et la\n"
            "prestance de leur Reine en toute\n"
            "circonstance."),
         .natDexNum = NATIONAL_DEX_STARLING,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Starling,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Starling,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Starling,
        .shinyPalette = gMonShinyPalette_Starling,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sStarlingLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 40, SPECIES_GLADIVA}),
    },

    [SPECIES_GLADIVA] =
    {
        .baseHP        = 82,
        .baseAttack    = 50,
        .baseDefense   = 57,
        .baseSpAttack  = 107,
        .baseSpDefense = 107,
        .baseSpeed     = 117,
        .types = MON_TYPES(TYPE_ICE, TYPE_FAIRY),
        .catchRate = 90,
        .expYield = 241,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SNOW_WARNING, ABILITY_ICE_BODY, /*ABILITY_CRISTALINE*/},
        
        .speciesName = _("Gladiva"),
        .categoryName = _("Diva"),
        .height = 16,
        .weight = 550,
        //data
        .evYield_Speed = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Très belle et profondément respectée par\n"
            "les Starling, elle incarne le rêve\n"
            "ultime de chaque Stalla. Sa beauté\n"
            "ensorcelle de nombreux Pokémon, mais nul\n"
            "ne parvient à percer son cœur de\n"
            "glace..."),
         .natDexNum = NATIONAL_DEX_GLADIVA,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Gladiva,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Gladiva,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Gladiva,
        .shinyPalette = gMonShinyPalette_Gladiva,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sGladivaLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_ZAPEK] =
    {
        .baseHP        = 30,
        .baseAttack    = 40,
        .baseDefense   = 40,
        .baseSpAttack  = 50,
        .baseSpDefense = 30,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_FLYING, TYPE_NORMAL),
        .catchRate = 255,
        .expYield = 42,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 40,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FLUCTUATING,
        
        .abilities = {ABILITY_PICKUP, ABILITY_BIG_PECKS, ABILITY_MOLD_BREAKER},
        
        .speciesName = _("Zapek"),
        .categoryName = _("Piou Piou"),
        .height = 1,
        .weight = 10,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            "Les colonies de Zapek comptent en\n"
            "moyenne 50 individus. Organisés en\n"
            "bandes, ils volent la nourriture des\n"
            "civils avec une efficacité redoutable"),
         .natDexNum = NATIONAL_DEX_ZAPEK,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Zapek,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
         
        .backPic = gMonBackPic_Zapek,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Zapek,
        .shinyPalette = gMonShinyPalette_Zapek,
        .iconSprite = gMonIcon_Zapek,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sZapekLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 26, SPECIES_PIKORAGE}),
    },

    [SPECIES_PIKORAGE] =
    {
        .baseHP        = 60,
        .baseAttack    = 85,
        .baseDefense   = 60,
        .baseSpAttack  = 90,
        .baseSpDefense = 40,
        .baseSpeed     = 96,
        .types = MON_TYPES(TYPE_FLYING, TYPE_ELECTRIC),
        .catchRate = 127,
        .expYield = 127,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 40,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FLUCTUATING,
        
        .abilities = {ABILITY_PICKUP, ABILITY_BIG_PECKS, ABILITY_MOLD_BREAKER},
        
        .speciesName = _("Pikorage"),
        .categoryName = _("Calopsitte"),
        .height = 15,
        .weight = 170,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
         .natDexNum = NATIONAL_DEX_PIKORAGE,
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Pikorage,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Pikorage,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Pikorage,
        .shinyPalette = gMonShinyPalette_Pikorage,
        .iconSprite = gMonIcon_Pikorage,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sPikorageLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_SHINY_STONE, SPECIES_COCKALYPSE}),
    },

    [SPECIES_COCKALYPSE] =
    {
        .baseHP        = 90,
        .baseAttack    = 125,
        .baseDefense   = 84,
        .baseSpAttack  = 107,
        .baseSpDefense = 64,
        .baseSpeed     = 85,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_ELECTRIC),
        .catchRate = 20,
        .expYield = 250,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 40,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FLUCTUATING,
        
        .abilities = {ABILITY_PICKUP, ABILITY_BIG_PECKS, ABILITY_MOLD_BREAKER},
        
        .speciesName = _("Cockalypse"),
        .categoryName = _("Orage"),
        .height = 30,
        .weight = 2100,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_COCKALYPSE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Cockalypse,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Cockalypse,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Cockalypse,
        .shinyPalette = gMonShinyPalette_Cockalypse,
        .iconSprite = gMonIcon_Cockalypse,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sCockalypseLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_CAVIACHAT] =
    {
        .baseHP        = 59,
        .baseAttack    = 5,
        .baseDefense   = 42,
        .baseSpAttack  = 30,
        .baseSpDefense = 42,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_WATER),
        .catchRate = 255,
        .expYield = 33,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_OVERCOAT, ABILITY_NONE,  ABILITY_STORM_DRAIN},
        
        .speciesName = _("Caviachat"),
        .categoryName = _("Caviar"),
        .height = 1,
        .weight = 30,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2, EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_CAVIACHAT,
        .description = COMPOUND_STRING(
            "La poche ventrale de Caviachat contient\n"
            "tout les nutriments nécessaire a sa\n"
            "croissance et son évolution."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Caviachat,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 13,
         
        .backPic = gMonBackPic_Caviachat,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Caviachat,
        .shinyPalette = gMonShinyPalette_Caviachat,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 14, SPECIES_CALIKEAU}),
    },

    [SPECIES_CALIKEAU] =
    {
        .baseHP        = 79,
        .baseAttack    = 65,
        .baseDefense   = 65,
        .baseSpAttack  = 65,
        .baseSpDefense = 65,
        .baseSpeed     = 72,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_WATER),
        .catchRate = 127,
        .expYield = 142,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_INTIMIDATE, ABILITY_TOUGH_CLAWS, ABILITY_STORM_DRAIN},
        
        .speciesName = _("Calikeau"),
        .categoryName = _("Poisson Chat"),
        .height = 8,
        .weight = 200,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2, EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_CALIKEAU,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Calikeau,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
         
        .backPic = gMonBackPic_Calikeau,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Calikeau,
        .shinyPalette = gMonShinyPalette_Calikeau,
        .iconSprite = gMonIcon_Calikeau,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 33, SPECIES_NAUTICAT}),
    },

    [SPECIES_NAUTICAT] =
    {
        .baseHP        = 99,
        .baseAttack    = 70,
        .baseDefense   = 77,
        .baseSpAttack  = 77,
        .baseSpDefense = 70,
        .baseSpeed     = 107,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_WATER),
        .catchRate = 100,
        .expYield = 209,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_INTIMIDATE, ABILITY_TOUGH_CLAWS, ABILITY_STORM_DRAIN},
        
        .speciesName = _("Nauticat"),
        .categoryName = _("Chat Marin"),
        .height = 26,
        .weight = 1500,
        //data
        .evYield_Speed = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2, EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NAUTICAT,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Nauticat,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Nauticat,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Nauticat,
        .shinyPalette = gMonShinyPalette_Nauticat,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PLANKTEUY] =
    {
        .baseHP        = 59,
        .baseAttack    = 33,
        .baseDefense   = 55,
        .baseSpAttack  = 56,
        .baseSpDefense = 83,
        .baseSpeed     = 74,
        .types = MON_TYPES(TYPE_GRASS),
        .catchRate = 255,
        .expYield = 100,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_LEAF_GUARD, ABILITY_CHLOROPHYLL, ABILITY_SAP_SIPPER},
        
        .speciesName = _("Plankteuy"),
        .categoryName = _("Plancton"),
        .height = 1,
        .weight = 1,
        //data
        .evYield_SpDefense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_WATER_1),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PLANKTEUY,
        .description = COMPOUND_STRING(
            "Ce pokémon se trouve tout en bas de la\n"
            "chaine alimentaire aquatique. Un vieu\n"
            "dicton dit: Dans chaque source de vie\n"
            "se trouve un Plankteuy."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Plankteuy,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Plankteuy,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Plankteuy,
        .shinyPalette = gMonShinyPalette_Plankteuy,
        .iconSprite = gMonIcon_Plankteuy,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_MELODIE] =
    {
        .baseHP        = 60,
        .baseAttack    = 43,
        .baseDefense   = 45,
        .baseSpAttack  = 68,
        .baseSpDefense = 61,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_DARK),
        .catchRate = 180,
        .expYield = 86,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_CURSED_BODY, ABILITY_SOUNDPROOF, ABILITY_PUNK_ROCK},
        
        .speciesName = _("Melodie"),
        .categoryName = _("Dramaturge"),
        .height = 4,
        .weight = 10,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MELODIE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Melodie,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
         
        .backPic = gMonBackPic_Melodie,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Melodie,
        .shinyPalette = gMonShinyPalette_Melodie,
        .iconSprite = gMonIcon_Melodie,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 0, SPECIES_MELODRAME, CONDITIONS({IF_MIN_FRIENDSHIP, FRIENDSHIP_EVO_THRESHOLD})}),
    },

    [SPECIES_MELODRAME] =
    {
        .baseHP        = 72,
        .baseAttack    = 56,
        .baseDefense   = 65,
        .baseSpAttack  = 96,
        .baseSpDefense = 96,
        .baseSpeed     = 100,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_DARK),
        .catchRate = 100,
        .expYield = 176,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_CURSED_BODY, ABILITY_SOUNDPROOF, ABILITY_PUNK_ROCK},
        
        .speciesName = _("Melodrame"),
        .categoryName = _("Vedette"),
        .height = 15,
        .weight = 30,
        //data
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MELODRAME,
        .description = COMPOUND_STRING(
            "Les chansons de ce Pokémon sont toujours\n"
            "empreintes de tristesse et de\n"
            "mélancolie, mais leur génie musical est\n"
            "tel que personne ne peut s'empêcher de\n"
            "vibrer et de danser en les écoutant."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Melodrame,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 5,
         
        .backPic = gMonBackPic_Melodrame,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Melodrame,
        .shinyPalette = gMonShinyPalette_Melodrame,
        .iconSprite = gMonIcon_Melodrame,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,

    },

    [SPECIES_BIPPER] =
    {
        .baseHP        = 44,
        .baseAttack    = 45,
        .baseDefense   = 43,
        .baseSpAttack  = 30,
        .baseSpDefense = 55,
        .baseSpeed     = 33,
        .types = MON_TYPES(TYPE_BUG, TYPE_PSYCHIC),

        .catchRate = 180,
        .expYield = 42,
        .evYield_SpDefense = 1,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_MONSTER),
        .abilities = { ABILITY_FOREWARN, ABILITY_LEVITATE, ABILITY_TELEPATHY },
        .bodyColor = BODY_COLOR_PINK,
        .speciesName = _("Bipper"),
        .categoryName = _("Nuisance"),
        .height = 1,
        .weight = 8,

        .description = COMPOUND_STRING(
            "Ils adorent collectionner divers objets\n"
            "pour décorer leur nid. Un Bipper\n"
            "experimenté peut parfois faire de très\n"
            "belle trouvailles."),

        .evolutions = EVOLUTION({EVO_LEVEL, 18, SPECIES_COPESPINE}),
         .natDexNum = NATIONAL_DEX_BIPPER,
        
        .cryId = CRY_NONE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Blipper,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Blipper,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Blipper,
        .shinyPalette = gMonShinyPalette_Blipper,
        .iconSprite = gMonIcon_Blipper,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_COPESPINE] =
    {
        .baseHP        = 64,
        .baseAttack    = 65,
        .baseDefense   = 78,
        .baseSpAttack  = 53,
        .baseSpDefense = 61,
        .baseSpeed     = 44,
        .types = MON_TYPES(TYPE_BUG, TYPE_PSYCHIC),

        .catchRate = 140,
        .expYield = 100,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_MONSTER),
        .abilities = { ABILITY_FOREWARN, ABILITY_LEVITATE, ABILITY_TELEPATHY },
        .bodyColor = BODY_COLOR_PINK,
        .speciesName = _("Copespine"),
        .categoryName = _("Agrippic"),
        .height = 8,
        .weight = 50,

        .description = COMPOUND_STRING(
            "Une série d'études comportementales\n"
            "démontre que les Copespine étaient\n"
            "autrefois extrêmement violents.\n"
            "Aujourd'hui ils font de très bon\n"
            "compagnons."),

        .evolutions = EVOLUTION({EVO_LEVEL, 32, SPECIES_COLEANGIOS}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_COPESPINE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Copespine,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 9,
        .enemyMonElevation = 11,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Copespine,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Copespine,
        .shinyPalette = gMonShinyPalette_Copespine,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,

    },

    [SPECIES_COLEANGIOS] =
    {
        .baseHP        = 85,
        .baseAttack    = 96,
        .baseDefense   = 100,
        .baseSpAttack  = 84,
        .baseSpDefense = 84,
        .baseSpeed     = 55,
        .types = MON_TYPES(TYPE_BUG, TYPE_PSYCHIC),

        .catchRate = 90,
        .evYield_Defense = 3,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_MONSTER),
        .abilities = { ABILITY_FOREWARN, ABILITY_LEVITATE, ABILITY_TELEPATHY },
        .bodyColor = BODY_COLOR_PINK,
        .speciesName = _("Coleangios"),
        .categoryName = _("Pétalinsect"),
        .height = 17,
        .weight = 1000,

        .description = COMPOUND_STRING(
            "De récentes études menées sur ce Pokémon\n"
            "révèlent que son ADN est composé à 33%\n"
            "du gène Dracozium responsable du type\n"
            "dragon chez les Pokémon."),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_COLEANGIOS,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Blopeller,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 3,
        .enemyMonElevation = 9,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Blopeller,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Blopeller,
        .shinyPalette = gMonShinyPalette_Blopeller,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_TAUPETI] =
    {
        .baseHP        = 50,
        .baseAttack    = 40,
        .baseDefense   = 65,
        .baseSpAttack  = 15,
        .baseSpDefense = 30,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_GROUND),
        .catchRate = 205,
        .expYield = 97,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_RUN_AWAY, ABILITY_OBLIVIOUS, ABILITY_SAND_RUSH},
        
        .speciesName = _("Taupéti"),
        .categoryName = _("Taupe"),
        .height = 5,
        .weight = 300,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TAUPETI,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Taupeti,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 14,
         
        .backPic = gMonBackPic_Taupeti,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 11,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Taupeti,
        .shinyPalette = gMonShinyPalette_Taupeti,
        .iconSprite = gMonIcon_Taupeti,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 20, SPECIES_TAUPASSAGE}),
    },

    [SPECIES_TAUPASSAGE] =
    {
        .baseHP        = 40,
        .baseAttack    = 80,
        .baseDefense   = 87,
        .baseSpAttack  = 35,
        .baseSpDefense = 49,
        .baseSpeed     = 53,
        .types = MON_TYPES(TYPE_GROUND),
        .catchRate = 127,
        .expYield = 103,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_TRUANT, ABILITY_STALL, ABILITY_OWN_TEMPO},
        
        .speciesName = _("Taupassage"),
        .categoryName = _("Grosse Taupe"),
        .height = 8,
        .weight = 700,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TAUPASSAGE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Taupassage,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Taupassage,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Taupassage,
        .shinyPalette = gMonShinyPalette_Taupassage,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 0, SPECIES_TAUPERE, CONDITIONS({IF_HOLD_ITEM, ITEM_PROTECTOR})}),
    },

    [SPECIES_TAUPERE] =
    {
        .baseHP        = 69,
        .baseAttack    = 140,
        .baseDefense   = 100,
        .baseSpAttack  = 40,
        .baseSpDefense = 79,
        .baseSpeed     = 72,
        .types = MON_TYPES(TYPE_FIGHTING, TYPE_GROUND),
        .catchRate = 80,
        .expYield = 199,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_EARLY_BIRD, ABILITY_GUTS, ABILITY_SAND_RUSH},
        
        .speciesName = _("Taupère"),
        .categoryName = _("Vétéran"),
        .height = 16,
        .weight = 950,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TAUPERE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GERBUZZ] =
    {
        .baseHP        = 40,
        .baseAttack    = 61,
        .baseDefense   = 45,
        .baseSpAttack  = 75,
        .baseSpDefense = 45,
        .baseSpeed     = 90,
        .types = MON_TYPES(TYPE_ELECTRIC),
        .catchRate = 190,
        .expYield = 76,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 10,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_STATIC, ABILITY_SAND_RUSH, ABILITY_LIGHTNING_ROD},
        
        .speciesName = _("Gerbuzz"),
        .categoryName = _("Gerbille"),
        .height = 2,
        .weight = 12,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GERBUZZ,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Gerbuzz,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
         
        .backPic = gMonBackPic_Gerbuzz,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 2,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Gerbuzz,
        .shinyPalette = gMonShinyPalette_Gerbuzz,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sGerbuzzLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_THUNDER_STONE, SPECIES_TESLANTEN}),
    },

    [SPECIES_TESLANTEN] =
    {
        .baseHP        = 70,
        .baseAttack    = 96,
        .baseDefense   = 60,
        .baseSpAttack  = 75,
        .baseSpDefense = 74,
        .baseSpeed     = 115,
        .types = MON_TYPES(TYPE_ELECTRIC),
        .catchRate = 100,
        .expYield = 151,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 10,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_STATIC, ABILITY_SAND_RUSH, ABILITY_LIGHTNING_ROD},
        
        .speciesName = _("Teslanten"),
        .categoryName = _("Gerbille"),
        .height = 10,
        .weight = 300,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TESLANTEN,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sTeslantenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GALEMIMI] =
    {
        .baseHP        = 75,
        .baseAttack    = 33,
        .baseDefense   = 50,
        .baseSpAttack  = 30,
        .baseSpDefense = 30,
        .baseSpeed     = 5,
        .types = MON_TYPES(TYPE_ROCK),
        .catchRate = 205,
        .expYield = 58,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_STURDY, ABILITY_SAND_STREAM, ABILITY_SOUNDPROOF},
        
        .speciesName = _("Galemimi"),
        .categoryName = _("Galet"),
        .height = 2,
        .weight = 100,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GALEMIMI,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Galemimi,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Galemimi,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 9,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Galemimi,
        .shinyPalette = gMonShinyPalette_Galemimi,
        .iconSprite = gMonIcon_Galemimi,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sGalemimiLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 19, SPECIES_GALEM}),
    },

    [SPECIES_GALEM] =
    {
        .baseHP        = 95,
        .baseAttack    = 68,
        .baseDefense   = 61,
        .baseSpAttack  = 81,
        .baseSpDefense = 62,
        .baseSpeed     = 10,
        .types = MON_TYPES(TYPE_ROCK),
        .catchRate = 127,
        .expYield = 129,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_STURDY, ABILITY_SAND_STREAM, ABILITY_SOUNDPROOF},
        
        .speciesName = _("Galem"),
        .categoryName = _("Galet Golem"),
        .height = 15,
        .weight = 1000,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GALEM,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Galem,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
         
        .backPic = gMonBackPic_Galem,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Galem,
        .shinyPalette = gMonShinyPalette_Galem,
        .iconSprite = gMonIcon_Galem,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sGalemLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 37, SPECIES_WARDELITH}),
    },

    [SPECIES_WARDELITH] =
    {
        .baseHP        = 140,
        .baseAttack    = 82,
        .baseDefense   = 71,
        .baseSpAttack  = 120,
        .baseSpDefense = 72,
        .baseSpeed     = 15,
        .types = MON_TYPES(TYPE_ROCK),
        .catchRate = 70,
        .expYield = 167,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_STURDY, ABILITY_SAND_STREAM, ABILITY_SOUNDPROOF},
        
        .speciesName = _("Wardelith"),
        .categoryName = _("Gardien"),
        .height = 29,
        .weight = 3000,
        //data
        .evYield_SpDefense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_WARDELITH,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Wardelith,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Wardelith,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Wardelith,
        .shinyPalette = gMonShinyPalette_Wardelith,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sWardelithLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GROUNDER] =
    {
        .baseHP        = 90,
        .baseAttack    = 93,
        .baseDefense   = 132,
        .baseSpAttack  = 77,
        .baseSpDefense = 58,
        .baseSpeed     = 43,
        .types = MON_TYPES(TYPE_GROUND),
        .catchRate = 100,
        .expYield = 180,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_ARENA_TRAP, ABILITY_SHADOW_TAG, ABILITY_COLOR_CHANGE},
        
        .speciesName = _("Grounder"),
        .categoryName = _("Terrain"),
        .height = 9999,
        .weight = 9999,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GROUNDER,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Grounder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
         
        .backPic = gMonBackPic_Grounder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Grounder,
        .shinyPalette = gMonShinyPalette_Grounder,
        .iconSprite = gMonIcon_Grounder,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_SNIFOUY] =
    {
        .baseHP        = 50,
        .baseAttack    = 30,
        .baseDefense   = 30,
        .baseSpAttack  = 40,
        .baseSpDefense = 50,
        .baseSpeed     = 30,
        .types = MON_TYPES(TYPE_FIGHTING),
        .catchRate = 235,
        .expYield = 66,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_ANTICIPATION ,ABILITY_HUGE_POWER, ABILITY_RATTLED},
        
        .speciesName = _("Snifouy"),
        .categoryName = _("Chouineur"),
        .height = 6,
        .weight = 40,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SNIFOUY,
        .description = COMPOUND_STRING(
            "De nature très craintives les Snifouy\n"
            "manquent de confiance en eux, cependant\n"
            "ils révèlent une grande puissance\n"
            "lorsque de lien solide sont noués avec\n"
            "leur dresseurs."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Snifouy,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
         
        .backPic = gMonBackPic_Snifouy,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 1,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Snifouy,
        .shinyPalette = gMonShinyPalette_Snifouy,
        .iconSprite = gMonIcon_Snifouy,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 0, SPECIES_FISTFOUY, CONDITIONS({IF_MIN_FRIENDSHIP, FRIENDSHIP_EVO_THRESHOLD})}),
    },

    [SPECIES_FISTFOUY] =
    {
        .baseHP        = 75,
        .baseAttack    = 61,
        .baseDefense   = 86,
        .baseSpAttack  = 80,
        .baseSpDefense = 76,
        .baseSpeed     = 92,
        .types = MON_TYPES(TYPE_FIGHTING),
        .catchRate = 80,
        .expYield = 149,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_ANTICIPATION ,ABILITY_HUGE_POWER, ABILITY_RATTLED},
        
        .speciesName = _("Fistfouy"),
        .categoryName = _("Revanche"),
        .height = 14,
        .weight = 600,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FISTFOUY,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Fistfouy,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Fistfouy,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Fistfouy,
        .shinyPalette = gMonShinyPalette_Fistfouy,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_NEKOFEE] =
    {
        .baseHP        = 80,
        .baseAttack    = 83,
        .baseDefense   = 67,
        .baseSpAttack  = 98,
        .baseSpDefense = 80,
        .baseSpeed     = 75,
        .types = MON_TYPES(TYPE_FAIRY, TYPE_FIRE),
        .catchRate = 130,
        .expYield = 166,
        
        .genderRatio = PERCENT_FEMALE(75),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_FLAME_BODY, ABILITY_NATURAL_CURE, ABILITY_FAIRY_AURA},
        
        .speciesName = _("Nekofee"),
        .categoryName = _("Chafé latte"),
        .height = 3,
        .weight = 1,
        //data
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NEKOFEE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Nekofee,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
         
        .backPic = gMonBackPic_Nekofee,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 6,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Nekofee,
        .shinyPalette = gMonShinyPalette_Nekofee,
        .iconSprite = gMonIcon_Nekofee,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PLOUFFY] =
    {
        .baseHP        = 50,
        .baseAttack    = 32,
        .baseDefense   = 30,
        .baseSpAttack  = 65,
        .baseSpDefense = 35,
        .baseSpeed     = 53,
        .types = MON_TYPES(TYPE_WATER, TYPE_PSYCHIC),
        .catchRate = 220,
        .expYield = 48,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_UNBURDEN, ABILITY_RAIN_DISH, ABILITY_MAGIC_GUARD},
        
        .speciesName = _("Plouffy"),
        .categoryName = _("Canardebain"),
        .height = 1,
        .weight = 5,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PLOUFFY,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Plouffy,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 12,
         
        .backPic = gMonBackPic_Plouffy,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Plouffy,
        .shinyPalette = gMonShinyPalette_Plouffy,
        .iconSprite = gMonIcon_Plouffy,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 26, SPECIES_COINQWACK}),
    },

    [SPECIES_COINQWACK] =
    {
        .baseHP        = 52,
        .baseAttack    = 66,
        .baseDefense   = 70,
        .baseSpAttack  = 92,
        .baseSpDefense = 80,
        .baseSpeed     = 53,
        .types = MON_TYPES(TYPE_WATER, TYPE_PSYCHIC),
        .catchRate = 127,
        .expYield = 133,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_UNBURDEN, ABILITY_RAIN_DISH, ABILITY_MAGIC_GUARD},
        
        .speciesName = _("Coinqwack"),
        .categoryName = _("Canardebain"),
        .height = 5,
        .weight = 100,
        //data
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_COINQWACK,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Coinqwack,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 3,
         
        .backPic = gMonBackPic_Coinqwack,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Coinqwack,
        .shinyPalette = gMonShinyPalette_Coinqwack,
        .iconSprite = gMonIcon_Coinqwack,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 33, SPECIES_COLBOUEE}),
    },

    [SPECIES_COLBOUEE] =
    {
        .baseHP        = 65,
        .baseAttack    = 50,
        .baseDefense   = 85,
        .baseSpAttack  = 124,
        .baseSpDefense = 105,
        .baseSpeed     = 71,
        .types = MON_TYPES(TYPE_WATER, TYPE_PSYCHIC),
        .catchRate = 100,
        .expYield = 178,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_UNBURDEN, ABILITY_RAIN_DISH, ABILITY_MAGIC_GUARD},
        
        .speciesName = _("Colbouée"),
        .categoryName = _("Canardebain"),
        .height = 13,
        .weight = 280,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_COLBOUEE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Colbouee,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Colbouee,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Colbouee,
        .shinyPalette = gMonShinyPalette_Colbouee,
        .iconSprite = gMonIcon_Colbouee,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GIRABAFFE] = 
    {
        .baseHP        = 40,
        .baseAttack    = 70,
        .baseDefense   = 50,
        .baseSpAttack  = 50,
        .baseSpDefense = 50,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_BUG, TYPE_NORMAL),

        .catchRate = 200,
        .expYield = 50,
        .evYield_HP = 1,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_FIELD),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Girabaffe"),
        .categoryName = _("Hanneton"),
        .height = 5,
        .weight = 40,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_LEVEL, 28, SPECIES_BUBULLON}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PLOPETIT,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Plopetit,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Plopetit,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Plopetit,
        .shinyPalette = gMonShinyPalette_Plopetit,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_COUMONTE] = 
    {
        .baseHP        = 70,
        .baseAttack    = 110,
        .baseDefense   = 82,
        .baseSpAttack  = 70,
        .baseSpDefense = 81,
        .baseSpeed     = 72,
        .types = MON_TYPES(TYPE_BUG, TYPE_NORMAL),

        .catchRate = 100,
        .expYield = 164,
        .evYield_SpDefense = 2,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_FIELD),
        .abilities = { ABILITY_WATER_BUBBLE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Coumonté"),
        .categoryName = _("Hanneton"),
        .height = 9,
        .weight = 750,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_BUBULLON,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Bubullon,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Bubullon,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Bubullon,
        .shinyPalette = gMonShinyPalette_Bubullon,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_HEMOGLEZAR] =
    {
        .baseHP        = 52,
        .baseAttack    = 41,
        .baseDefense   = 60,
        .baseSpAttack  = 85,
        .baseSpDefense = 46,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_GROUND, TYPE_FIRE),
        .catchRate = 225,
        .expYield = 87,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_THERMOFRAPPE,*/ ABILITY_DRY_SKIN, ABILITY_SAND_VEIL},
        
        .speciesName = _("Hemoglézar"),
        .categoryName = _("Sang Lezard"),
        .height = 4,
        .weight = 50,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_HEMOGLEZAR,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Hemoglezar,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
         
        .backPic = gMonBackPic_Hemoglezar,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Hemoglezar,
        .shinyPalette = gMonShinyPalette_Hemoglezar,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 43, SPECIES_SANGLODON}),
    },

    [SPECIES_SANGLODON] =
    {
        .baseHP        = 80,
        .baseAttack    = 126,
        .baseDefense   = 87,
        .baseSpAttack  = 92,
        .baseSpDefense = 87,
        .baseSpeed     = 82,
        .types = MON_TYPES(TYPE_GROUND, TYPE_FIRE),
        .catchRate = 35,
        .expYield = 193,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_THERMOFRAPPE,*/ ABILITY_DRY_SKIN, ABILITY_SAND_VEIL},
        
        .speciesName = _("Sanglodon"),
        .categoryName = _("Bouillant"),
        .height = 18,
        .weight = 800,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SANGLODON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Sanglodon,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Sanglodon,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 4,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sanglodon,
        .shinyPalette = gMonShinyPalette_Sanglodon,
        .iconSprite = gMonIcon_Sanglodon,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_FEUVALIER] =
    {
        .baseHP        = 30,
        .baseAttack    = 22,
        .baseDefense   = 44,
        .baseSpAttack  = 90,
        .baseSpDefense = 36,
        .baseSpeed     = 96,
        .types = MON_TYPES(TYPE_FIRE),
        .catchRate = 120,
        .expYield = 68,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_LEVITATE, ABILITY_FLAME_BODY, ABILITY_GRIM_NEIGH },
        
        .speciesName = _("Feuvalier"),
        .categoryName = _("Crâne Cavale"),
        .height = 5,
        .weight = 300,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FEUVALIER,
        .description = COMPOUND_STRING(
            "Certains voyageurs rapportent qu'ils ont\n"
            "déjà été guidés dans le désert par des\n"
            "silhouettes étranges chevauchant des\n"
            "Agohenies pendant la nuit."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_DUSK_STONE, SPECIES_AGOHENIE}),
    },

    [SPECIES_AGOHENIE] =
    {
        .baseHP        = 61,
        .baseAttack    = 83,
        .baseDefense   = 90,
        .baseSpAttack  = 120,
        .baseSpDefense = 56,
        .baseSpeed     = 100,
        .types = MON_TYPES(TYPE_FIRE, TYPE_GHOST),
        .catchRate = 35,
        .expYield = 199,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_LEVITATE, ABILITY_FLAME_BODY, ABILITY_GRIM_NEIGH},
        
        .speciesName = _("Agohénie"),
        .categoryName = _("Agonie"),
        .height = 20,
        .weight = 2010,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_AGOHENIE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_KATCHINA] =
    {
        .baseHP        = 50,
        .baseAttack    = 50,
        .baseDefense   = 50,
        .baseSpAttack  = 50,
        .baseSpDefense = 50,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_PSYCHIC),
        .catchRate = 200,
        .expYield = 66,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,   
        
        .abilities = {ABILITY_COMATOSE},
        
        .speciesName = _("Katchina"),
        .categoryName = _("Attrape Rêve"),
        .height = 6,
        .weight = 20,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_PINK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_KATCHINA,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 0, SPECIES_ELKATCHINA, CONDITIONS({IF_KNOWS_MOVE, MOVE_FLYING_PRESS})}),
    },

    [SPECIES_ELKATCHINA] =
    {
        .baseHP        = 116,
        .baseAttack    = 81,
        .baseDefense   = 75,
        .baseSpAttack  = 115,
        .baseSpDefense = 75,
        .baseSpeed     = 55,
        .types = MON_TYPES(TYPE_PSYCHIC, TYPE_FIGHTING),
        .catchRate = 50,
        .expYield = 181,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_COMATOSE},
        
        .speciesName = _("ElKatchina"),
        .categoryName = _("Tabasse Rêve"),
        .height = 14,
        .weight = 300,
        //data
        .evYield_HP = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_PINK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ELKATCHINA,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_ALWY] =
    {
        .baseHP        = 43,
        .baseAttack    = 44,
        .baseDefense   = 60,
        .baseSpAttack  = 40,
        .baseSpDefense = 55,
        .baseSpeed     = 45,
        .types = MON_TYPES(TYPE_GRASS, TYPE_GROUND),
        .catchRate = 200,
        .expYield = 59,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_SKIN_CARE,*/ ABILITY_WATER_VEIL, ABILITY_IRON_BARBS},
        
        .speciesName = _("Alwy"),
        .categoryName = _("Aloe Vera"),
        .height = 2,
        .weight = 150,
        //data
        .evYield_Defense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ALWY,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 23, SPECIES_VEROPHYLA}),
    },

    [SPECIES_VEROPHYLA] =
    {
        .baseHP        = 72,
        .baseAttack    = 54,
        .baseDefense   = 82,
        .baseSpAttack  = 70,
        .baseSpDefense = 75,
        .baseSpeed     = 62,
        .types = MON_TYPES(TYPE_GRASS, TYPE_GROUND),
        .catchRate = 127,
        .expYield = 133,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_SKIN_CARE,*/ ABILITY_WATER_VEIL, ABILITY_IRON_BARBS},
        
        .speciesName = _("Verophyla"),
        .categoryName = _("Aloe Vera"),
        .height = 3,
        .weight = 400,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_VEROPHYLA,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_METAL_COAT, SPECIES_VERACINA}),
    },

    [SPECIES_VERACINA] =
    {
        .baseHP        = 82,
        .baseAttack    = 79,
        .baseDefense   = 118,
        .baseSpAttack  = 91,
        .baseSpDefense = 80,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_GRASS, TYPE_STEEL),
        .catchRate = 75,
        .expYield = 173,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_SKIN_CARE,*/ ABILITY_FILTER, ABILITY_IRON_BARBS},
        
        .speciesName = _("Veracina"),
        .categoryName = _("Aloe Vera"),
        .height = 9,
        .weight = 1200,
        //data
        .evYield_Defense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_VERACINA,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Veracina,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Veracina,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 2,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Veracina,
        .shinyPalette = gMonShinyPalette_Veracina,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_SQUALIL] =
    {
        .baseHP        = 55,
        .baseAttack    = 60,
        .baseDefense   = 25,
        .baseSpAttack  = 40,
        .baseSpDefense = 33,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_FIRE, TYPE_WATER),
        .catchRate = 155,
        .expYield = 100,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SWIFT_SWIM, ABILITY_FLASH_FIRE, ABILITY_STRONG_JAW},
        
        .speciesName = _("Squalil"),
        .categoryName = _("Requin Lave"),
        .height = 9,
        .weight = 1000,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SQUALIL,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Squalil,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Squalil,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 7,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Squalil,
        .shinyPalette = gMonShinyPalette_Squalil,
        .iconSprite = gMonIcon_Squalil,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 37, SPECIES_SQUALAVA}),
    },

    [SPECIES_SQUALAVA] =
    {
        .baseHP        = 90,
        .baseAttack    = 90,
        .baseDefense   = 55,
        .baseSpAttack  = 90,
        .baseSpDefense = 65,
        .baseSpeed     = 86,
        .types = MON_TYPES(TYPE_FIRE, TYPE_WATER),
        .catchRate = 80,
        .expYield = 166,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SWIFT_SWIM, ABILITY_FLASH_FIRE, ABILITY_STRONG_JAW},
        
        .speciesName = _("Squalava"),
        .categoryName = _("Requin Lave"),
        .height = 25,
        .weight = 3000,
        //data
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SQUALAVA,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 7,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 50, SPECIES_MAGMALODON}/*,
                                {EVO_LEVEL, ITEM_PIERRE_MAGMA, SPECIES_MAGMALODON}*/),
    },

    [SPECIES_MAGMALODON] =
    {
        .baseHP        = 110,
        .baseAttack    = 135,
        .baseDefense   = 95,
        .baseSpAttack  = 65,
        .baseSpDefense = 80,
        .baseSpeed     = 65,
        .types = MON_TYPES(TYPE_FIRE, TYPE_WATER),
        .catchRate = 35,
        .expYield = 242,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SWIFT_SWIM, ABILITY_FLASH_FIRE, ABILITY_STRONG_JAW},
        
        .speciesName = _("Magmalodon"),
        .categoryName = _("Requin Magma"),
        .height = 150,
        .weight = 65535,
        //data
        .evYield_Attack= 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MAGMALODON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_MANTAMI] =
    {
        .baseHP        = 42,
        .baseAttack    = 15,
        .baseDefense   = 100,
        .baseSpAttack  = 48,
        .baseSpDefense = 75,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_FLYING, TYPE_GROUND),
        .catchRate = 170,
        .expYield = 88,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SAND_STREAM, ABILITY_NONE, ABILITY_SAND_RUSH},
        
        .speciesName = _("Mantami"),
        .categoryName = _("Raie Manta"),
        .height = 6,
        .weight = 80,
        //data
        .evYield_Defense = 1,
        .evYield_SpDefense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MANTAMI,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 33, SPECIES_TOURBIMANTA}),
    },

    [SPECIES_TOURBIMANTA] =
    {
        .baseHP        = 75,
        .baseAttack    = 30,
        .baseDefense   = 140,
        .baseSpAttack  = 90,
        .baseSpDefense = 85,
        .baseSpeed     = 58,
        .types = MON_TYPES(TYPE_FLYING, TYPE_GROUND),
        .catchRate = 35,
        .expYield = 203,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SAND_STREAM, ABILITY_NONE, ABILITY_SAND_RUSH},
        
        .speciesName = _("Tourbimanta"),
        .categoryName = _("Raie Manta"),
        .height = 22,
        .weight = 1300,
        //data
        .evYield_Defense = 2,
        .evYield_SpDefense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TOURBIMANTA,
        .description = COMPOUND_STRING(
            "Ces grands oiseaux se dissimulent\n"
            "souvent dans le sable pour surprendre\n"
            "les Sanglodon. Ils provoquent de\n"
            "violentes tempête de sable lorsqu'ils\n"
            "battent des ailes."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_ANCAT] =
    {
        .baseHP        = 40,
        .baseAttack    = 80,
        .baseDefense   = 56,
        .baseSpAttack  = 55,
        .baseSpDefense = 55,
        .baseSpeed     = 96,
        .types = MON_TYPES(TYPE_GROUND, TYPE_GHOST),
        .catchRate = 170,
        .expYield = 69,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_CURSED_BODY, ABILITY_INFILTRATOR, ABILITY_SAND_STREAM},
        
        .speciesName = _("Ancat"),
        .categoryName = _("Glyfélin"),
        .height = 7,
        .weight = 110,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ANCAT,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 32, SPECIES_PSALMEURTRI}),
    },

    [SPECIES_PSALMEURTRI] =
    {
        .baseHP        = 90,
        .baseAttack    = 50,
        .baseDefense   = 80,
        .baseSpAttack  = 95,
        .baseSpDefense = 120,
        .baseSpeed     = 90,
        .types = MON_TYPES(TYPE_GROUND, TYPE_GHOST),
        .catchRate = 25,
        .expYield = 152,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_CURSED_BODY, ABILITY_INFILTRATOR, ABILITY_SAND_STREAM},
        
        .speciesName = _("Psalmeurtri"),
        .categoryName = _("Glyfélin"),
        .height = 15,
        .weight = 10,
        //data
        .evYield_Defense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PSALMEURTRI,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_HIEROCCULTE] =
    {
        .baseHP        = 76,
        .baseAttack    = 40,
        .baseDefense   = 109,
        .baseSpAttack  = 112,
        .baseSpDefense = 92,
        .baseSpeed     = 67,
        .types = MON_TYPES(TYPE_GROUND, TYPE_DARK),
        .catchRate = 25,
        .expYield = 152,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_INFILTRATOR/*ABILITY_GRAVITY_FALLS*/},
        
        .speciesName = _("Hierocculte"),
        .categoryName = _("Énigme"),
        .height = 10,
        .weight = 1000,
        //data
        .evYield_Defense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PSALMEURTRI,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Hierocculte,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 5,
         
        .backPic = gMonBackPic_Hierocculte,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Hierocculte,
        .shinyPalette = gMonShinyPalette_Hierocculte,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_CHEEPOUF] = 
    {
        .baseHP        = 45,
        .baseAttack    = 45,
        .baseDefense   = 25,
        .baseSpAttack  = 65,
        .baseSpDefense = 30,
        .baseSpeed     = 55,
        .types = MON_TYPES(TYPE_ELECTRIC, TYPE_FIRE),

        .catchRate = 155,
        .expYield = 66,
        .evYield_SpAttack = 1,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .abilities = { ABILITY_SHIELD_DUST, ABILITY_FLASH_FIRE, ABILITY_SURGE_SURFER},
        .bodyColor = BODY_COLOR_RED,
        .speciesName = _("Cheepouf"),
        .categoryName = _("Cheetos"),
        .height = 7,
        .weight = 90,

        .description = COMPOUND_STRING(
            "Dans la nature, ces créatures espiègles\n"
            "débordent d'énergie. Mais une caresse et\n"
            "votre main risque de finir saupoudrée\n"
            "d'une fine poussière orange."),

        .evolutions = EVOLUTION({EVO_LEVEL, 31, SPECIES_CHEESETAH}),
        
        .cryId = CRY_NONE,
        
         .natDexNum = NATIONAL_DEX_CHEEPOUF,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Cheepouf,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 9,

         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Cheepouf,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Cheepouf,
        .shinyPalette = gMonShinyPalette_Cheepouf,
        .iconSprite = gMonIcon_Cheepouf,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_CHEESETAH] = 
    {
        .baseHP        = 69,
        .baseAttack    = 117,
        .baseDefense   = 52,
        .baseSpAttack  = 99,
        .baseSpDefense = 50,
        .baseSpeed     = 132,
        .types = MON_TYPES(TYPE_ELECTRIC, TYPE_FIRE),

        .catchRate = 80,
        .expYield = 155,
        .evYield_Speed = 3,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .abilities = { ABILITY_SHIELD_DUST, ABILITY_FLASH_FIRE, ABILITY_SURGE_SURFER },
        .bodyColor = BODY_COLOR_RED,
        .speciesName = _("Cheesetah"),
        .categoryName = _("Cheetos"),
        .height = 14,
        .weight = 640,

        .description = COMPOUND_STRING(
            "Déporté de Cap Island pour sa mocheté,\n"
            "Cheesetah s'est bonifié à Joviah du à\n"
            "son nouveau régime alimentaire composé\n"
            "de lézard."),
        
        .cryId = CRY_NONE,
        
         .natDexNum = NATIONAL_DEX_CHEESETAH,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Cheesetah,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 2,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Cheesetah,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Cheesetah,
        .shinyPalette = gMonShinyPalette_Cheesetah,
        .iconSprite = gMonIcon_Cheesetah,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_KHEPRISUN] = 
    {
        .baseHP        = 70,
        .baseAttack    = 70,
        .baseDefense   = 40,
        .baseSpAttack  = 150,
        .baseSpDefense = 80,
        .baseSpeed     = 20,
        .types = MON_TYPES(TYPE_FIRE, TYPE_STEEL),

        .catchRate = 80,
        .expYield = 203,
        .evYield_SpAttack = 3,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 40,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_MINERAL),
        .abilities = { ABILITY_DROUGHT, ABILITY_NONE, ABILITY_LEVITATE },
        .bodyColor = BODY_COLOR_YELLOW,
        .speciesName = _("Kheprisun"),
        .categoryName = _("Soleil"),
        .height = 1,
        .weight = 100,

        .description = COMPOUND_STRING(
            "Jadis vénéré par les civilisations\n"
            "anciennes, il est aujourd'hui mal perçu\n"
            "en raison de son association avec les\n"
            "saisons de sécheresse et le manque de\n"
            "récolte."),
        
        .cryId = CRY_NONE,
        
         .natDexNum = NATIONAL_DEX_KHEPRISUN,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GESTICOT] =
    {
        .baseHP        = 69,
        .baseAttack    = 60,
        .baseDefense   = 68,
        .baseSpAttack  = 40,
        .baseSpDefense = 70,
        .baseSpeed     = 49,
        .types = MON_TYPES(TYPE_GROUND),
        .catchRate = 155,
        .expYield = 100,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_STORM_DRAIN, ABILITY_EARTH_EATER, ABILITY_HUSTLE},
        
        .speciesName = _("Gesticot"),
        .categoryName = _("Laboureur"),
        .height = 30,
        .weight = 4000,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GESTICOT,
        .description = COMPOUND_STRING(
            "Il est souvent utilisé comme appat par\n"
            "les pecheurs."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Gesticot,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 9,
         
        .backPic = gMonBackPic_Gesticot,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Gesticot,
        .shinyPalette = gMonShinyPalette_Gesticot,
        .iconSprite = gMonIcon_Gesticot,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_LEAF_STONE, SPECIES_TERRAKAMI}),
    },

    [SPECIES_TERRAKAMI] =
    {
        .baseHP        = 96,
        .baseAttack    = 110,
        .baseDefense   = 105,
        .baseSpAttack  = 85,
        .baseSpDefense = 88,
        .baseSpeed     = 56,
        .types = MON_TYPES(TYPE_GROUND, TYPE_DRAGON),
        .catchRate = 20,
        .expYield = 173,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_STORM_DRAIN, ABILITY_EARTH_EATER, ABILITY_SEED_SOWER},
        
        .speciesName = _("Terrakami"),
        .categoryName = _("Ver Fertile"),
        .height = 190,
        .weight = 65535,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TERRAKAMI,
        .description = COMPOUND_STRING(
            "Très apprécié des fermiers. Ce pokémon\n"
            "laboure les terres naturellement grace\n"
            "au mouvement de ses déplacements sous\n"
            "terre."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Terrakami,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Terrakami,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Terrakami,
        .shinyPalette = gMonShinyPalette_Terrakami,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_VEROTE] =
    {
        .baseHP        = 96,
        .baseAttack    = 5,
        .baseDefense   = 35,
        .baseSpAttack  = 76,
        .baseSpDefense = 35,
        .baseSpeed     = 35,
        .types = MON_TYPES(TYPE_BUG, TYPE_DARK),
        .catchRate = 180,
        .expYield = 77,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_GLUTTONY, ABILITY_INFILTRATOR , ABILITY_DAMP},
        
        .speciesName = _("Verote"),
        .categoryName = _("Steak"),
        .height = 8,
        .weight = 90,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_VEROTE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Verote,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Verote,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Verote,
        .shinyPalette = gMonShinyPalette_Verote,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_ROTTENIA}
                                /*, {EVO_ITEM, ITEM_MAIN_PUTRIDE, SPECIES_ROTTENIA}*/),
    },

    [SPECIES_ROTTENIA] =
    {
        .baseHP        = 134,
        .baseAttack    = 74,
        .baseDefense   = 68,
        .baseSpAttack  = 76,
        .baseSpDefense = 94,
        .baseSpeed     = 6,
        .types = MON_TYPES(TYPE_BUG, TYPE_DARK),
        .catchRate = 50,
        .expYield = 144,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_GLUTTONY, ABILITY_INFILTRATOR , ABILITY_DAMP},
        
        .speciesName = _("Rottenia"),
        .categoryName = _("Tenia"),
        .height = 10,
        .weight = 1100,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ROTTENIA,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Rottenia,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Rottenia,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 1,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Rottenia,
        .shinyPalette = gMonShinyPalette_Rottenia,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BOH] =
    {
        .baseHP        = 24,
        .baseAttack    = 20,
        .baseDefense   = 34,
        .baseSpAttack  = 15,
        .baseSpDefense = 26,
        .baseSpeed     = 20,
        .types = MON_TYPES(TYPE_POISON),
        .catchRate = 255,
        .expYield = 30,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_STENCH, ABILITY_OBLIVIOUS, ABILITY_UNAWARE},
        
        .speciesName = _("Boh"),
        .categoryName = _("Mutant"),
        .height = 1,
        .weight = 10,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_BOH,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Boh,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 5,
         
        .backPic = gMonBackPic_Boh,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Boh,
        .shinyPalette = gMonShinyPalette_Boh,
        .iconSprite = gMonIcon_Boh,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_EUARK}),
    },

    [SPECIES_EUARK] =
    {
        .baseHP        = 40,
        .baseAttack    = 59,
        .baseDefense   = 55,
        .baseSpAttack  = 32,
        .baseSpDefense = 50,
        .baseSpeed     = 28,
        .types = MON_TYPES(TYPE_POISON),
        .catchRate = 140,
        .expYield = 86,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_STENCH, ABILITY_OBLIVIOUS, ABILITY_AFTERMATH},
        
        .speciesName = _("Euark"),
        .categoryName = _("Dégoutant"),
        .height = 9,
        .weight = 200,
        //data
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_EUARK,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Euark,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Euark,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Euark,
        .shinyPalette = gMonShinyPalette_Euark,
        .iconSprite = gMonIcon_Euark,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_OHHAERK}),
    },

    [SPECIES_OHHAERK] =
    {
        .baseHP        = 95,
        .baseAttack    = 90,
        .baseDefense   = 90,
        .baseSpAttack  = 87,
        .baseSpDefense = 85,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_POISON),
        .catchRate = 70,
        .expYield = 138,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_STENCH, ABILITY_STICKY_HOLD, ABILITY_AFTERMATH},
        
        .speciesName = _("Ohhaerk"),
        .categoryName = _("Repugnant"),
        .height = 11,
        .weight = 1000,
        //data
        .evYield_HP = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_OHHAERK,
        .description = COMPOUND_STRING(
            "Malgré la force de sa puissance\n"
            "machoire, Ohhaerk est malformé et ne\n"
            "peut donc pas fermer sa bouche. Son\n"
            "haleine putride se répends donc dans\n"
            "l'air."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Ohhaerk,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Ohhaerk,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Ohhaerk,
        .shinyPalette = gMonShinyPalette_Ohhaerk,
        .iconSprite = gMonIcon_Ohhaerk,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_ENDORMINI] =
    {
        .baseHP        = 30,
        .baseAttack    = 41,
        .baseDefense   = 34,
        .baseSpAttack  = 65,
        .baseSpDefense = 54,
        .baseSpeed     = 66,
        .types = MON_TYPES(TYPE_DARK),
        .catchRate = 145,
        .expYield = 82,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_ARENA_TRAP, ABILITY_INTIMIDATE, ABILITY_BAD_DREAMS},
        
        .speciesName = _("Endormimi"),
        .categoryName = _("Paralysie"),
        .height = 6,
        .weight = 70,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SLEEPOMPIK,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Sleepompik,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 10,
         
        .backPic = gMonBackPic_Sleepompik,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sleepompik,
        .shinyPalette = gMonShinyPalette_Sleepompik,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 26, SPECIES_OMINOUSLEH}),
    },

    [SPECIES_OMINOUSLEH] =
    {
        .baseHP        = 55,
        .baseAttack    = 91,
        .baseDefense   = 78,
        .baseSpAttack  = 71,
        .baseSpDefense = 65,
        .baseSpeed     = 55,
        .types = MON_TYPES(TYPE_DARK),
        .catchRate = 80,
        .expYield = 149,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_ARENA_TRAP, ABILITY_INTIMIDATE, ABILITY_BAD_DREAMS},
        
        .speciesName = _("Ominousleh"),
        .categoryName = _("Paralysie"),
        .height = 10,
        .weight = 100,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_OMINOUSLEH,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Ominousleh,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Ominousleh,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Ominousleh,
        .shinyPalette = gMonShinyPalette_Ominousleh,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 41, SPECIES_MANDELMAN}),
    },

    [SPECIES_MANDELMAN] =
    {
        .baseHP        = 74,
        .baseAttack    = 109,
        .baseDefense   = 80,
        .baseSpAttack  = 94,
        .baseSpDefense = 87,
        .baseSpeed     = 81,
        .types = MON_TYPES(TYPE_DARK),
        .catchRate = 35,
        .expYield = 200,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_ARENA_TRAP, ABILITY_INTIMIDATE, ABILITY_BAD_DREAMS},
        
        .speciesName = _("Mandelman"),
        .categoryName = _("Paralysie"),
        .height = 19,
        .weight = 300,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MANDELMAN,
        .description = COMPOUND_STRING(
            "Il provoque de violentes terreurs\n"
            "nocturnes à ses victimes. Elles sont\n"
            "traumatisées à vie et refusent de dormir\n"
            "jusqu'à parfois en mourir."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Mandelman,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Mandelman,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Mandelman,
        .shinyPalette = gMonShinyPalette_Mandelman,
        .iconSprite = gMonIcon_Mandelman,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_CILANG] = 
    {
        .baseHP        = 55,
        .baseAttack    = 80,
        .baseDefense   = 50,
        .baseSpAttack  = 45,
        .baseSpDefense = 50,
        .baseSpeed     = 40,
        .types = MON_TYPES(TYPE_FIGHTING, TYPE_ELECTRIC),

        .catchRate = 50,
        .expYield = 144,
        .evYield_HP = 1,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .abilities = { ABILITY_ANALYTIC, ABILITY_LIGHT_METAL, ABILITY_MAGNET_PULL },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Cilang"),
        .categoryName = _("Language"),
        .height = 5,
        .weight = 100,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_ITEM, ITEM_UPGRADE, SPECIES_COMPILEX}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_CILANG,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_COMPILEX] = 
    {
        .baseHP        = 80,
        .baseAttack    = 130,
        .baseDefense   = 80,
        .baseSpAttack  = 60,
        .baseSpDefense = 70,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_FIGHTING, TYPE_ELECTRIC),

        .catchRate = 50,
        .expYield = 244,
        .evYield_SpAttack = 3,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .abilities = { ABILITY_ANALYTIC, ABILITY_LIGHT_METAL, ABILITY_MAGNET_PULL },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Compilex"),
        .categoryName = _("Optimisé"),
        .height = 10,
        .weight = 300,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_COMPILEX,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,  
    },

    [SPECIES_SCRIPTILE] = 
    {
        .baseHP        = 60,
        .baseAttack    = 35,
        .baseDefense   = 60,
        .baseSpAttack  = 80,
        .baseSpDefense = 60,
        .baseSpeed     = 30,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_ELECTRIC),

        .catchRate = 150,
        .expYield = 80,
        .evYield_SpAttack = 1,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 35,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON, EGG_GROUP_MONSTER),

        .abilities = { ABILITY_DOWNLOAD, ABILITY_HEAVY_METAL, ABILITY_TECHNICIAN },

        .bodyColor = BODY_COLOR_BLUE,
        .speciesName = _("Scriptile"),
        .categoryName = _("Debut code"),
        .height = 4,
        .weight = 500,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_ITEM, ITEM_UPGRADE, SPECIES_PYTHAGON}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SCRIPTILE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Scriptile,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 6,
        .enemyMonElevation = 1,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Scriptile,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Scriptile,
        .shinyPalette = gMonShinyPalette_Scriptile,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PYTHAGON] = 
    {
        .baseHP        = 90,
        .baseAttack    = 60,
        .baseDefense   = 85,
        .baseSpAttack  = 120,
        .baseSpDefense = 85,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_ELECTRIC),

        .catchRate = 150,
        .expYield = 80,
        .evYield_SpAttack = 3,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 35,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON, EGG_GROUP_MONSTER),
        .abilities = { ABILITY_DOWNLOAD, ABILITY_HEAVY_METAL, ABILITY_SIMPLE },
        .bodyColor = BODY_COLOR_BLUE,
        .speciesName = _("Pythagon"),
        .categoryName = _("Interprêté"),
        .height = 10,
        .weight = 3000,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PYTHAGON,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Pythagon,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 2,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Pythagon,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Pythagon,
        .shinyPalette = gMonShinyPalette_Pythagon,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_FILOURS] = 
    {
        .baseHP        = 44,
        .baseAttack    = 80,
        .baseDefense   = 50,
        .baseSpAttack  = 22,
        .baseSpDefense = 40,
        .baseSpeed     = 40,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GHOST),

        .catchRate = 205,
        .expYield = 86,
        .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_CURSED_BODY, ABILITY_GUTS, ABILITY_NORMALIZE },
        .bodyColor = BODY_COLOR_YELLOW,
        .speciesName = _("Filours"),
        .categoryName = _("Ourson"),
        .height = 2,
        .weight = 20,

        .description = COMPOUND_STRING(
            "Les Filours prennent vie lorsqu'une\n"
            "peluche, abandonnée car trop abîmée,\n"
            "ressent l'envie de retrouver son\n"
            "propriétaire pour rattraper le temps\n"
            "perdu."),

        .evolutions = EVOLUTION({EVO_LEVEL, 25, SPECIES_POUPOURS}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FILOURS,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_POUPOURS] = 
    {
        .baseHP        = 60,
        .baseAttack    = 95,
        .baseDefense   = 72,
        .baseSpAttack  = 30,
        .baseSpDefense = 75,
        .baseSpeed     = 54,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GHOST),

        .catchRate = 150,
        .expYield = 125,
        .evYield_Attack = 2,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_CURSED_BODY, ABILITY_GUTS, ABILITY_NORMALIZE },
        .bodyColor = BODY_COLOR_YELLOW,
        .speciesName = _("Poupours"),
        .categoryName = _("Couture"),
        .height = 13,
        .weight = 50,

        .description = COMPOUND_STRING(
            "Toujours déterminé à retrouver son ami,\n"
            "il s'entretient sans cesse pour être\n"
            "présentable le jour des retrouvailles,\n"
            "même si ce n'est pas toujours facile"),

        .evolutions = EVOLUTION({EVO_LEVEL, 0, SPECIES_FORBEAR, CONDITIONS({IF_MIN_FRIENDSHIP, FRIENDSHIP_EVO_THRESHOLD})}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_POUPOURS,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_FORBEAR] = 
    {
        .baseHP        = 103,
        .baseAttack    = 133,
        .baseDefense   = 95,
        .baseSpAttack  = 45,
        .baseSpDefense = 60,
        .baseSpeed     = 79,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GHOST),

        .catchRate = 90,
        .expYield = 172,
        .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_CURSED_BODY, ABILITY_GUTS, ABILITY_NORMALIZE },
        .bodyColor = BODY_COLOR_YELLOW,
        .speciesName = _("Forbear"),
        .categoryName = _("Redemption"),
        .height = 16,
        .weight = 700,

        .description = COMPOUND_STRING(
            "L'évolution en Forbear se produit\n"
            "lorsque Poupours est recueilli par un\n"
            "dresseur affectueux. Leur amitié devient\n"
            "alors plus forte que tout. Par contre\n"
            "les jours de son ancien propriétaire\n"
            "sont comptés."),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FORBEAR,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_WIGINI] = 
    {
        .baseHP        = 30,
        .baseAttack    = 60,
        .baseDefense   = 60,
        .baseSpAttack  = 60,
        .baseSpDefense = 40,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_FAIRY, TYPE_NORMAL),

        .catchRate = 205,
        .expYield = 55,
        .evYield_Defense = 1,
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_TANGLING_HAIR, ABILITY_CUTE_CHARM, ABILITY_PIXILATE },
        .bodyColor = BODY_COLOR_PINK,
        .speciesName = _("Wigini"),
        .categoryName = _("Apprenti"),
        .height = 5,
        .weight = 30,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_LEVEL, 33, SPECIES_WIGELLE}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_WIGINI,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_WIGELLE] = 
    {
        .baseHP        = 50,
        .baseAttack    = 80,
        .baseDefense   = 90,
        .baseSpAttack  = 80,
        .baseSpDefense = 60,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_FAIRY, TYPE_NORMAL),

        .catchRate = 150,
        .expYield = 90,
        .evYield_Defense = 2,
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_TANGLING_HAIR, ABILITY_CUTE_CHARM, ABILITY_PIXILATE },
        .bodyColor = BODY_COLOR_PINK,
        .speciesName = _("Wigelle"),
        .categoryName = _("Coiffure"),
        .height = 6,
        .weight = 50,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_LEVEL, 43, SPECIES_WIGOUDI}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_WIGELLE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_WIGOUDI] = 
    {
        .baseHP        = 68,
        .baseAttack    = 95,
        .baseDefense   = 112,
        .baseSpAttack  = 100,
        .baseSpDefense = 65,
        .baseSpeed     = 75,
        .types = MON_TYPES(TYPE_FAIRY, TYPE_NORMAL),

        .catchRate = 90,
        .expYield = 154,
        .evYield_Defense = 3,
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_TANGLING_HAIR, ABILITY_CUTE_CHARM, ABILITY_PIXILATE },
        .bodyColor = BODY_COLOR_PINK,
        .speciesName = _("Wigoudi"),
        .categoryName = _("Vintage"),
        .height = 10,
        .weight = 90,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_WIGOUDI,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PUYOTAN] =
    {
        .baseHP        = 94,
        .baseAttack    = 80,
        .baseDefense   = 75,
        .baseSpAttack  = 70,
        .baseSpDefense = 76,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_DRAGON),
        .catchRate = 125,
        .expYield = 52,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_MARVEL_SCALE, ABILITY_BERSERK, ABILITY_IMPOSTER},
        
        .speciesName = _("Puyotan"),
        .categoryName = _("Mini Kaiju"),
        .height = 10,
        .weight = 500,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PUYOTAN,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Puyotan,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
         
        .backPic = gMonBackPic_Puyotan,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Puyotan,
        .shinyPalette = gMonShinyPalette_Puyotan,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_FLINGUN] = 
    {
        .baseHP        = 25,
        .baseAttack    = 20,
        .baseDefense   = 30,
        .baseSpAttack  = 90,
        .baseSpDefense = 15,
        .baseSpeed     = 30,
        .types = MON_TYPES(TYPE_FIRE, TYPE_FIGHTING),

        .catchRate = 200,
        .expYield = 64,
        .evYield_SpAttack = 1,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .abilities = { ABILITY_BULLETPROOF, ABILITY_SNIPER, ABILITY_QUICK_DRAW },
        .bodyColor = BODY_COLOR_BROWN,
        .speciesName = _("Flingun"),
        .categoryName = _("Pistolet"),
        .height = 4,
        .weight = 50,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_LEVEL, 27, SPECIES_KILLENCIEU}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FLINGUN,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_KILLENCIEU] = 
    {
        .baseHP        = 50,
        .baseAttack    = 65,
        .baseDefense   = 60,
        .baseSpAttack  = 105,
        .baseSpDefense = 50,
        .baseSpeed     = 65,
        .types = MON_TYPES(TYPE_FIRE, TYPE_FIGHTING),

        .catchRate = 127,
        .expYield = 120,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .abilities = { ABILITY_BULLETPROOF, ABILITY_SNIPER, ABILITY_QUICK_DRAW },
        .bodyColor = BODY_COLOR_BROWN,
        .speciesName = _("Killencieu"),
        .categoryName = _("Double Gun"),
        .height = 10,
        .weight = 240,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_LEVEL, 47, SPECIES_FLINKALASH}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_KILLENCIEU,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_FLINKALASH] = 
    {
        .baseHP        = 63,
        .baseAttack    = 80,
        .baseDefense   = 80,
        .baseSpAttack  = 147,
        .baseSpDefense = 70,
        .baseSpeed     = 75,
        .types = MON_TYPES(TYPE_FIRE, TYPE_FIGHTING),

        .catchRate = 50,
        .expYield = 164,
        .evYield_SpAttack = 3,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .abilities = { ABILITY_BULLETPROOF, ABILITY_SNIPER, ABILITY_QUICK_DRAW },
        .bodyColor = BODY_COLOR_BROWN,
        .speciesName = _("Flinkalash"),
        .categoryName = _("Kalash"),
        .height = 15,
        .weight = 470,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FLINKALASH,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_MASKAPPY] =
    {
        .baseHP        = 55,
        .baseAttack    = 78,
        .baseDefense   = 110,
        .baseSpAttack  = 75,
        .baseSpDefense = 110,
        .baseSpeed     = 71,
        .types = MON_TYPES(TYPE_GHOST),
        .catchRate = 127,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Maskappy"),
        .categoryName = _("Comédie"),
        .height = 10,
        .weight = 400,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_DEPREMASK] =
    {
        .baseHP        = 80,
        .baseAttack    = 78,
        .baseDefense   = 105,
        .baseSpAttack  = 95,
        .baseSpDefense = 105,
        .baseSpeed     = 81,
        .types = MON_TYPES(TYPE_GHOST),
        .catchRate = 80,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Depremask"),
        .categoryName = _("Tragique"),
        .height = 19,
        .weight = 840,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_LEGZ] =
    {
        .baseHP        = 67,
        .baseAttack    = 80,
        .baseDefense   = 84,
        .baseSpAttack  = 80,
        .baseSpDefense = 97,
        .baseSpeed     = 97,
        .types = MON_TYPES(TYPE_FIGHTING),
        .catchRate = 60,
        .expYield = 60,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_LIMBER, ABILITY_STAMINA, ABILITY_TANGLED_FEET},
        
        .speciesName = _("Legz"),
        .categoryName = _("Jambes"),
        .height = 11,
        .weight = 500,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_LEGZ,
        .description = COMPOUND_STRING(
            "Legz passe ses journées à courir sans\n"
            "jamais s'épuiser. D'après eux, ils\n"
            "servent le Grand Magnifique, bien\n"
            "qu'aucun texte n'évoque l'existence de\n"
            "cette entité..."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Legz,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 5,
         
        .backPic = gMonBackPic_Legz,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Legz,
        .shinyPalette = gMonShinyPalette_Legz,
        .iconSprite = gMonIcon_Legz,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_STOOPID] =
    {
        .baseHP        = 5,
        .baseAttack    = 255,
        .baseDefense   = 30,
        .baseSpAttack  = 46,
        .baseSpDefense = 200,
        .baseSpeed     = 130,
        .types = MON_TYPES(TYPE_FLYING),
        .catchRate = 60,
        .expYield = 23,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 10,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_ERRATIC,
        
        .abilities = {/*ABILITY_MAIS_PUTAIN,*/ABILITY_RUN_AWAY},
        
        .speciesName = _("STOOPID"),
        .categoryName = _("Fils de Pute"),
        .height = 14,
        .weight = 500,
        //data
        .evYield_HP = 3,
        .evYield_Attack = 3,
        .evYield_SpAttack = 3,
        .evYield_Defense = 3,
        .evYield_SpDefense = 3,
        .evYield_Speed = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_STOOPID,
        .description = COMPOUND_STRING(
            "Cette espèce est vouée a disparaitre, il\n"
            "ne reste plus que des mâles."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_STOOPID,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_STOOPID,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_STOOPID,
        .shinyPalette = gMonShinyPalette_STOOPID,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_OMEGAMMA] =
    {
        .baseHP        = 74,
        .baseAttack    = 60,
        .baseDefense   = 86,
        .baseSpAttack  = 104,
        .baseSpDefense = 118,
        .baseSpeed     = 49,
        .types = MON_TYPES(TYPE_ELECTRIC, TYPE_GHOST),
        .catchRate = 255,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Omegamma"),
        .categoryName = _("Lost Media"),
        .height = 28,
        .weight = 2000,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_POTIPWET] =
    {
        .baseHP        = 76,
        .baseAttack    = 34,
        .baseDefense   = 84,
        .baseSpAttack  = 56,
        .baseSpDefense = 76,
        .baseSpeed     = 12,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 190,
        .expYield = 74,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_PRANKSTER, ABILITY_IMMUNITY, ABILITY_RATTLED},
        
        .speciesName = _("Potipwet"),
        .categoryName = _("Comique"),
        .height = 4,
        .weight = 90,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_POTIPWET,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Potipwet,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 11,
        .enemyMonElevation = 8,

        .backPic = gMonBackPic_Potipwet,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 2,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Potipwet,
        .shinyPalette = gMonShinyPalette_Potipwet,
        .iconSprite = gMonIcon_Potipwet,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 24, SPECIES_FLOPWETWET}),
    },

    [SPECIES_FLOPWETWET] =
    {
        .baseHP        = 94,
        .baseAttack    = 100,
        .baseDefense   = 89,
        .baseSpAttack  = 89,
        .baseSpDefense = 77,
        .baseSpeed     = 34,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 180,
        .expYield = 150,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_PRANKSTER, ABILITY_IMMUNITY, ABILITY_RATTLED},
        
        .speciesName = _("Flopwetwet"),
        .categoryName = _("Clown"),
        .height = 10,
        .weight = 560,
        //data
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FLOPWETWET,
        .description = COMPOUND_STRING(
            "Ce pokémon se croit terriblement drôle,\n"
            "mais il ne semble pas savoir que nous ne\n"
            "comprenons pas sa langue, on ne peut\n"
            "rien entendre d'autre que des pouet\n"
            "pouet..."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Flopwetwet,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Flopwetwet,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Flopwetwet,
        .shinyPalette = gMonShinyPalette_Flopwetwet,
        .iconSprite = gMonIcon_Flopwetwet,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BEUBLOP_CUTE] =
    {
        .baseHP        = 90,
        .baseAttack    = 60,
        .baseDefense   = 90,
        .baseSpAttack  = 75,
        .baseSpDefense = 100,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_WATER, TYPE_FAIRY),
        .catchRate = 80,
        .expYield = 188,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_IMMONDICE*/ABILITY_DAMP},
        
        .speciesName = _("Beublop (Cut"),
        .categoryName = _("Blobfish"),
        .height = 10,
        .weight = 860,
        //data
        .evYield_SpDefense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_PINK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_BEUBLOP_CUTE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Beublop,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 9,
         
        .backPic = gMonBackPic_Beublop,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Beublop,
        .shinyPalette = gMonShinyPalette_Beublop,
        .iconSprite = gMonIcon_Beublop,
        .iconPalIndex = 2,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BEUBLOP_TRUE] =
    {
        .baseHP        = 90,
        .baseAttack    = 118,
        .baseDefense   = 90,
        .baseSpAttack  = 70,
        .baseSpDefense = 65,
        .baseSpeed     = 97,
        .types = MON_TYPES(TYPE_WATER, TYPE_FAIRY),
        .catchRate = 80,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_IMMONDICE*,ABILITY_INTIMIDATE},
        
        .speciesName = _("Beublop (Tru"),
        .categoryName = _("Blobfish"),
        .height = 13,
        .weight = 960,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_COCOQUILLE] =
    {
        .baseHP        = 35,
        .baseAttack    = 76,
        .baseDefense   = 100,
        .baseSpAttack  = 25,
        .baseSpDefense = 44,
        .baseSpeed     = 23,
        .types = MON_TYPES(TYPE_GRASS, TYPE_WATER),
        .catchRate = 205,
        .expYield = 79,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_SHELL_ARMOR, ABILITY_PICKUP, ABILITY_CHLOROPHYLL},
        
        .speciesName = _("Cocoquille"),
        .categoryName = _("Coco Crabe"),
        .height = 3,
        .weight = 20,
        //data
        .evYield_Defense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_COCOQUILLE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_LEAF_STONE, SPECIES_PALMYPINCE}),
    },

    [SPECIES_PALMYPINCE] =
    {
        .baseHP        = 57,
        .baseAttack    = 112,
        .baseDefense   = 122,
        .baseSpAttack  = 45,
        .baseSpDefense = 64,
        .baseSpeed     = 75,
        .types = MON_TYPES(TYPE_GRASS, TYPE_ROCK),
        .catchRate = 90,
        .expYield = 145,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_SHELL_ARMOR, ABILITY_PICKUP, ABILITY_CHLOROPHYLL},
        
        .speciesName = _("Palmypince"),
        .categoryName = _("Coco Pince"),
        .height = 10,
        .weight = 500,
        //data
        .evYield_Defense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_BROWN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PALMYPINCE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_MAYSUGEKI] = 
    {
        .baseHP        = 71,
        .baseAttack    = 121,
        .baseDefense   = 70,
        .baseSpAttack  = 61,
        .baseSpDefense = 71,
        .baseSpeed     = 117,
        .types = MON_TYPES(TYPE_WATER, TYPE_FIGHTING),

        .catchRate = 100,
        .expYield = 143,
        .evYield_Attack = 2,
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .abilities = { ABILITY_RECKLESS, ABILITY_STEELWORKER, ABILITY_SWIFT_SWIM },
        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Maysugeki"),
        .categoryName = _("Dauphin"),
        .height = 20,
        .weight = 2000,

        .description = COMPOUND_STRING(
            "Bien que l'énorme ancre que Maysugeki\n"
            "traîne paraisse très lourde, ces Pokémon\n"
            "sont capables de foncer sur leur\n"
            "adversaire à toute vitesse."),
        
        .cryId = CRY_NONE,
        
         .natDexNum = NATIONAL_DEX_MAYSUGEKI,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Maysugeki,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 2,
        .enemyMonElevation = 1,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Maysugeki,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Maysugeki,
        .shinyPalette = gMonShinyPalette_Maysugeki,
        .iconSprite = gMonIcon_Maysugeki,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_SINJI] =
    {
        .baseHP        = 30,
        .baseAttack    = 60,
        .baseDefense   = 35,
        .baseSpAttack  = 65,
        .baseSpDefense = 40,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_GRASS, TYPE_GROUND),
        .catchRate = 130,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Sinjini"),
        .categoryName = _("Bête"),
        .height = 5,
        .weight = 100,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_SYLVESAGIO] =
    {
        .baseHP        = 83,
        .baseAttack    = 67,
        .baseDefense   = 82,
        .baseSpAttack  = 104,
        .baseSpDefense = 108,
        .baseSpeed     = 56,
        .types = MON_TYPES(TYPE_GRASS, TYPE_GROUND),
        .catchRate = 80,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Sylvesagio"),
        .categoryName = _("Vénérable"),
        .height = 30,
        .weight = 1200,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_MERACHAN] =
    {
        .baseHP        = 50,
        .baseAttack    = 30,
        .baseDefense   = 50,
        .baseSpAttack  = 50,
        .baseSpDefense = 80,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_FIRE),
        .catchRate = 45,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Merachan"),
        .categoryName = _("Combustible"),
        .height = 5,
        .weight = 10,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_MERAGAZ] =
    {
        .baseHP        = 94,
        .baseAttack    = 55,
        .baseDefense   = 60,
        .baseSpAttack  = 100,
        .baseSpDefense = 135,
        .baseSpeed     = 56,
        .types = MON_TYPES(TYPE_FIRE, TYPE_POISON),
        .catchRate = 45,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Meragaz"),
        .categoryName = _("Inhaleur"),
        .height = 20,
        .weight = 20,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_COUTEAU] =
    {
        .baseHP        = 50,
        .baseAttack    = 15,
        .baseDefense   = 60,
        .baseSpAttack  = 65,
        .baseSpDefense = 60,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 45,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Cout'eau"),
        .categoryName = _("Queuelame"),
        .height = 5,
        .weight = 500,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_ESPALAME] =
    {
        .baseHP        = 50,
        .baseAttack    = 115,
        .baseDefense   = 78,
        .baseSpAttack  = 87,
        .baseSpDefense = 40,
        .baseSpeed     = 130,
        .types = MON_TYPES(TYPE_WATER, TYPE_STEEL),
        .catchRate = 45,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_2),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Espalame"),
        .categoryName = _("Pecheur"),
        .height = 20,
        .weight = 3000,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_DAEMONIX] =
    {
        .baseHP        = 65,
        .baseAttack    = 95,
        .baseDefense   = 65,
        .baseSpAttack  = 110,
        .baseSpDefense = 75,
        .baseSpeed     = 95,
        .types = MON_TYPES(TYPE_FAIRY, TYPE_DARK),
        .catchRate = 120,
        .expYield = 111,
        
        .genderRatio = PERCENT_FEMALE(95),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {/*ABILITY_VAMPIRE*/ABILITY_CUTE_CHARM, ABILITY_PRANKSTER, ABILITY_PRANKSTER},
        
        .speciesName = _("Daemonix"),
        .categoryName = _("Demon"),
        .height = 7,
        .weight = 200,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_DAEMONIX,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Daemonix,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Daemonix,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Daemonix,
        .shinyPalette = gMonShinyPalette_Daemonix,
        .iconSprite = gMonIcon_Daemonix,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_MOON_STONE, SPECIES_ACHAETHENA}),
    },

    [SPECIES_ACHAETHENA] =
    {
        .baseHP        = 65,
        .baseAttack    = 119,
        .baseDefense   = 55,
        .baseSpAttack  = 85,
        .baseSpDefense = 66,
        .baseSpeed     = 115,
        .types = MON_TYPES(TYPE_FIGHTING, TYPE_DARK),
        .catchRate = 35,
        .expYield = 152,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {/*ABILITY_VAMPIRE*/ABILITY_CUTE_CHARM, ABILITY_MERCILESS, ABILITY_LEVITATE},
        
        .speciesName = _("Achaethena"),
        .categoryName = _("Succube"),
        .height = 19,
        .weight = 710,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_PINK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ACHAETHENA,
        .description = COMPOUND_STRING(
            "Bien que la légende Raconte que ce\n"
            "Pokémon est une puissante combattante,\n"
            "elles préfèrent jouer des tours\n"
            "inoffensifs aux humains, généralement\n"
            "aux hommes."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Achaethena,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Achaethena,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Achaethena,
        .shinyPalette = gMonShinyPalette_Achaethena,
        .iconSprite = gMonIcon_Achaethena,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BEELZEROS] =
    {
        .baseHP        = 74,
        .baseAttack    = 114,
        .baseDefense   = 95,
        .baseSpAttack  = 53,
        .baseSpDefense = 93,
        .baseSpeed     = 76,
        .types = MON_TYPES(TYPE_FIGHTING, TYPE_DARK),
        .catchRate = 35,
        .expYield = 152,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {/*ABILITY_VAMPIRE*/ABILITY_INSOMNIA, ABILITY_MERCILESS, ABILITY_MOXIE},
        
        .speciesName = _("Beelzeros"),
        .categoryName = _("Incube"),
        .height = 20,
        .weight = 1320,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_PINK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_BEELZEROS,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Beelzeros,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Beelzeros,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Beelzeros,
        .shinyPalette = gMonShinyPalette_Beelzeros,
        .iconSprite = gMonIcon_Achaethena,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PHANTASM] =
    {
        .baseHP        = 128,
        .baseAttack    = 82,
        .baseDefense   = 115,
        .baseSpAttack  = 34,
        .baseSpDefense = 69,
        .baseSpeed     = 71,
        .types = MON_TYPES(TYPE_GHOST, TYPE_DARK),
        .catchRate = 255,
        .expYield = 96,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_STAMINA, ABILITY_INNARDS_OUT, ABILITY_LEVITATE/*ABILITY_LACERATION*/},
        
        .speciesName = _("Phantasm"),
        .categoryName = _("Bizarre"),
        .height = 19,
        .weight = 1100,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PHANTASM,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Phantasm,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Phantasm,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Phantasm,
        .shinyPalette = gMonShinyPalette_Phantasm,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_SHROOMALICE] =
    {
        .baseHP        = 95,
        .baseAttack    = 25,
        .baseDefense   = 75,
        .baseSpAttack  = 125,
        .baseSpDefense = 85,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_GRASS, TYPE_PSYCHIC),
        .catchRate = 35,
        .expYield = 138,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_INTIMIDATE, ABILITY_NONE, ABILITY_INFILTRATOR},
        
        .speciesName = _("Shroomalice"),
        .categoryName = _("Malicieux"),
        .height = 17,
        .weight = 1240,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS),
        .bodyColor = BODY_COLOR_PINK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SHROOMALICE,
        .description = COMPOUND_STRING(
            "Shroomalice est capable de se trouver à\n"
            "plusieurs endroit simultanment, Il\n"
            "utilise ses portails pour se déplacer et\n"
            "pour torturer ses proies."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Shroomalice,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Shroomalice,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Shroomalice,
        .shinyPalette = gMonShinyPalette_Shroomalice,
        .iconSprite = gMonIcon_Shroomalice,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_DENKID] =
    {
        .baseHP        = 30,
        .baseAttack    = 25,
        .baseDefense   = 40,
        .baseSpAttack  = 60,
        .baseSpDefense = 40,
        .baseSpeed     = 120,
        .types = MON_TYPES(TYPE_ELECTRIC),
        .catchRate = 200,
        .expYield = 63,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 10,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_STATIC, ABILITY_FLAME_BODY, ABILITY_ELECTRIC_SURGE},
        
        .speciesName = _("Denkid"),
        .categoryName = _("Elfelectrik"),
        .height = 2,
        .weight = 1,
        //data
        .evYield_Speed= 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_DENKID,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Denkid,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Denkid,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Denkid,
        .shinyPalette = gMonShinyPalette_Denkid,
        .iconSprite = gMonIcon_Denkid,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_DENKIGAN}),
    },

    [SPECIES_DENKIGAN] =
    {
        .baseHP        = 40,
        .baseAttack    = 90,
        .baseDefense   = 60,
        .baseSpAttack  = 90,
        .baseSpDefense = 65,
        .baseSpeed     = 170,
        .types = MON_TYPES(TYPE_ELECTRIC),
        .catchRate = 70,
        .expYield = 53,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 10,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        
        .abilities = {ABILITY_STATIC, ABILITY_FLAME_BODY, ABILITY_ELECTRIC_SURGE},
        
        .speciesName = _("Denkigan"),
        .categoryName = _("Elfelectrik"),
        .height = 14,
        .weight = 1,
        //data
        .evYield_Speed = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_DENKIGAN,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_JAMUSH] =
    {
        .baseHP        = 80,
        .baseAttack    = 43,
        .baseDefense   = 81,
        .baseSpAttack  = 62,
        .baseSpDefense = 53,
        .baseSpeed     = 40,
        .types = MON_TYPES(TYPE_GRASS, TYPE_ELECTRIC),
        .catchRate = 150,
        .expYield = 88,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_EFFECT_SPORE, ABILITY_NONE, ABILITY_VOLT_ABSORB},
        
        .speciesName = _("Jamush"),
        .categoryName = _("Champi"),
        .height = 10,
        .weight = 300,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_JAMUSH,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Jamush,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Jamush,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Jamush,
        .shinyPalette = gMonShinyPalette_Jamush,
        .iconSprite = gMonIcon_Jamush,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_THUNDER_STONE, SPECIES_MYCELLUM}),

    },

    [SPECIES_MYCELLUM] =
    {
        .baseHP        = 115,
        .baseAttack    = 45,
        .baseDefense   = 95,
        .baseSpAttack  = 105,
        .baseSpDefense = 93,
        .baseSpeed     = 57,
        .types = MON_TYPES(TYPE_GRASS, TYPE_ELECTRIC),
        .catchRate = 70,
        .expYield = 147,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_EFFECT_SPORE, ABILITY_LIGHTNING_ROD, ABILITY_TRANSISTOR},
        
        .speciesName = _("Mycellum"),
        .categoryName = _("Réseau"),
        .height = 50,
        .weight = 6000,
        //data
        .evYield_HP = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_FIELD),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MYCELLUM,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Mycellum,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Mycellum,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Mycellum,
        .shinyPalette = gMonShinyPalette_Mycellum,
        .iconSprite = gMonIcon_Mycellum,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BERMUDINE] =
    {
        .baseHP        = 65,
        .baseAttack    = 80,
        .baseDefense   = 75,
        .baseSpAttack  = 115,
        .baseSpDefense = 75,
        .baseSpeed     = 85,
        .types = MON_TYPES(TYPE_WATER, TYPE_POISON),
        .catchRate = 100,
        .expYield = 113,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SUCTION_CUPS, ABILITY_LIQUID_VOICE, ABILITY_ILLUSION},
        
        .speciesName = _("Bermudine"),
        .categoryName = _("Decomposé"),
        .height = 14,
        .weight = 500,
        //data
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_BERMUDINE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Bermudine,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Bermudine,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 2,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Bermudine,
        .shinyPalette = gMonShinyPalette_Bermudine,
        .iconSprite = gMonIcon_Bermudine,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BLOBUSTER] =
    {
        .baseHP        = 110,
        .baseAttack    = 125,
        .baseDefense   = 65,
        .baseSpAttack  = 40,
        .baseSpDefense = 95,
        .baseSpeed     = 35,
        .types = MON_TYPES(TYPE_POISON),
        .catchRate = 60,
        .expYield = 169,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_STICKY_HOLD, ABILITY_GLUTTONY, ABILITY_REGENERATOR},
        
        .speciesName = _("Blobuster"),
        .categoryName = _("Invasif"),
        .height = 22,
        .weight = 1070,
        //data
        .evYield_HP = 2,
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_BLOBUSTER,
        .description = COMPOUND_STRING(
            "Importé accidentellement de Fukyu, ce\n"
            "Pokémon repousse sa tête phallique quand\n"
            "elle est coupée. Les biologistes tentent\n"
            "de l'éliminer, mais chaque partie amputé\n"
            "devient un nouveau Phallion."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Blobuster,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Blobuster,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Blobuster,
        .shinyPalette = gMonShinyPalette_Blobuster,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_SOURCIBOT] =
    {
        .baseHP        = 60,
        .baseAttack    = 70,
        .baseDefense   = 43,
        .baseSpAttack  = 20,
        .baseSpDefense = 11,
        .baseSpeed     = 49,
        .types = MON_TYPES(TYPE_STEEL, TYPE_GROUND),
        .catchRate = 150,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_STURDY, ABILITY_SCREEN_CLEANER, ABILITY_STEELWORKER},
        
        .speciesName = _("Sourcibot"),
        .categoryName = _("Perceur"),
        .height = 6,
        .weight = 300,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_PERCYBORG] =
    {
        .baseHP        = 75,
        .baseAttack    = 122,
        .baseDefense   = 111,
        .baseSpAttack  = 74,
        .baseSpDefense = 66,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_STEEL, TYPE_GROUND),
        .catchRate = 80,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_STURDY, ABILITY_SCREEN_CLEANER, ABILITY_STEELWORKER},
        
        .speciesName = _("Percyborg"),
        .categoryName = _("Foreur"),
        .height = 14,
        .weight = 670,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_WICHU] =
    {
        .baseHP        = 140,
        .baseAttack    = 10,
        .baseDefense   = 55,
        .baseSpAttack  = 65,
        .baseSpDefense = 95,
        .baseSpeed     = 120,
        .types = MON_TYPES(TYPE_FAIRY),
        .catchRate = 100,
        .expYield = 300,
        
        .genderRatio = PERCENT_FEMALE(75),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SERENE_GRACE, ABILITY_SUPER_LUCK, ABILITY_SYNCHRONIZE},
        
        .speciesName = _("Wichu"),
        .categoryName = _("Comète"),
        .height = 4,
        .weight = 800,
        //data
        .evYield_HP = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_YELLOW,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_WICHU,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Wichu,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Wichu,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 3,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Wichu,
        .shinyPalette = gMonShinyPalette_Wichu,
        .iconSprite = gMonIcon_Wichu,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_INCARNAPOT] =
    {
        .baseHP        = 60,
        .baseAttack    = 40,
        .baseDefense   = 60,
        .baseSpAttack  = 45,
        .baseSpDefense = 60,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_PSYCHIC),
        .catchRate = 170,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_MAGIC_BOUNCE, ABILITY_TRACE, ABILITY_PSYCHIC_SURGE},
        
        .speciesName = _("Incarnapot"),
        .categoryName = _("Vase"),
        .height = 6,
        .weight = 150,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_VASAGE] =
    {
        .baseHP        = 90,
        .baseAttack    = 80,
        .baseDefense   = 100,
        .baseSpAttack  = 84,
        .baseSpDefense = 110,
        .baseSpeed     = 43,
        .types = MON_TYPES(TYPE_PSYCHIC),
        .catchRate = 90,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_MAGIC_BOUNCE, ABILITY_TRACE, ABILITY_PSYCHIC_SURGE},
        
        .speciesName = _("Vasage"),
        .categoryName = _("Incarnation"),
        .height = 9,
        .weight = 400,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_FIGGON] =
    {
        .baseHP        = 33,
        .baseAttack    = 40,
        .baseDefense   = 25,
        .baseSpAttack  = 15,
        .baseSpDefense = 42,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_GRASS),
        .catchRate = 255,
        .expYield = 59,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_STRONG_JAW, ABILITY_HARVEST, ABILITY_LEAF_GUARD},
        
        .speciesName = _("Figgon"),
        .categoryName = _("EggPlante"),
        .height = 1,
        .weight = 1,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FIGGON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Figgon,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 7,
         
        .backPic = gMonBackPic_Figgon,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Figgon,
        .shinyPalette = gMonShinyPalette_Figgon,
        .iconSprite = gMonIcon_Figgon,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_SALADRAKE}),
    },

    [SPECIES_SALADRAKE] =
    {
        .baseHP        = 50,
        .baseAttack    = 80,
        .baseDefense   = 80,
        .baseSpAttack  = 20,
        .baseSpDefense = 80,
        .baseSpeed     = 42,
        .types = MON_TYPES(TYPE_GRASS, TYPE_DRAGON),
        .catchRate = 125,
        .expYield = 111,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_STRONG_JAW, ABILITY_HARVEST, ABILITY_LEAF_GUARD},
        
        .speciesName = _("Saladrake"),
        .categoryName = _("Aubergine"),
        .height = 8,
        .weight = 570,
        //data
        .evYield_Attack = 1,
        .evYield_Defense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_PINK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SALADRAKE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Saladrake,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
         
        .backPic = gMonBackPic_Saladrake,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Saladrake,
        .shinyPalette = gMonShinyPalette_Saladrake,
        .iconSprite = gMonIcon_Saladrake,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_LEAF_STONE, SPECIES_AUBERJAW}),
    },

    [SPECIES_AUBERJAW] =
    {
        .baseHP        = 85,
        .baseAttack    = 95,
        .baseDefense   = 130,
        .baseSpAttack  = 60,
        .baseSpDefense = 65,
        .baseSpeed     = 65,
        .types = MON_TYPES(TYPE_GRASS, TYPE_DRAGON),
        .catchRate = 45,
        .expYield = 188,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_STRONG_JAW, ABILITY_HARVEST, ABILITY_LEAF_GUARD},
        
        .speciesName = _("Auberjaw"),
        .categoryName = _("Grobergine"),
        .height = 20,
        .weight = 1000,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_PURPLE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_AUBERJAW,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Auberjaw,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Auberjaw,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Auberjaw,
        .shinyPalette = gMonShinyPalette_Auberjaw,
        .iconSprite = gMonIcon_Auberjaw,
        .iconPalIndex = 2,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_CENDRACINE] =
    {
        .baseHP        = 73,
        .baseAttack    = 115,
        .baseDefense   = 60,
        .baseSpAttack  = 81,
        .baseSpDefense = 50,
        .baseSpeed     = 91,
        .types = MON_TYPES(TYPE_GRASS, TYPE_FIRE),
        .catchRate = 180,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_GRASS),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Cendracine"),
        .categoryName = _("Zalira"),
        .height = 15,
        .weight = 440,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_EMPRISM] =
    {
        .baseHP        = 20,
        .baseAttack    = 33,
        .baseDefense   = 43,
        .baseSpAttack  = 40,
        .baseSpDefense = 50,
        .baseSpeed     = 90,
        .types = MON_TYPES(TYPE_ROCK, TYPE_PSYCHIC),
        .catchRate = 145,
        .expYield = 100,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_FILTER, ABILITY_LEVITATE, ABILITY_COLOR_CHANGE},
        
        .speciesName = _("Emprism"),
        .categoryName = _("Prisme"),
        .height = 1,
        .weight = 1000,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_EMPRISM,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Emprism,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Emprism,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Emprism,
        .shinyPalette = gMonShinyPalette_Emprism,
        .iconSprite = gMonIcon_Emprism,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_SHINY_STONE, SPECIES_PRISMUNTER}),
    },

    [SPECIES_PRISMUNTER] =
    {
        .baseHP        = 65,
        .baseAttack    = 52,
        .baseDefense   = 50,
        .baseSpAttack  = 105,
        .baseSpDefense = 92,
        .baseSpeed     = 141,
        .types = MON_TYPES(TYPE_ROCK, TYPE_PSYCHIC),
        .catchRate = 80,
        .expYield = 136,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_PRISM_ARMOR, ABILITY_LEVITATE, ABILITY_PROTEAN},
        
        .speciesName = _("Prismunter"),
        .categoryName = _("Chasseur"),
        .height = 22,
        .weight = 1350,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PRISMUNTER,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_OCTONIMBUS] =
    {
        .baseHP        = 30,
        .baseAttack    = 36,
        .baseDefense   = 27,
        .baseSpAttack  = 70,
        .baseSpDefense = 60,
        .baseSpeed     = 90,
        .types = MON_TYPES(TYPE_FLYING),
        .catchRate = 155,
        .expYield = 78,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_CLOUD_NINE},
        
        .speciesName = _("Octonimbus"),
        .categoryName = _("Poulpociel"),
        .height = 8,
        .weight = 10,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_OCTONIMBUS,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Octonimbus,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Octonimbus,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Octonimbus,
        .shinyPalette = gMonShinyPalette_Octonimbus,
        .iconSprite = gMonIcon_Octonimbus,
        .iconPalIndex = 2,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_OCTORAGE] =
    {
        .baseHP        = 70,
        .baseAttack    = 52,
        .baseDefense   = 76,
        .baseSpAttack  = 93,
        .baseSpDefense = 98,
        .baseSpeed     = 76,
        .types = MON_TYPES(TYPE_FLYING, TYPE_ELECTRIC),
        .catchRate = 50,
        .expYield = 137,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_DRIZZLE, ABILITY_SNOW_WARNING, ABILITY_CLOUD_NINE},
        
        .speciesName = _("Octorage"),
        .categoryName = _("Meteopoulpe"),
        .height = 4,
        .weight = 50,
        //data
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_OCTORAGE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_LIMACIDE] =
    {
        .baseHP        = 50,
        .baseAttack    = 27,
        .baseDefense   = 43,
        .baseSpAttack  = 80,
        .baseSpDefense = 50,
        .baseSpeed     = 32,
        .types = MON_TYPES(TYPE_POISON),
        .catchRate = 170,
        .expYield = 82,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_POISON_POINT, ABILITY_HYDRATION, ABILITY_GOOEY},
        
        .speciesName = _("Limacide"),
        .categoryName = _("Limace"),
        .height = 3,
        .weight = 20,
        //data
        .evYield_SpAttack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_PURPLE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_LIMACIDE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Limacide,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 6,
         
        .backPic = gMonBackPic_Limacide,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Limacide,
        .shinyPalette = gMonShinyPalette_Limacide,
        .iconSprite = gMonIcon_Limacide,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 42, SPECIES_GLAUGOON}),
    },

    [SPECIES_GLAUGOON] =
    {
        .baseHP        = 85,
        .baseAttack    = 47,
        .baseDefense   = 70,
        .baseSpAttack  = 127,
        .baseSpDefense = 70,
        .baseSpeed     = 91,
        .types = MON_TYPES(TYPE_POISON, TYPE_DRAGON),
        .catchRate = 45,
        .expYield = 143,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_POISON_POINT, ABILITY_HYDRATION, ABILITY_GOOEY},
        
        .speciesName = _("Glaugoon"),
        .categoryName = _("Ange de Mer"),
        .height = 10,
        .weight = 70,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GLAUGOON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Glaugoon,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 2,
         
        .backPic = gMonBackPic_Glaugoon,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Glaugoon,
        .shinyPalette = gMonShinyPalette_Glaugoon,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PHLOTOXICO] =
    {
        .baseHP        = 100,
        .baseAttack    = 40,
        .baseDefense   = 100,
        .baseSpAttack  = 75,
        .baseSpDefense = 110,
        .baseSpeed     = 5,
        .types = MON_TYPES(TYPE_POISON, TYPE_WATER),
        .catchRate = 50,
        .expYield = 200,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .abilities = {ABILITY_WATER_ABSORB, ABILITY_POISON_POINT, ABILITY_WATER_BUBBLE},
        
        .speciesName = _("Phlotoxico"),
        .categoryName = _("Physalie"),
        .height = 9,
        .weight = 50,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PHLOTOXICO,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Phlotoxico,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Phlotoxico,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 2,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Phlotoxico,
        .shinyPalette = gMonShinyPalette_Phlotoxico,
        .iconSprite = gMonIcon_Phlotoxico,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_WUFUR] =
    {
        .baseHP        = 50,
        .baseAttack    = 62,
        .baseDefense   = 50,
        .baseSpAttack  = 40,
        .baseSpDefense = 50,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_FIGHTING),
        .catchRate = 255,
        .expYield = 84,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_KEEN_EYE, ABILITY_RIVALRY, ABILITY_HUSTLE},
        
        .speciesName = _("Wufur"),
        .categoryName = _("Compagnon"),
        .height = 5,
        .weight = 90,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_WUFUR,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Wufur,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Wufur,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Wufur,
        .shinyPalette = gMonShinyPalette_Wufur,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 0, SPECIES_FLUFURRY, CONDITIONS({IF_MIN_FRIENDSHIP, FRIENDSHIP_EVO_THRESHOLD})}),
    },

    [SPECIES_FLUFURRY] =
    {
        .baseHP        = 82,
        .baseAttack    = 85,
        .baseDefense   = 80,
        .baseSpAttack  = 69,
        .baseSpDefense = 71,
        .baseSpeed     = 94,
        .types = MON_TYPES(TYPE_FIGHTING, TYPE_FAIRY),
        .catchRate = 100,
        .expYield = 139,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_KEEN_EYE, ABILITY_RIVALRY, ABILITY_HUSTLE},
        
        .speciesName = _("Flufurry"),
        .categoryName = _("Loup Marcial"),
        .height = 15,
        .weight = 720,
        //data
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_BLUE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FLUFURRY,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Nunchakos,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Nunchakos,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Nunchakos,
        .shinyPalette = gMonShinyPalette_Nunchakos,
        .iconSprite = gMonIcon_Nunchakos,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_POLIPOUPON] =
    {
        .baseHP        = 80,
        .baseAttack    = 5,
        .baseDefense   = 30,
        .baseSpAttack  = 50,
        .baseSpDefense = 30,
        .baseSpeed     = 90,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 235,
        .expYield = 36,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_CUTE_CHARM, ABILITY_STATIC, ABILITY_WATER_VEIL},
        
        .speciesName = _("Polipoupon"),
        .categoryName = _("Polype"),
        .height = 1,
        .weight = 1,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_POLIPOUPON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 35, SPECIES_MEDERIVE, CONDITIONS({IF_ATK_LT_DEF})},
                                {EVO_LEVEL, 35, SPECIES_ARMEDUSE, CONDITIONS({IF_ATK_GT_DEF})}),
    },

    [SPECIES_ARMEDUSE] =
    {
        .baseHP        = 71,
        .baseAttack    = 100,
        .baseDefense   = 70,
        .baseSpAttack  = 95,
        .baseSpDefense = 60,
        .baseSpeed     = 94,
        .types = MON_TYPES(TYPE_WATER, TYPE_FIGHTING),
        .catchRate = 127,
        .expYield = 146,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_CUTE_CHARM, ABILITY_STATIC, /*ABILITY_MUSCLE_MEMORY*/},
        
        .speciesName = _("Arméduse"),
        .categoryName = _("Méduse Basto"),
        .height = 9,
        .weight = 150,
        //data
        .evYield_Speed = 1,
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ARMEDUSE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_MEDERIVE] =
    {
        .baseHP        = 86,
        .baseAttack    = 32,
        .baseDefense   = 64,
        .baseSpAttack  = 117,
        .baseSpDefense = 80,
        .baseSpeed     = 121,
        .types = MON_TYPES(TYPE_WATER, TYPE_GHOST),
        .catchRate = 75,
        .expYield = 194,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_WATER_VEIL, ABILITY_STATIC, /*ABILITY_ABYSSES*/},
        
        .speciesName = _("Medérive"),
        .categoryName = _("Méduse Voile"),
        .height = 150,
        .weight = 1340,
        //data
        .evYield_HP = 1,
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MEDERIVE,
        .description = COMPOUND_STRING(
            "Les Médérives sont dépourvues\n"
            "d'émotions, mais protégeront leur\n"
            "dresseur à tout prix. Leurs œufs,\n"
            "flottant mystérieusement dans les\n"
            "abysses, ressemblent à des roses noires."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Mederive,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Mederive,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Mederive,
        .shinyPalette = gMonShinyPalette_Mederive,
        .iconSprite = gMonIcon_Mederive,
        .iconPalIndex = 2,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GOUPIPOU] =
    {
        .baseHP        = 44,
        .baseAttack    = 58,
        .baseDefense   = 44,
        .baseSpAttack  = 58,
        .baseSpDefense = 44,
        .baseSpeed     = 66,
        .types = MON_TYPES(TYPE_FIRE, TYPE_FAIRY),
        .catchRate = 75,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Goupipou"),
        .categoryName = _("PtiRenard"),
        .height = 6,
        .weight = 70,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_MAQUILLARD] =
    {
        .baseHP        = 64,
        .baseAttack    = 78,
        .baseDefense   = 52,
        .baseSpAttack  = 78,
        .baseSpDefense = 52,
        .baseSpeed     = 81,
        .types = MON_TYPES(TYPE_FIRE, TYPE_FAIRY),
        .catchRate = 75,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Maquillard"),
        .categoryName = _("Renard"),
        .height = 11,
        .weight = 350,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_HINOKAMI] =
    {
        .baseHP        = 76,
        .baseAttack    = 104,
        .baseDefense   = 71,
        .baseSpAttack  = 105,
        .baseSpDefense = 71,
        .baseSpeed     = 108,
        .types = MON_TYPES(TYPE_FIRE, TYPE_FAIRY),
        .catchRate = 75,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_HUMAN_LIKE),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Hinokami"),
        .categoryName = _("Flaméité"),
        .height = 19,
        .weight = 800,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_MOUCHIPS] = 
    {
        .baseHP        = 50,
        .baseAttack    = 25,
        .baseDefense   = 50,
        .baseSpAttack  = 65,
        .baseSpDefense = 50,
        .baseSpeed     = 45,
        .types = MON_TYPES(TYPE_BUG, TYPE_GROUND),

        .catchRate = 180,
        .expYield = 63,
        .evYield_SpAttack = 1,
        .genderRatio = PERCENT_FEMALE(10),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .abilities = { ABILITY_STALL, ABILITY_NONE, ABILITY_GRASS_PELT },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Mouchips"),
        .categoryName = _("Mouchenille"),
        .height = 1,
        .weight = 30,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_LEVEL, 0, SPECIES_GIGANILLE, CONDITIONS({IF_MIN_FRIENDSHIP, FRIENDSHIP_EVO_THRESHOLD }, {IF_GENDER, MON_MALE})}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MOUCHIPS,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Mouchips,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 7,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Mouchips,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Mouchips,
        .shinyPalette = gMonShinyPalette_Mouchips,
        .iconSprite = gMonIcon_Mouchips,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GIGANILLE] = 
    {
        .baseHP        = 125,
        .baseAttack    = 50,
        .baseDefense   = 80,
        .baseSpAttack  = 75,
        .baseSpDefense = 100,
        .baseSpeed     = 5,
        .types = MON_TYPES(TYPE_BUG, TYPE_GROUND),

        .catchRate = 255,
        .expYield = 96,
        .evYield_HP = 3,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .abilities = { ABILITY_STALL, ABILITY_NONE, ABILITY_GRASS_PELT },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Giganille"),
        .categoryName = _("Mouchenille"),
        .height = 20,
        .weight = 1220,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GIGANILLE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Giganille,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 3,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Giganille,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Giganille,
        .shinyPalette = gMonShinyPalette_Giganille,
        .iconSprite = gMonIcon_Giganille,
        .iconPalIndex = 1,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_PROBELLE] = 
    {
        .baseHP        = 50,
        .baseAttack    = 80,
        .baseDefense   = 44,
        .baseSpAttack  = 125,
        .baseSpDefense = 44,
        .baseSpeed     = 142,
        .types = MON_TYPES(TYPE_BUG, TYPE_FLYING),

        .catchRate = 80,
        .expYield = 110,
        .evYield_SpAttack = 3,
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .abilities = { ABILITY_SPEED_BOOST, ABILITY_NONE, ABILITY_GRASS_PELT },
        .bodyColor = BODY_COLOR_PINK,
        .speciesName = _("Probelle"),
        .categoryName = _("Mouchette"),
        .height = 9,
        .weight = 80,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PROBELLE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Probelle,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 0,
        .enemyMonElevation = 3,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Probelle,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Probelle,
        .shinyPalette = gMonShinyPalette_Probelle,
        .iconSprite = gMonIcon_Probelle,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_POME] =
    {
        .baseHP        = 40,
        .baseAttack    = 40,
        .baseDefense   = 40,
        .baseSpAttack  = 40,
        .baseSpDefense = 40,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FLYING),
        .catchRate = 220,
        .expYield = 101,
        
        .genderRatio = PERCENT_FEMALE(90),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_TOUGH_CLAWS, ABILITY_INNER_FOCUS, ABILITY_GALE_WINGS},
        
        .speciesName = _("Pome"),
        .categoryName = _("Hou Hou"),
        .height = 1,
        .weight = 1,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_POME,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Pome,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Pome,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Pome,
        .shinyPalette = gMonShinyPalette_Pome,
        .iconSprite = gMonIcon_Pome,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 37, SPECIES_POMDARPI}),
    },

    [SPECIES_POMDARPI] =
    {
        .baseHP        = 65,
        .baseAttack    = 110,
        .baseDefense   = 65,
        .baseSpAttack  = 110,
        .baseSpDefense = 65,
        .baseSpeed     = 120,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FLYING),
        .catchRate = 35,
        .expYield = 134,
        
        .genderRatio = PERCENT_FEMALE(90),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_TOUGH_CLAWS, ABILITY_INNER_FOCUS, ABILITY_GALE_WINGS},
        
        .speciesName = _("Pomdarpi"),
        .categoryName = _("Immitation"),
        .height = 30,
        .weight = 1560,
        //data
        .evYield_Speed = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_RED,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_POMDARPI,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Pomdarpi,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 3,
         
        .backPic = gMonBackPic_Pomdarpi,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Pomdarpi,
        .shinyPalette = gMonShinyPalette_Pomdarpi,
        .iconSprite = gMonIcon_Pomdarpi,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_KEROCORN] =
    {
        .baseHP        = 45,
        .baseAttack    = 20,
        .baseDefense   = 30,
        .baseSpAttack  = 45,
        .baseSpDefense = 40,
        .baseSpeed     = 63,
        .types = MON_TYPES(TYPE_GRASS, TYPE_WATER),
        .catchRate = 255,
        .expYield = 60,
        
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_LEAF_GUARD, ABILITY_CHEEK_POUCH, ABILITY_DRIZZLE},
        
        .speciesName = _("Kerocorn"),
        .categoryName = _("Glannouille"),
        .height = 2,
        .weight = 2,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_WATER_1),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_KEROCORN,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Kerocorn,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 9,
         
        .backPic = gMonBackPic_Kerocorn,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Kerocorn,
        .shinyPalette = gMonShinyPalette_Kerocorn,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_CROACORN}),
    },

    [SPECIES_CROACORN] =
    {
        .baseHP        = 51,
        .baseAttack    = 35,
        .baseDefense   = 55,
        .baseSpAttack  = 60,
        .baseSpDefense = 70,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_GRASS, TYPE_WATER),
        .catchRate = 127,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_LEAF_GUARD, ABILITY_CHEEK_POUCH, ABILITY_DRIZZLE},
        
        .speciesName = _("Croacorn"),
        .categoryName = _("Glannouille"),
        .height = 8,
        .weight = 80,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_WATER_1),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_CHORACORN] =
    {
        .baseHP        = 105,
        .baseAttack    = 65,
        .baseDefense   = 85,
        .baseSpAttack  = 95,
        .baseSpDefense = 70,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_GRASS, TYPE_WATER),
        .catchRate = 80,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_LEAF_GUARD, ABILITY_CHEEK_POUCH, ABILITY_DRIZZLE},
        
        .speciesName = _("Choracorn"),
        .categoryName = _("Glannouille"),
        .height = 20,
        .weight = 2500,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_WATER_1),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_CHIMESPRIT] =
    {
        .baseHP        = 55,
        .baseAttack    = 55,
        .baseDefense   = 70,
        .baseSpAttack  = 125,
        .baseSpDefense = 85,
        .baseSpeed     = 97,
        .types = MON_TYPES(TYPE_FAIRY),
        .catchRate = 50,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Zipzapzop"),
        .categoryName = _("Créature"),
        .height = 16,
        .weight = 1500,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_CONGENILLE] = 
    {
        .baseHP        = 40,
        .baseAttack    = 15,
        .baseDefense   = 50,
        .baseSpAttack  = 43,
        .baseSpDefense = 33,
        .baseSpeed     = 19,
        .types = MON_TYPES(TYPE_BUG, TYPE_ICE),

        .catchRate = 255,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Congenille"),
        .categoryName = _("Tête Froide"),
        .height = 6,
        .weight = 150,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_CHILLOPEDE] =
    {
        .baseHP        = 78,
        .baseAttack    = 100,
        .baseDefense   = 79,
        .baseSpAttack  = 53,
        .baseSpDefense = 70,
        .baseSpeed     = 105,
        .types = MON_TYPES(TYPE_BUG, TYPE_ICE),
        .catchRate = 80,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Chillopede"),
        .categoryName = _("Piégivré"),
        .height = 18,
        .weight = 980,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_INVOCAMON] = 
    {
        .baseHP        = 80,
        .baseAttack    = 115,
        .baseDefense   = 75,
        .baseSpAttack  = 95,
        .baseSpDefense = 75,
        .baseSpeed     = 115,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_FLYING),

        .catchRate = 15,
        .expYield = 166,
        .evYield_SpAttack = 1,
        .evYield_Speed = 2,
        .genderRatio = PERCENT_FEMALE(75),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON, EGG_GROUP_MONSTER),
        .abilities = { ABILITY_PRESSURE, ABILITY_NONE, ABILITY_NO_GUARD },
        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Invocamon"),
        .categoryName = _("Incovation"),
        .height = 25,
        .weight = 1500,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_INVOCAMON,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Invocamon,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 0,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Invocamon,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Invocamon,
        .shinyPalette = gMonShinyPalette_Invocamon,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_SHERURAN] =
    {
        .baseHP        = 68,
        .baseAttack    = 51,
        .baseDefense   = 76,
        .baseSpAttack  = 45,
        .baseSpDefense = 30,
        .baseSpeed     = 41,
        .types = MON_TYPES(TYPE_STEEL, TYPE_POISON),
        .catchRate = 255,
        .expYield = 99,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_POWER_OF_ALCHEMY, ABILITY_STICKY_HOLD, ABILITY_CORROSION},
        
        .speciesName = _("Sheruran"),
        .categoryName = _("Nucléaire"),
        .height = 3,
        .weight = 20,
        //data
        .evYield_Defense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SHERURAN,
        .description = COMPOUND_STRING(
            "Leur présence dans un lieu indique un\n"
            "taux de radiation anormalement élevé.\n"
            "Ils se nourrissent de débris radioactifs\n"
            "et de produits chimiques."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Sheruran,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 13,
         
        .backPic = gMonBackPic_Sheruran,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sheruran,
        .shinyPalette = gMonShinyPalette_Sheruran,
        .iconSprite = gMonIcon_Sheruran,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 40, SPECIES_SHERUCROC}),
    },

    [SPECIES_SHERUCROC] =
    {
        .baseHP        = 64,
        .baseAttack    = 115,
        .baseDefense   = 125,
        .baseSpAttack  = 70,
        .baseSpDefense = 80,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_STEEL, TYPE_POISON),
        .catchRate = 80,
        .expYield = 162,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_POWER_OF_ALCHEMY, ABILITY_STICKY_HOLD, ABILITY_CORROSION},
        
        .speciesName = _("Sherucroc"),
        .categoryName = _("Mutant"),
        .height = 16,
        .weight = 1770,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_WATER_3),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SHERUCROC,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Sherucroc,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Sherucroc,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sherucroc,
        .shinyPalette = gMonShinyPalette_Sherucroc,
        .iconSprite = gMonIcon_Sherucroc,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GOTINALVE] =
    {
        .baseHP        = 130,
        .baseAttack    = 60,
        .baseDefense   = 60,
        .baseSpAttack  = 84,
        .baseSpDefense = 70,
        .baseSpeed     = 88,
        .types = MON_TYPES(TYPE_GHOST, TYPE_NORMAL),
        .catchRate = 100,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_HOSPITALITY, ABILITY_HEALING_SHIFT},
        
        .speciesName = _("Gotinalve"),
        .categoryName = _("Soigneur"),
        .height = 4,
        .weight = 20,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_SYNAPTI] =
    {
        .baseHP        = 42,
        .baseAttack    = 5,
        .baseDefense   = 10,
        .baseSpAttack  = 110,
        .baseSpDefense = 80,
        .baseSpeed     = 48,
        .types = MON_TYPES(TYPE_PSYCHIC),
        .catchRate = 145,
        .expYield = 71,
        
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_COMPETITIVE, ABILITY_NONE, ABILITY_ANALYTIC},
        
        .speciesName = _("Synapti"),
        .categoryName = _("Nerveux"),
        .height = 18,
        .weight = 150,
        //data
        .evYield_SpAttack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_SYNAPTI,
        .description = COMPOUND_STRING(
            "Muni d'un QI de 5000, il prend souvent\n"
            "le contrôle des Pokémon qu'il croise en\n"
            "remplaçant leur système nerveux pour\n"
            "chercher de la nourriture avec sa\n"
            "nouvelle enveloppe charnelle."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Synapti,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 3,
         
        .backPic = gMonBackPic_Synapti,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Synapti,
        .shinyPalette = gMonShinyPalette_Synapti,
        .iconSprite = gMonIcon_Synapti,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 48, SPECIES_GLACYNAPSE}),
    },

    [SPECIES_GLACYNAPSE] =
    {
        .baseHP        = 74,
        .baseAttack    = 115,
        .baseDefense   = 48,
        .baseSpAttack  = 110,
        .baseSpDefense = 60,
        .baseSpeed     = 105,
        .types = MON_TYPES(TYPE_ICE, TYPE_PSYCHIC),
        .catchRate = 70,
        .expYield = 136,
        
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_RECKLESS, ABILITY_ICE_BODY, ABILITY_NEUROFORCE},
        
        .speciesName = _("Glacynapse"),
        .categoryName = _("Cerebral"),
        .height = 18,
        .weight = 900,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GLACYNAPSE,
        .description = COMPOUND_STRING(
            "Véritable idiot en temps normal,\n"
            "Glacynapse se transforme en une sorte de\n"
            "genie du combat lorsqu'il faut faire\n"
            "face à de puissants adversaires."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Glacynapse,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Glacynapse,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Glacynapse,
        .shinyPalette = gMonShinyPalette_Glacynapse,
        .iconSprite = gMonIcon_Glacynapse,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_TERMALIN] =
    {
        .baseHP        = 50,
        .baseAttack    = 45,
        .baseDefense   = 55,
        .baseSpAttack  = 70,
        .baseSpDefense = 55,
        .baseSpeed     = 50,
        .types = MON_TYPES(TYPE_FIGHTING),
        .catchRate = 170,
        .expYield = 99,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_WHITE_SMOKE, ABILITY_FLAME_BODY, ABILITY_RIVALRY},
        
        .speciesName = _("Termalin"),
        .categoryName = _("BainMacaque"),
        .height = 10,
        .weight = 150,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TERMALIN,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL_MALE, 46, SPECIES_TERMITORIAL},
                                {EVO_LEVEL_FEMALE, 46, SPECIES_TERBABAIN}),
    },

    [SPECIES_TERMITORIAL] =
    {
        .baseHP        = 105,
        .baseAttack    = 96,
        .baseDefense   = 61,
        .baseSpAttack  = 134,
        .baseSpDefense = 45,
        .baseSpeed     = 54,
        .types = MON_TYPES(TYPE_FIGHTING),
        .catchRate = 50,
        .expYield = 175,
        
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_WHITE_SMOKE, ABILITY_FLAME_BODY, ABILITY_RIVALRY},
        
        .speciesName = _("Termitorial"),
        .categoryName = _("BainMacaque"),
        .height = 20,
        .weight = 1200,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TERMITORIAL,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_TERBABAIN] =
    {
        .baseHP        = 75,
        .baseAttack    = 85,
        .baseDefense   = 95,
        .baseSpAttack  = 80,
        .baseSpDefense = 74,
        .baseSpeed     = 86,
        .types = MON_TYPES(TYPE_FIGHTING),
        .catchRate = 100,
        .expYield = 202,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_WHITE_SMOKE, ABILITY_FLAME_BODY, ABILITY_PARENTAL_BOND},
        
        .speciesName = _("Terbabain"),
        .categoryName = _("BainMacaque"),
        .height = 13,
        .weight = 600,
        //data
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TERBABAIN,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_FOURUGLA] = 
    {
        .baseHP        = 50,
        .baseAttack    = 70,
        .baseDefense   = 70,
        .baseSpAttack  = 10,
        .baseSpDefense = 70,
        .baseSpeed     = 35,
        .types = MON_TYPES(TYPE_ICE, TYPE_NORMAL),

        .catchRate = 170,
        .expYield = 72,
        .evYield_SpDefense = 1,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_MONSTER),
        .abilities = { /*ABILITY_SIMPLETON,*/ ABILITY_SIMPLE, ABILITY_UNAWARE },
        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Fourugla"),
        .categoryName = _("Peluche"),
        .height = 8,
        .weight = 50,

        .description = COMPOUND_STRING(
            "Plusieurs groupes d'activistes incitent\n"
            "à capturer massivement les Fourugla.\n"
            "Dans la nature, leur stupidité\n"
            "légendaire les condamne bien souvent à\n"
            "une mort rapide et absurde."),

        .evolutions = EVOLUTION({EVO_LEVEL, 45, SPECIES_YETIDIOT}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_FOURUGLA,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Fourugla,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 7,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Fourugla,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Fourugla,
        .shinyPalette = gMonShinyPalette_Fourugla,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_YETIDIOT] = 
    {
        .baseHP        = 70,
        .baseAttack    = 130,
        .baseDefense   = 120,
        .baseSpAttack  = 30,
        .baseSpDefense = 120,
        .baseSpeed     = 40,
        .types = MON_TYPES(TYPE_ICE, TYPE_NORMAL),

        .catchRate = 100,
        .expYield = 100,
        .evYield_Attack = 3,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_MONSTER),
        .abilities = { /*ABILITY_NONE,*/ ABILITY_SIMPLE, ABILITY_UNAWARE },
        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Yétidiot"),
        .categoryName = _("Idiot"),
        .height = 30,
        .weight = 3100,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_YETIDIOT,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Yetidiot,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 0,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Yetidiot,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Yetidiot,
        .shinyPalette = gMonShinyPalette_Yetidiot,
        .iconSprite = gMonIcon_Yetidiot,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_ARCTITANE] =
    {
        .baseHP        = 91,
        .baseAttack    = 82,
        .baseDefense   = 192,
        .baseSpAttack  = 55,
        .baseSpDefense = 75,
        .baseSpeed     = 20,
        .types = MON_TYPES(TYPE_ICE, TYPE_STEEL),
        .catchRate = 100,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_ICE_BODY, ABILITY_CONTRARY, ABILITY_ICE_SCALES},
        
        .speciesName = _("Arctitane"),
        .categoryName = _("Bycéphale"),
        .height = 14,
        .weight = 4000,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_DRACOTON] =
    {
        .baseHP        = 60,
        .baseAttack    = 60,
        .baseDefense   = 70,
        .baseSpAttack  = 40,
        .baseSpDefense = 30,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_ICE, TYPE_DRAGON),
        .catchRate = 125,
        .expYield = 60,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_BULLETPROOF, ABILITY_FLUFFY, ABILITY_SKILL_LINK},
        
        .speciesName = _("Dracoton"),
        .categoryName = _("Moumoute"),
        .height = 8,
        .weight = 200,
        //data
        .evYield_Defense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_DRACOTON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Dracoton,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Dracoton,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Dracoton,
        .shinyPalette = gMonShinyPalette_Dracoton,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 44, SPECIES_TUNDRAGON}),
    },

    [SPECIES_TUNDRAGON] =
    {
        .baseHP        = 75,
        .baseAttack    = 94,
        .baseDefense   = 64,
        .baseSpAttack  = 50,
        .baseSpDefense = 117,
        .baseSpeed     = 106,
        .types = MON_TYPES(TYPE_ICE, TYPE_DRAGON),
        .catchRate = 80,
        .expYield = 133,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_BULLETPROOF, ABILITY_FLUFFY, ABILITY_SKILL_LINK},
        
        .speciesName = _("Tundragon"),
        .categoryName = _("Dragon Laine"),
        .height = 12,
        .weight = 600,
        //data
        .evYield_SpDefense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_TUNDRAGON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Tundragon,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
         
        .backPic = gMonBackPic_Tundragon,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Tundragon,
        .shinyPalette = gMonShinyPalette_Tundragon,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_BLASTAILES] = 
    {
        .baseHP        = 75,
        .baseAttack    = 80,
        .baseDefense   = 81,
        .baseSpAttack  = 118,
        .baseSpDefense = 98,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_FLYING, TYPE_STEEL),

        .catchRate = 50,
        .expYield = 145,
        .evYield_SpAttack = 3,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FLYING, EGG_GROUP_MINERAL),
        .abilities = { ABILITY_HEATPROOF, ABILITY_MOTOR_DRIVE, ABILITY_SPEED_BOOST },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Blastailes"),
        .categoryName = _("Modèle 340"),
        .height = 15,
        .weight = 3000,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_BLASTAILES,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Blastailes,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 6,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Blastailes,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Blastailes,
        .shinyPalette = gMonShinyPalette_Blastailes,
        .iconSprite = gMonIcon_Blastailes,
        .iconPalIndex = 0,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,

    },

    [SPECIES_WAKYWACOUP] =
    {
        .baseHP        = 58,
        .baseAttack    = 90,
        .baseDefense   = 65,
        .baseSpAttack  = 101,
        .baseSpDefense = 70,
        .baseSpeed     = 79,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FIGHTING),
        .catchRate = 125,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Wakywacoup"),
        .categoryName = _("Réveil"),
        .height = 6,
        .weight = 150,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_METALICA] =
    {
        .baseHP        = 55,
        .baseAttack    = 112,
        .baseDefense   = 130,
        .baseSpAttack  = 60,
        .baseSpDefense = 90,
        .baseSpeed     = 40,
        .types = MON_TYPES(TYPE_STEEL, TYPE_FIGHTING),
        .catchRate = 30,
        .expYield = 172,
        
        .genderRatio = PERCENT_FEMALE(100),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_IRON_FIST, ABILITY_HEATPROOF/*_NEUTRAL*/, ABILITY_DEFIANT},
        
        .speciesName = _("Metalica"),
        .categoryName = _("Discipline"),
        .height = 16,
        .weight = 3000,
        //data
        .evYield_Defense = 2,
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_METALICA,
        .description = COMPOUND_STRING(
            "Malgré son regard vide qui semble dédié\n"
            "au combat, Metalica aime passer du temps\n"
            "à apprendre aux jeunes enfants à se\n"
            "défendre. Elle est aussi un adversaire\n"
            "de choix pour s'entrainer."),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Metalica,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Metalica,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Metalica,
        .shinyPalette = gMonShinyPalette_Metalica,
        .iconSprite = gMonIcon_Metalica,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_POPCORNE] =
    {
        .baseHP        = 20,
        .baseAttack    = 30,
        .baseDefense   = 10,
        .baseSpAttack  = 20,
        .baseSpDefense = 20,
        .baseSpeed     = 100,
        .types = MON_TYPES(TYPE_PSYCHIC),
        .catchRate = 180,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_LEVITATE, ABILITY_NONE, ABILITY_CHILLING_NEIGH},
        
        .speciesName = _("Popcorne"),
        .categoryName = _("Poulin"),
        .height = 2,
        .weight = 110,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_EQUESTRIA] =
    {
        .baseHP        = 60,
        .baseAttack    = 50,
        .baseDefense   = 60,
        .baseSpAttack  = 88,
        .baseSpDefense = 48,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_FLYING, TYPE_PSYCHIC),
        .catchRate = 100,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_GALLOPAGE, ABILITY_SYNCHRONIZE, ABILITY_CHILLING_NEIGH},
        
        .speciesName = _("Equestria"),
        .categoryName = _("Étalon"),
        .height = 15,
        .weight = 1000,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_PEGAZUR] =
    {
        .baseHP        = 70,
        .baseAttack    = 100,
        .baseDefense   = 80,
        .baseSpAttack  = 70,
        .baseSpDefense = 60,
        .baseSpeed     = 130,
        .types = MON_TYPES(TYPE_FLYING, TYPE_PSYCHIC),
        .catchRate = 65,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_GALLOPAGE, ABILITY_SYNCHRONIZE, ABILITY_CHILLING_NEIGH},
        
        .speciesName = _("Pégazur"),
        .categoryName = _("Pégase"),
        .height = 22,
        .weight = 3000,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD, EGG_GROUP_FLYING),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_PUTRAVEN] =
    {
        .baseHP        = 57,
        .baseAttack    = 57,
        .baseDefense   = 65,
        .baseSpAttack  = 36,
        .baseSpDefense = 75,
        .baseSpeed     = 73,
        .types = MON_TYPES(TYPE_FLYING, TYPE_POISON),
        .catchRate = 150,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_INNER_FOCUS, ABILITY_SOLID_ROCK, ABILITY_TELEPATHY},
        
        .speciesName = _("Putraven"),
        .categoryName = _("Châtiment"),
        .height = 8,
        .weight = 115,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            "Fréquents à l'ouest de Joviah, ces amas\n"
            "de chairs rampants sont les vestiges\n"
            "d\'une ancienne maladie ayant ravagé la\n"
            "région après le départ de sa divinité"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_NECROVORIS] =
    {
        .baseHP        = 76,
        .baseAttack    = 101,
        .baseDefense   = 65,
        .baseSpAttack  = 76,
        .baseSpDefense = 116,
        .baseSpeed     = 105,
        .types = MON_TYPES(TYPE_FLYING, TYPE_POISON),
        .catchRate = 30,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_INNER_FOCUS, ABILITY_SOLID_ROCK, ABILITY_TELEPATHY},
        
        .speciesName = _("Necrovoris"),
        .categoryName = _("Putrefaction"),
        .height = 18,
        .weight = 980,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            "Extrêmement dangereux, Necrovoris se bat\n"
            "souvent avec ses semblables pour les\n"
            "dépouilles de Pokémon morts. Il transmet\n"
            "des maladies hautement mortelles"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_ROCHIERE] = 
    {
        .baseHP        = 72,
        .baseAttack    = 60,
        .baseDefense   = 95,
        .baseSpAttack  = 88,
        .baseSpDefense = 95,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_FAIRY, TYPE_ROCK),

        .catchRate = 90,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_WHITE_SMOKE, ABILITY_NONE, ABILITY_MISTY_SURGE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Rochière"),
        .categoryName = _("ElfePoussier"),
        .height = 7,
        .weight = 60,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_OSTENSSY] =
    {
        .baseHP        = 40,
        .baseAttack    = 30,
        .baseDefense   = 90,
        .baseSpAttack  = 25,
        .baseSpDefense = 90,
        .baseSpeed     = 10,
        .types = MON_TYPES(TYPE_GHOST, TYPE_ROCK),
        .catchRate = 155,
        .expYield = 68,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_FRAGMENTATION,*/ ABILITY_CURSED_BODY, ABILITY_SOLID_ROCK},
        
        .speciesName = _("Ostenssy"),
        .categoryName = _("Crâne"),
        .height = 6,
        .weight = 740,
        //data
        .evYield_Defense = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_OSTENSSY,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Ostenssy,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 4,
         
        .backPic = gMonBackPic_Ostenssy,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 9,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Ostenssy,
        .shinyPalette = gMonShinyPalette_Ostenssy,
        .iconSprite = gMonIcon_Ostenssy,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 29, SPECIES_RANCOSSOR}),
    },

    [SPECIES_RANCOSSOR] =
    {
        .baseHP        = 77,
        .baseAttack    = 92,
        .baseDefense   = 90,
        .baseSpAttack  = 55,
        .baseSpDefense = 45,
        .baseSpeed     = 67,
        .types = MON_TYPES(TYPE_GHOST, TYPE_ROCK),
        .catchRate = 80,
        .expYield = 132,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_FRAGMENTATION,*/ ABILITY_CURSED_BODY, ABILITY_SOLID_ROCK},
        
        .speciesName = _("Rancossor"),
        .categoryName = _("Rancoeur"),
        .height = 12,
        .weight = 1270,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_RANCOSSOR,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Rancossor,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Rancossor,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Rancossor,
        .shinyPalette = gMonShinyPalette_Rancossor,
        .iconSprite = gMonIcon_Rancossor,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 43, SPECIES_MOSSEMEROS}),
    },

    [SPECIES_MOSSEMEROS] =
    {
        .baseHP        = 101,
        .baseAttack    = 135,
        .baseDefense   = 136,
        .baseSpAttack  = 64,
        .baseSpDefense = 55,
        .baseSpeed     = 45,
        .types = MON_TYPES(TYPE_GHOST, TYPE_ROCK),
        .catchRate = 50,
        .expYield = 156,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {/*ABILITY_FRAGMENTATION,*/ ABILITY_CURSED_BODY, ABILITY_SOLID_ROCK},
        
        .speciesName = _("Mossemeros"),
        .categoryName = _("Familier"),
        .height = 13,
        .weight = 2310,
        //data
        .evYield_Defense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL, EGG_GROUP_AMORPHOUS),
        .bodyColor = BODY_COLOR_WHITE,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MOSSEMEROS,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Mossemeros,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Mossemeros,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Mossemeros,
        .shinyPalette = gMonShinyPalette_Mossemeros,
        .iconSprite = gMonIcon_Mossemeros,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_VEUVOILE] =
    {
        .baseHP        = 88,
        .baseAttack    = 71,
        .baseDefense   = 104,
        .baseSpAttack  = 69,
        .baseSpDefense = 74,
        .baseSpeed     = 89,
        .types = MON_TYPES(TYPE_DARK, TYPE_POISON),

        .catchRate = 50,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),

        .abilities = { ABILITY_STAKE_OUT, ABILITY_AROMA_VEIL, ABILITY_PRESSURE },

        .bodyColor = BODY_COLOR_BLACK,
        .speciesName = _("Veuvoile"),
        .categoryName = _("Stylispider"),
        .height = 13,
        .weight = 250,

        .description = COMPOUND_STRING(
            "Elle aiment la pluie. Son corps dégage\n"
            "un parfum doux et agréable. Pourtant, en\n"
            "dessous de son voile elle cache une\n"
            "grande tristesse."),

        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_JAIMAILLE] =
    {
        .baseHP        = 50,
        .baseAttack    = 40,
        .baseDefense   = 60,
        .baseSpAttack  = 40,
        .baseSpDefense = 60,
        .baseSpeed     = 120,
        .types = MON_TYPES(TYPE_STEEL, TYPE_GHOST),
        .catchRate = 150,
        .expYield = 76,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_LONG_REACH, ABILITY_BATTLE_ARMOR, ABILITY_SHARPNESS},
        
        .speciesName = _("Jaimaille"),
        .categoryName = _("Errant"),
        .height = 3,
        .weight = 20,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_JAIMAILLE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Jaimaille,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .enemyMonElevation = 5,
         
        .backPic = gMonBackPic_Jaimaille,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Jaimaille,
        .shinyPalette = gMonShinyPalette_Jaimaille,
        .iconSprite = gMonIcon_Jaimaille,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 40, SPECIES_ARMIS}),
    },

    [SPECIES_ARMIS] =
    {
        .baseHP        = 50,
        .baseAttack    = 60,
        .baseDefense   = 100,
        .baseSpAttack  = 60,
        .baseSpDefense = 100,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_STEEL, TYPE_GHOST),
        .catchRate = 80,
        .expYield = 110,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_LONG_REACH, ABILITY_BATTLE_ARMOR, ABILITY_SHARPNESS},
        
        .speciesName = _("Armis"),
        .categoryName = _("Errant"),
        .height = 11,
        .weight = 80,
        //data
        .evYield_Defense = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ARMIS,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_SHINY_STONE, SPECIES_ACCALMITE}),
    },

    [SPECIES_ACCALMITE] =
    {
        .baseHP        = 50,
        .baseAttack    = 110,
        .baseDefense   = 120,
        .baseSpAttack  = 115,
        .baseSpDefense = 100,
        .baseSpeed     = 65,
        .types = MON_TYPES(TYPE_STEEL, TYPE_GHOST),
        .catchRate = 15,
        .expYield = 148,
        
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_LONG_REACH, ABILITY_BATTLE_ARMOR, ABILITY_SHARPNESS},
        
        .speciesName = _("Accalmité"),
        .categoryName = _("Apogée"),
        .height = 19,
        .weight = 200,
        //data
        .evYield_Defense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_HUMAN_LIKE),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_ACCALMITE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_AXOMINOT] =
    {
        .baseHP        = 46,
        .baseAttack    = 33,
        .baseDefense   = 50,
        .baseSpAttack  = 68,
        .baseSpDefense = 75,
        .baseSpeed     = 63,
        .types = MON_TYPES(TYPE_WATER, TYPE_GROUND),
        .catchRate = 80,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_AMORPHOUS, EGG_GROUP_WATER_3),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Axominot"),
        .categoryName = _("Regeneration"),
        .height = 15,
        .weight = 1800,
        .description = COMPOUND_STRING(
            "Les toxines qui imprègnent son corps\n"
            "gélatineux ont gravement altéré le\n"
            "fonctionnement de son cerveau, au point\n"
            "que Sheranium en vient à se dévorer les\n"
            "yeux."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_AXOLORD] =
    {
        .baseHP        = 92,
        .baseAttack    = 128,
        .baseDefense   = 56,
        .baseSpAttack  = 35,
        .baseSpDefense = 101,
        .baseSpeed     = 78,
        .types = MON_TYPES(TYPE_WATER, TYPE_GROUND),
        .catchRate = 75,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_HUMAN_LIKE, EGG_GROUP_FAIRY),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Axolord"),
        .categoryName = _("Regeneration"),
        .height = 30,
        .weight = 500,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_PADAMIDON] =
    {
        .baseHP        = 65,
        .baseAttack    = 120,
        .baseDefense   = 80,
        .baseSpAttack  = 90,
        .baseSpDefense = 100,
        .baseSpeed     = 15,
        .types = MON_TYPES(TYPE_POISON, TYPE_FAIRY),
        .catchRate = 35,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_SUPERSWEET_SYRUP, ABILITY_ILLUMINATE, ABILITY_STICKY_HOLD},
        
        .speciesName = _("Padamidon"),
        .categoryName = _("Tromplante"),
        .height = 13,
        .weight = 2000,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_MONSTER),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            "???"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_CHIROPSY] =
    {
        .baseHP        = 50,
        .baseAttack    = 40,
        .baseDefense   = 80,
        .baseSpAttack  = 90,
        .baseSpDefense = 60,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_POISON, TYPE_PSYCHIC),

        .catchRate = 170,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Chiropsy"),
        .categoryName = _("Psychotoxic"),
        .height = 9,
        .weight = 200,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PSYCHOBAT] =
    {
        .baseHP        = 59,
        .baseAttack    = 65,
        .baseDefense   = 100,
        .baseSpAttack  = 115,
        .baseSpDefense = 70,
        .baseSpeed     = 101,
        .types = MON_TYPES(TYPE_POISON, TYPE_PSYCHIC),

        .catchRate = 80,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Psychobat"),
        .categoryName = _("Psychotoxic"),
        .height = 18,
        .weight = 500,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GYAOON] =
    {
        .baseHP        = 85,
        .baseAttack    = 78,
        .baseDefense   = 115,
        .baseSpAttack  = 72,
        .baseSpDefense = 115,
        .baseSpeed     = 60,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_DRAGON),
        .catchRate = 45,
        .expYield = 222,
        
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_UNAWARE, ABILITY_FLUFFY, ABILITY_UNNERVE},
        
        .speciesName = _("Gyaoon"),
        .categoryName = _("Référence"),
        .height = 15,
        .weight = 400,
        //data
        .evYield_SpDefense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_GREEN,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GYAOON,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Gyaoon,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 1,
         
        .backPic = gMonBackPic_Gyaoon,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Gyaoon,
        .shinyPalette = gMonShinyPalette_Gyaoon,
        .iconSprite = gMonIcon_Gyaoon,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_PRIMITRONC] =
    {
        .baseHP        = 70,
        .baseAttack    = 30,
        .baseDefense   = 90,
        .baseSpAttack  = 80,
        .baseSpDefense = 25,
        .baseSpeed     = 5,
        .types = MON_TYPES(TYPE_ROCK, TYPE_ICE),
        .catchRate = 45,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_REFRIGIRATE, ABILITY_FOREWARN, ABILITY_WATER_ABSORB},
        
        .speciesName = _("Primitronc"),
        .categoryName = _("Fougère"),
        .height = 3,
        .weight = 60,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_FILICOLITH] =
    {
        .baseHP        = 105,
        .baseAttack    = 32,
        .baseDefense   = 150,
        .baseSpAttack  = 145,
        .baseSpDefense = 48,
        .baseSpeed     = 15,
        .types = MON_TYPES(TYPE_ROCK, TYPE_ICE),
        .catchRate = 45,
        .expYield = 100,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_REFRIGIRATE, ABILITY_FOREWARN, ABILITY_WATER_ABSORB},
        
        .speciesName = _("Filicolith"),
        .categoryName = _("Fougère"),
        .height = 16,
        .weight = 800,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_GRASS, EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_LARVAMBRE] =
    {
        .baseHP        = 30,
        .baseAttack    = 40,
        .baseDefense   = 40,
        .baseSpAttack  = 30,
        .baseSpDefense = 30,
        .baseSpeed     = 25,
        .types = MON_TYPES(TYPE_ROCK, TYPE_BUG),
        .catchRate = 45,
        .expYield = 58,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SWARM, ABILITY_RUN_AWAY, ABILITY_GLUTTONY},
        
        .speciesName = _("Larvambre"),
        .categoryName = _("Larve"),
        .height = 10,
        .weight = 500,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_LARVAMBRE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Larvambre,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
         
        .backPic = gMonBackPic_Larvambre,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Larvambre,
        .shinyPalette = gMonShinyPalette_Larvambre,
        .iconSprite = gMonIcon_Larvambre,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 40, SPECIES_AGGRESTIK}),
    },

    [SPECIES_AGGRESTIK] =
    {
        .baseHP        = 53,
        .baseAttack    = 113,
        .baseDefense   = 109,
        .baseSpAttack  = 68,
        .baseSpDefense = 81,
        .baseSpeed     = 71,
        .types = MON_TYPES(TYPE_ROCK, TYPE_BUG),
        .catchRate = 45,
        .expYield = 99,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_SWARM, ABILITY_SOUNDPROOF, ABILITY_STAKEOUT},
        
        .speciesName = _("Aggrestik"),
        .categoryName = _("Moustique"),
        .height = 20,
        .weight = 860,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_AGGRESTIK,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    //HIPPO ?
    [SPECIES_STATISORUS] =
    {
        .baseHP        = 74,
        .baseAttack    = 80,
        .baseDefense   = 101,
        .baseSpAttack  = 80,
        .baseSpDefense = 85,
        .baseSpeed     = 68,
        .types = MON_TYPES(TYPE_NORMAL),
        .catchRate = 45,
        .expYield = 133,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 30,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_LIGHTNING_ROD, ABILITY_SAP_SIPPER, ABILITY_ELECTROMORPHOSIS},
        
        .speciesName = _("Andoudouille"),
        .categoryName = _("Dodo"),
        .height = 50,
        .weight = 3300,
        //data
        .evYield_Attack = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_STATISORUS,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_VIRULOX] =
    {
        .baseHP        = 32,
        .baseAttack    = 82,
        .baseDefense   = 35,
        .baseSpAttack  = 87,
        .baseSpDefense = 37,
        .baseSpeed     = 92,
        .types = MON_TYPES(TYPE_BUG, TYPE_POISON),
        .catchRate = 120,
        .expYield = 66,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_FLARE_BOOST/*, ABILITY_BALLIN, ABILITY_SOIN_BRULURE*/},
        
        .speciesName = _("Virulox"),
        .categoryName = _("Viral"),
        .height = 8,
        .weight = 140,
        //data
        .evYield_Speed = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_VIRULOX,
        .description = COMPOUND_STRING(
            "Virulox vole des objets et exige des\n"
            "baies en rançon. Il tente d'empoisonner\n"
            "ses victimes si sa demande n'est pas\n"
            "satisfaite, mais il échoue souvent,\n"
            "faute d'expérience"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Virulox,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 9,
         
        .backPic = gMonBackPic_Virulox,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 9,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Virulox,
        .shinyPalette = gMonShinyPalette_Virulox,
        .iconSprite = gMonIcon_Virulox,
        .iconPalIndex = 1,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_RANSOMITE}),
    },

    [SPECIES_RANSOMITE] =
    {
        .baseHP        = 57,
        .baseAttack    = 119,
        .baseDefense   = 60,
        .baseSpAttack  = 88,
        .baseSpDefense = 58,
        .baseSpeed     = 119,
        .types = MON_TYPES(TYPE_BUG, TYPE_FIRE),
        .catchRate = 50,
        .expYield = 67,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_TOXIC_BOOST,/* ABILITY_BALLIN,*/ ABILITY_POISON_HEAL},
        
        .speciesName = _("Ransomite"),
        .categoryName = _("Chantage"),
        .height = 13,
        .weight = 420,
        //data
        .evYield_Speed = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_RANSOMITE,
        .description = COMPOUND_STRING(
            "Ransomite vole des objets et exige des\n"
            "baies rares en rançon. S'il n'obtient\n"
            "pas ce qu'il veut, il fait exploser ses\n"
            "butins dans un éclat de feu il ne laisse\n"
            "jamais de traces… sauf celles de ses\n"
            "flammes"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Ransomite,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 10,
        .enemyMonElevation = 1,
         
        .backPic = gMonBackPic_Ransomite,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Ransomite,
        .shinyPalette = gMonShinyPalette_Ransomite,
        .iconSprite = gMonIcon_Ransomite,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_WORMANES] =
    {
        .baseHP        = 80,
        .baseAttack    = 30,
        .baseDefense   = 10,
        .baseSpAttack  = 20,
        .baseSpDefense = 13,
        .baseSpeed     = 11,
        .types = MON_TYPES(TYPE_BUG, TYPE_GHOST),
        .catchRate = 120,
        .expYield = 80,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_INTIMIDATE, ABILITY_SHED_SKIN, ABILITY_SHELL_ARMOR},
        
        .speciesName = _("Wormanes"),
        .categoryName = _("Nuisible"),
        .height = 6,
        .weight = 2,
        //data
        .evYield_HP = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_WORMANES,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_NYMFICHU}),
    },

    [SPECIES_NYMFICHU] =
    {
        .baseHP        = 60,
        .baseAttack    = 30,
        .baseDefense   = 50,
        .baseSpAttack  = 20,
        .baseSpDefense = 66,
        .baseSpeed     = 10,
        .types = MON_TYPES(TYPE_BUG, TYPE_GHOST),
        .catchRate = 75,
        .expYield = 89,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_INTIMIDATE, ABILITY_SHED_SKIN, ABILITY_SHELL_ARMOR},
        
        .speciesName = _("Nymfichu"),
        .categoryName = _("Inconfort"),
        .height = 10,
        .weight = 8,
        //data
        .evYield_HP = 2,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NYMFICHU,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 60, SPECIES_MEMENTOS}),
    },

    [SPECIES_MEMENTOS] =
    {
        .baseHP        = 55,
        .baseAttack    = 65,
        .baseDefense   = 100,
        .baseSpAttack  = 130,
        .baseSpDefense = 80,
        .baseSpeed     = 111,
        .types = MON_TYPES(TYPE_BUG, TYPE_GHOST),
        .catchRate = 15,
        .expYield = 16,
        
        .genderRatio = PERCENT_FEMALE(87.5),
        .eggCycles = 15,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        
        .abilities = {ABILITY_INTIMIDATE, ABILITY_UNNERVE, ABILITY_COMPOUND_EYES},
        
        .speciesName = _("Mementos"),
        .categoryName = _("Perfide"),
        .height = 18,
        .weight = 320,
        //data
        .evYield_SpAttack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_BUG),
        .bodyColor = BODY_COLOR_BLACK,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_MEMENTOS,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Mementos,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 2,
        .enemyMonElevation = 3,
         
        .backPic = gMonBackPic_Mementos,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Mementos,
        .shinyPalette = gMonShinyPalette_Mementos,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_APPRENPTI] =
    {
        .baseHP        = 40,
        .baseAttack    = 95,
        .baseDefense   = 50,
        .baseSpAttack  = 15,
        .baseSpDefense = 20,
        .baseSpeed     = 80,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_STEEL),
        .catchRate = 145,
        .expYield = 89,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_BATTLE_ARMOR, ABILITY_HYPER_CUTTER, ABILITY_SHARPNESS},
        
        .speciesName = _("Apprenpti"),
        .categoryName = _("Ecuyer"),
        .height = 5,
        .weight = 90,
        //data
        .evYield_Attack = 1,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_APPRENPTI,
        .description = COMPOUND_STRING(
            "???"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Apprenpti,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 7,
         
        .backPic = gMonBackPic_Apprenpti,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Apprenpti,
        .shinyPalette = gMonShinyPalette_Apprenpti,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 37, SPECIES_REPTUEUR}),
    },

    [SPECIES_REPTUEUR] =
    {
        .baseHP        = 60,
        .baseAttack    = 70,
        .baseDefense   = 85,
        .baseSpAttack  = 50,
        .baseSpDefense = 80,
        .baseSpeed     = 62,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_STEEL),
        .catchRate = 80,
        .expYield = 133,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_BATTLE_ARMOR, ABILITY_HYPER_CUTTER, ABILITY_SHARPNESS},
        
        .speciesName = _("Reptueur"),
        .categoryName = _("Bouclier"),
        .height = 9,
        .weight = 300,
        //data
        .evYield_Defense = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_REPTUEUR,
        .description = COMPOUND_STRING(
            "???"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Reptueur,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 3,
         
        .backPic = gMonBackPic_Reptueur,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Reptueur,
        .shinyPalette = gMonShinyPalette_Reptueur,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 55, SPECIES_GARDILISK}),
    },

    [SPECIES_GARDILISK] =
    {
        .baseHP        = 110,
        .baseAttack    = 140,
        .baseDefense   = 130,
        .baseSpAttack  = 61,
        .baseSpDefense = 77,
        .baseSpeed     = 82,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_STEEL),
        .catchRate = 20,
        .expYield = 189,
        
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        
        .abilities = {ABILITY_BATTLE_ARMOR, ABILITY_HYPER_CUTTER, ABILITY_SHARPNESS},
        
        .speciesName = _("Gardilisk"),
        .categoryName = _("Chevalier"),
        .height = 19,
        .weight = 1900,
        //data
        .evYield_Attack = 3,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_DRAGON),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_GARDILISK,
        .description = COMPOUND_STRING(
            "???"),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Gardilisk,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Gardilisk,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Gardilisk,
        .shinyPalette = gMonShinyPalette_Gardilisk,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
    },

    [SPECIES_GLYPHILS] =
    {
        .baseHP        = 34,
        .baseAttack    = 47,
        .baseDefense   = 102,
        .baseSpAttack  = 51,
        .baseSpDefense = 77,
        .baseSpeed     = 29,
        .types = MON_TYPES(TYPE_STEEL, TYPE_PSYCHIC),
        .catchRate = 20,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Glyphils"),
        .categoryName = _("Runique"),
        .height = 11,
        .weight = 800,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_PANTOMATA] =
    {
        .baseHP        = 79,
        .baseAttack    = 113,
        .baseDefense   = 137,
        .baseSpAttack  = 89,
        .baseSpDefense = 79,
        .baseSpeed     = 30,
        .types = MON_TYPES(TYPE_STEEL, TYPE_PSYCHIC),
        .catchRate = 20,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Pantomata"),
        .categoryName = _("Automate"),
        .height = 18,
        .weight = 2000,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_LUMINI] =
    {
        .baseHP        = 65,
        .baseAttack    = 55,
        .baseDefense   = 75,
        .baseSpAttack  = 105,
        .baseSpDefense = 75,
        .baseSpeed     = 40,
        .types = MON_TYPES(TYPE_STEEL, TYPE_FAIRY),

        .catchRate = 20,
        .expYield = 121,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_MEGA_LAUNCHER, ABILITY_LEVITATE, /*PARADISE_LOST*/ },
        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Lumini"),
        .categoryName = _("Lumière"),
        .height = 13,
        .weight = 684,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),

        .evolutions = EVOLUTION({EVO_ITEM, ITEM_DUSK_STONE, SPECIES_PARADEMISE}),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_LUMINI,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        

        .frontPic = gMonFrontPic_Lumini,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 0,
        .enemyMonElevation = 2,

        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Lumini,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Lumini,
        .shinyPalette = gMonShinyPalette_Lumini,
        .iconSprite = gMonIcon_Lumini,
        .iconPalIndex = 2,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_PARADEMISE] =
    {
        .baseHP        = 90,
        .baseAttack    = 74,
        .baseDefense   = 84,
        .baseSpAttack  = 135,
        .baseSpDefense = 80,
        .baseSpeed     = 64,
        .types = MON_TYPES(TYPE_STEEL, TYPE_DARK),

        .catchRate = 20,
        .expYield = 154,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(0),
        .eggCycles = 25,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),

        .abilities = { ABILITY_MEGA_LAUNCHER, ABILITY_LEVITATE, /*PARADISE_LOST*/ },

        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Parademise"),
        .categoryName = _("Obscur"),
        .height = 27,
        .weight = 4818,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_PARADEMISE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Parademise,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 0,
        .enemyMonElevation = 3,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Parademise,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Parademise,
        .shinyPalette = gMonShinyPalette_Parademise,
        .iconSprite = gMonIcon_Parademise,
        .iconPalIndex = 2,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
    },

    [SPECIES_TRISANGEL] =
    {
        .baseHP        = 90,
        .baseAttack    = 102,
        .baseDefense   = 62,
        .baseSpAttack  = 111,
        .baseSpDefense = 60,
        .baseSpeed     = 102,
        .types = MON_TYPES(TYPE_FLYING, TYPE_FAIRY),
        .catchRate = 20,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Trisangel"),
        .categoryName = _("Gardien"),
        .height = 13,
        .weight = 250,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_MORFAMINE] =
    {
        .baseHP        = 81,
        .baseAttack    = 127,
        .baseDefense   = 55,
        .baseSpAttack  = 145,
        .baseSpDefense = 59,
        .baseSpeed     = 113,
        .types = MON_TYPES(TYPE_BUG, TYPE_FLYING),
        .catchRate = 3,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Morfamine"),
        .categoryName = _("Famine"),
        .height = 10,
        .weight = 100,
        .description = COMPOUND_STRING(
            "Placeholder."),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_BISORGUE] =
    {
        .baseHP        = 83,
        .baseAttack    = 135,
        .baseDefense   = 103,
        .baseSpAttack  = 111,
        .baseSpDefense = 70,
        .baseSpeed     = 78,
        .types = MON_TYPES(TYPE_ROCK, TYPE_FIGHTING),

        .catchRate = 3,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_PRESSURE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Bisorgue"),
        .categoryName = _("Guerre"),
        .height = 19,
        .weight = 3450,

        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        
        
    },

    [SPECIES_RHUMAGGRO] =
    {
        .baseHP        = 103,
        .baseAttack    = 78,
        .baseDefense   = 111,
        .baseSpAttack  = 83,
        .baseSpDefense = 135,
        .baseSpeed     = 70,
        .types = MON_TYPES(TYPE_POISON, TYPE_ICE),
        .catchRate = 3,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_NONE, ABILITY_NONE },
        .bodyColor = BODY_COLOR_GRAY,
        .speciesName = _("Rhumaggro"),
        .categoryName = _("Pandemie"),
        .height = 10,
        .weight = 100,
        .description = COMPOUND_STRING(
            "Apparently, every monName was an\n"
            "adventurer who have been infected. No\n"
            "one knows which one of them is the\n"
            "original nor if it's still alive"),
        //-------------------------------------------------------------//
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 8,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //-------------------------------------------------------------//
    },

    [SPECIES_PROTYRA] =
    {
        .baseHP        = 30,
        .baseAttack    = 45,
        .baseDefense   = 70,
        .baseSpAttack  = 25,
        .baseSpDefense = 65,
        .baseSpeed     = 25,
        .types = MON_TYPES(TYPE_ELECTRIC, TYPE_STEEL),
        .catchRate = 125,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_QUARK_DRIVE},
        
        .speciesName = _("Protyra"),
        .categoryName = _("Prototype"),
        .height = 5,
        .weight = 1000,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_MECAREX] =
    {
        .baseHP        = 55,
        .baseAttack    = 60,
        .baseDefense   = 100,
        .baseSpAttack  = 40,
        .baseSpDefense = 86,
        .baseSpeed     = 90,
        .types = MON_TYPES(TYPE_ELECTRIC, TYPE_STEEL),
        .catchRate = 90,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_QUARK_DRIVE},
        
        .speciesName = _("Mecarex"),
        .categoryName = _("Update"),
        .height = 15,
        .weight = 1500,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_OMECATYRA] =
    {
        .baseHP        = 80,
        .baseAttack    = 70,
        .baseDefense   = 130,
        .baseSpAttack  = 110,
        .baseSpDefense = 105,
        .baseSpeed     = 85,
        .types = MON_TYPES(TYPE_ELECTRIC, TYPE_STEEL),
        .catchRate = 10,
        .expYield = 100,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        
        .abilities = {ABILITY_QUARK_DRIVE},
        
        .speciesName = _("0-Mecatyra"),
        .categoryName = _("Finalisé"),
        .height = 25,
        .weight = 3500,
        //data
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MINERAL),
        .bodyColor = BODY_COLOR_GRAY,
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_NONE,
        .description = COMPOUND_STRING(
            " \n"
            "Placeholder\n"
            " \n"
            " "),
        .pokemonScale = 255,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        //graphics
        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
         
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        //learnsets
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE}),
    },

    [SPECIES_CELESTIAL] =
    {
        .baseHP        = 166,
        .baseAttack    = 79,
        .baseDefense   = 96,
        .baseSpAttack  = 166,
        .baseSpDefense = 96,
        .baseSpeed     = 99,
        .types = MON_TYPES(TYPE_DRAGON, TYPE_FAIRY),
        
        .catchRate = 1,
        .expYield = 500,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 50,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_PRESSURE /*A trasformer en Orgeuil_Celeste*/},
        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Celestial"),
        .categoryName = _("Orgueil"),
        .height = 90,
        .weight = 3000,

        .description = COMPOUND_STRING(
            "???"),
        
        .cryId = CRY_NONE,
         .natDexNum = NATIONAL_DEX_CELESTIAL,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Celestial,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 0,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Celestial,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Celestial,
        .shinyPalette = gMonShinyPalette_Celestial,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,

        .isLegendary = TRUE,
        .perfectIVCount = LEGENDARY_PERFECT_IV_COUNT,

        
    },

    [SPECIES_JUJUBIEL] =
    {
        .baseHP        = 77,
        .baseAttack    = 111,
        .baseDefense   = 177,
        .baseSpAttack  = 111,
        .baseSpDefense = 111,
        .baseSpeed     = 77,
        .types = MON_TYPES(TYPE_STEEL, TYPE_FAIRY),
        
        .catchRate = 1,
        .expYield = 1000,
        .evYield_Defense = 3,
        .genderRatio = PERCENT_FEMALE(100),
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_ERRATIC,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_SERENE_GRACE },
        .bodyColor = BODY_COLOR_WHITE,
        .speciesName = _("Jujubiel"),
        .categoryName = _("Bonheur"),
        .height = 90,
        .weight = 3000,

        .description = COMPOUND_STRING(
            "???"),
        
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_JUJUBIEL,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,

        .frontPic = gMonFrontPic_Placeholder,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 13,
         
        .frontAnimId = ANIM_V_JUMPS_H_JUMPS,
        .backPic = gMonBackPic_Placeholder,
        .backPicSize = MON_COORDS_SIZE(56, 40),
        .backPicYOffset = 13,
        .backAnimId = BACK_ANIM_DIP_RIGHT_SIDE,
        .palette = gMonPalette_Placeholder,
        .shinyPalette = gMonShinyPalette_Placeholder,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 4,
        
        .levelUpLearnset = sLilichenLevelUpLearnset,
        //.teachableLearnset = sLilichenTeachableLearnset,

        .isLegendary = TRUE,
        .perfectIVCount = LEGENDARY_PERFECT_IV_COUNT,
        
        
    },

};
