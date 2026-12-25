#ifndef STAGES_H
#define STAGES_H

/* Stage IDs (g_Stage, corresponding to area overlays x00..x19).
 * Derived from the retail world-map and stage-remap tables. */
typedef enum StageId {
    STAGE_VILLAGE_OF_ALL_BEGINNINGS = 0,  /* x00: Village/Forest of All Beginnings, Ol' Pond, 100 Yr Old Man's Hut */
    STAGE_DWARF_FOREST              = 1,  /* x01: Forest of 100 Flowers, Wobbly Wharf, Watch Tower, Charity Square (cursed) */
    STAGE_DWARF_VILLAGE             = 2,  /* x02: Dwarf Village, Elder's Hut, Underground Prison/Maze (cursed) */
    STAGE_PHOENIX_MOUNTAIN          = 3,  /* x03: Stormy Mountain, Lava Caves, Phoenix's Nest */
    STAGE_HAUNTED_MANSION           = 4,  /* x04: Haunted Mansion sides & interior rooms (cursed) */
    STAGE_BACCUS_VILLAGE            = 5,  /* x05: Baccus Village */
    STAGE_DIRT_MOTOCROSS            = 6,  /* x06: Dirt Motocross / Mermaid's Landing time trial */
    STAGE_DWARF_FOREST_PURIFIED     = 7,  /* remaps to x01 with stage offset +6 after Forest Evil Pig defeated */
    STAGE_MANSION_EXTERIOR          = 8,  /* x08: Haunted Mansion exterior / transition */
    STAGE_MUSHROOM_FOREST           = 9,  /* x09: Mushroom Forest & Leaf Slider */
    STAGE_DEEP_JUNGLE               = 10, /* x10: Masakari Jungle, Masakari River, Old Tree Hill, Trick Village */
    STAGE_LUMBERJACK_FACTORY        = 11, /* x11: Lumberjack Factory (Village of Civilization) */
    STAGE_HAUNTED_MANSION_PURIFIED  = 12, /* remaps to x04 with stage offset +8 after Mansion Evil Pig defeated */
    STAGE_CHARITY_SQUARE            = 13, /* x13: Charity Square / Mini-Game Scoreboard */
    STAGE_EVIL_PIG_LAIR             = 14, /* x14: Evil Pig Boss Lairs (areas 0..7 = Evil Pig Areas 1..8) */
    STAGE_UNUSED_15                 = 15, /* unused slot */
    STAGE_CLOCK_TOWER               = 16, /* x16: Clock Tower (Village of Civilization) */
    STAGE_IRON_CASTLE               = 17, /* x17: Iron Castle (Village of Civilization) */
    STAGE_Y_CROSSING                = 18, /* x18: The Y Crossing (Village of Civilization) */
    STAGE_HIDDEN_VILLAGE            = 19  /* x19: Hidden Village / Purified Dwarf Village */
} StageId;

#endif
