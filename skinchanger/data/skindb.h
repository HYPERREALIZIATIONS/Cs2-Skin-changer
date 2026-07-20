#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <map>

// Curated, self-contained CS2 skin database.
//
// Each weapon is keyed by its CS2 item definition index (defindex). A defindex uniquely
// identifies the weapon class (e.g. 7 = AK-47, 9 = AWP). Paint kit IDs (skin IDs) are STABLE
// per Valve's schema, so this list does not need to change with CS2 updates (only the OFFSETS
// above do). Source: kayzenn/csgopaintkitids + verified paint IDs from public skin databases.
//
// Defindex values follow the standard CS2/CS:GO item definition indices. If a value here does
// not match the current game build, that weapon simply will not receive skins (the tool stays
// safe); update the defindex in that one line. See also README "Updating after a CS2 patch".

namespace skindb {

struct PaintKit {
    uint32_t id;     // paint kit id written to m_nFallbackPaintKit
    std::string name;
};

struct Weapon {
    uint32_t defindex;
    std::string display;
    std::vector<PaintKit> skins;
};

// --- Weapon definitions (defindex, display name, popular finishes) -----------

inline Weapon kAK47{ 7, "AK-47", {
    {0,   "Default"},
    {44,  "Case Hardened"},
    {177, "Redline"},
    {180, "Fire Serpent"},
    {302, "Vulcan"},
    {326, "Jet Set"},
    {446, "Wasteland Rebel"},
    {524, "Aquamarine Revenge"},
    {526, "Bloodsport"},
    {588, "Asiimov"},
    {662, "Point Disarray"},
    {675, "Asiimov (alt)"},
    {707, "Ice Coaled"},
    {739, "Neon Rider"},
    {796, "Phantom Disruptor"},
    {833, "Legacy VariCamo"},
    {882, "Frontside Misty"},
    {944, "Heads Will Roll"},
    {10010,"The Empress"},
}};

inline Weapon kM4A4{ 16, "M4A4", {
    {0,   "Default"},
    {44,  "Case Hardened"},
    {232, "Faded Zebra"},
    {309, "Howl"},
    {333, "Magma"},
    {471, "Asiimov"},
    {526, "Bloodsport"},
    {588, "Asiimov (alt)"},
    {600, "Desolate Space"},
    {662, "Spider Lily"},
    {661, "Poseidon"},
    {734, "Neo-Noir"},
    {781, "Bulldozer"},
    {838, "Riot"},
    {933, "Etch Lord"},
}};

inline Weapon kM4A1S{ 525, "M4A1-S", {
    {0,   "Default"},
    {60,  "Nitro"},
    {114, "Brine"},
    {142, "Dark Water"},
    {169, "VariCamo"},
    {228, "Hyper Beast"},
    {287, "Golden Coil"},
    {412, "Chantico's Fire"},
    {430, "Hyper Beast (alt)"},
    {445, "Hot Rod"},
    {513, "Decimator"},
    {577, "Cyrex"},
    {598, "Mecha Industries"},
    {673, "Flashback"},
    {716, "Night Terror"},
    {791, "Printstream"},
    {852, "Fade"},
    {853, "Fever Dream"},
}};

inline Weapon kAWP{ 9, "AWP", {
    {0,   "Default"},
    {14,  "BOREAL FOREST"},
    {44,  "Case Hardened"},
    {57,  "Lightning Strike"},
    {166, "Corticera"},
    {179, "Sun in Leo"},
    {213, "Electric Hive"},
    {279, "Asiimov"},
    {344, "Dragon Lore"},
    {389, "Pit Viper"},
    {423, "Phobos"},
    {446, "Medusa"},
    {525, "Graphite"},
    {526, "Bloodsport"},
    {588, "Asiimov (alt)"},
    {615, "Wildfire"},
    {653, "Hypnotic"},
    {710, "Oni Catrina"},
    {733, "Neo-Noir"},
    {774, "Wild Paint"},
    {793, "Chromatic Aberration"},
    {835, "Neo-Noir (alt)"},
    {937, "The Phantom"},
}};

inline Weapon kDesertEagle{ 1, "Desert Eagle", {
    {0,   "Default"},
    {37,  "Blaze"},
    {40,  "Night"},
    {44,  "Case Hardened"},
    {61,  "Hypnotic"},
    {90,  "Mudder"},
    {185, "Golden Koi"},
    {237, "Urban Rubble"},
    {273, "Heirloom"},
    {296, "Meteorite"},
    {328, "Hand Cannon"},
    {347, "Pilot"},
    {425, "Bronze Deco"},
    {468, "Midnight Storm"},
    {527, "Kumicho Dragon"},
    {603, "Directive"},
    {645, "Oxide Blaze"},
    {688, "Code Red"},
    {711, "Conspiracy"},
    {789, "Foil"},
}};

inline Weapon kGlock{ 4, "Glock-18", {
    {0,   "Default"},
    {2,   "Groundwater"},
    {3,   "Candy Apple"},
    {38,  "Fade"},
    {40,  "Night"},
    {48,  "Dragon Tattoo"},
    {159, "Brass"},
    {208, "Sand Dune"},
    {230, "Steel Disruption"},
    {278, "Blue Fissure"},
    {293, "Death Rattle"},
    {353, "Water Elemental"},
    {367, "Reactor"},
    {381, "Grinder"},
    {399, "Catacombs"},
    {437, "Twilight Galaxy"},
    {479, "Bunsen Burner"},
    {495, "Wraiths"},
    {532, "Royal Legion"},
    {586, "Wasteland Rebel"},
    {607, "Weasel"},
    {623, "Ironwork"},
    {680, "Off World"},
    {694, "Moonrise"},
}};

inline Weapon kUSP{ 32, "USP-S", {
    {0,   "Default"},
    {44,  "Case Hardened"},
    {61,  "Hypnotic"},
    {73,  "Overwatch"},
    {111, "Caiman"},
    {179, "Kill Confirmed"},
    {246, "Amber Fade"},
    {275, "Red FragCam"},
    {315, "Poison Dart"},
    {357, "Ivory"},
    {389, "Fire Elemental"},
    {428, "Road Rash"},
    {443, "Pathfinder"},
    {515, "Imperial"},
    {550, "Oceanic"},
    {591, "Imperial Dragon"},
    {635, "Turf"},
    {667, "Woodsman"},
    {700, "Urban Hazard"},
    {747, "Cyrex"},
    {851, "Neo-Noir"},
    {852, "Fade"},
}};

inline Weapon kP250{ 36, "P250", {
    {0,   "Default"},
    {15,  "Gunsmoke"},
    {27,  "Bone Mask"},
    {34,  "Metallic DDPAT"},
    {77,  "Boreal Forest"},
    {102, "Whiteout"},
    {162, "Splash"},
    {164, "Modern Hunter"},
    {168, "Nuclear Threat"},
    {207, "Facets"},
    {208, "Sand Dune"},
    {219, "Hive"},
    {230, "Steel Disruption"},
    {258, "Mehndi"},
    {271, "Undertow"},
    {295, "Franklin"},
    {358, "Supernova"},
    {373, "Contamination"},
    {388, "Cartel"},
    {404, "Muertos"},
    {426, "Valence"},
    {490, "See Ya Later"},
    {608, "Cassette"},
}};

inline Weapon kFiveSeven{ 3, "Five-SeveN", {
    {0,   "Default"},
    {3,   "Candy Apple"},
    {44,  "Case Hardened"},
    {46,  "Contractor"},
    {78,  "Forest Night"},
    {141, "Orange Peel"},
    {151, "Jungle"},
    {210, "Anodized Gunmetal"},
    {223, "Nightshade"},
    {252, "Silver Quartz"},
    {254, "Nitro"},
    {265, "Kami"},
    {274, "Copper Galaxy"},
    {352, "Fowl Play"},
    {387, "Urban Hazard"},
    {427, "Monkey Business"},
    {464, "Neon Kimono"},
    {510, "Retrobution"},
    {530, "Triumvirate"},
    {585, "Violent Daimyo"},
    {605, "Scumbria"},
    {646, "Capillary"},
    {660, "Hyper Beast"},
    {693, "Flame Test"},
}};

inline Weapon kTec9{ 30, "Tec-9", {
    {0,   "Default"},
    {19,  "Tornado"},
    {24,  "Brass"},
    {42,  "Sandstorm"},
    {86,  "Red Quartz"},
    {103, "Blue Titanium"},
    {167, "Ammopunx"},
    {175, "Terrace"},
    {213, "Electric Hive"},
    {241, "Isaac"},
    {320, "Bamboo Forest"},
    {342, "Titanium Bit"},
    {381, "Grinder"},
    {404, "Muertos"},
    {442, "Avant Garde"},
    {464, "Neon Kimono"},
    {506, "Fuel Injector"},
    {557, "Kill Count"},
    {579, "Bamboo Shadow"},
    {640, "Jambiya"},
    {684, "Re-Entry"},
    {796, "Phantom Disruptor"},
}};

inline Weapon kMP9{ 34, "MP9", {
    {0,   "Default"},
    {18,  "Storm"},
    {36,  "Modest Threat"},
    {59,  "Hot Rod"},
    {64,  "Dry Heat"},
    {107, "Green Plaid"},
    {128, "Hypnotic"},
    {146, "Slide"},
    {187, "Pulse"},
    {234, "Wave Twist"},
    {293, "Death Rattle"},
    {430, "Hyper Beast"},
    {494, "Modest Threat (alt)"},
    {538, "Starlight Protector"},
    {635, "Turf"},
    {680, "Off World"},
    {764, "Featherweight"},
}};

inline Weapon kMAC10{ 17, "MAC-10", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {80,  "Basic Patterns"},
    {116, "Lava"},
    {132, "Neon Rider"},
    {144, "Curse"},
    {156, "Fish Plaits"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {304, "Aurora"},
    {335, "Ingress"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {484, "Disco Tech"},
    {528, "Cartel"},
    {586, "Wasteland Rebel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {826, "Sakura Sprite"},
}};

inline Weapon kMP7{ 33, "MP7", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {132, "Neon Rider"},
    {156, "Fish Plaits"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {290, "Gunsmoke"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {484, "Disco Tech"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {775, "Full Stop"},
}};

inline Weapon kMP5SD{ 23, "MP5-SD", {
    {0,   "Default"},
    {113, "Nitro"},
    {151, "Jungle"},
    {253, "Dusk"},
    {335, "Ingress"},
    {471, "Asiimov"},
    {526, "Bloodsport"},
    {561, "Heat"},
    {635, "Turf"},
    {680, "Off World"},
    {733, "Neo-Noir"},
    {791, "Printstream"},
    {833, "Legacy VariCamo"},
    {882, "Frontside Misty"},
}};

inline Weapon kP90{ 19, "P90", {
    {0,   "Default"},
    {14,  "Boreal Forest"},
    {33,  "Tornado"},
    {54,  "Ash Wood"},
    {66,  "Death Grip"},
    {99,  "Emerald Dragon"},
    {129, "Trigon"},
    {174, "Storm"},
    {214, "Elite Build"},
    {246, "Amber Fade"},
    {290, "Gunsmoke"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {488, "Shallow Grave"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {788, "Teardown"},
}};

inline Weapon kUMP{ 24, "UMP-45", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {96,  "Grand Prix"},
    {110, "Carbon Fibre"},
    {132, "Neon Rider"},
    {156, "Fish Plaits"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {285, "Riot"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {484, "Disco Tech"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {733, "Neo-Noir"},
    {775, "Blaze"},
}};

inline Weapon kGalil{ 13, "Galil AR", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {75,  "Sage Spray"},
    {91,  "Sandstorm"},
    {155, "Chatterbox"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {283, "Firefight"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {791, "Printstream"},
    {832, "Cold Front"},
}};

inline Weapon kFAMAS{ 10, "FAMAS", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {76,  "Colony"},
    {84,  "Splash"},
    {124, "Afterimage"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {791, "Printstream"},
}};

inline Weapon kSSG08{ 40, "SSG 08", {
    {0,   "Default"},
    {14,  "Boreal Forest"},
    {17,  "Urban DDPAT"},
    {20,  "Blood In The Water"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {73,  "Overwatch"},
    {111, "Caiman"},
    {179, "Kill Confirmed"},
    {246, "Amber Fade"},
    {275, "Red FragCam"},
    {315, "Poison Dart"},
    {357, "Ivory"},
    {389, "Fire Elemental"},
    {428, "Road Rash"},
    {515, "Imperial"},
    {550, "Oceanic"},
    {591, "Imperial Dragon"},
    {635, "Turf"},
    {667, "Woodsman"},
    {700, "Urban Hazard"},
    {747, "Cyrex"},
    {833, "Legacy VariCamo"},
}};

inline Weapon kSG553{ 39, "SG-553", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {76,  "Colony"},
    {84,  "Splash"},
    {124, "Afterimage"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {851, "Pulse"},
}};

inline Weapon kNova{ 35, "Nova", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {58,  "Predator"},
    {70,  "Antique"},
    {79,  "Walnut"},
    {92,  "Bloomstick"},
    {100, "Caged Steel"},
    {156, "Fish Plaits"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {284, "Baroque Orange"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {775, "Full Stop"},
}};

inline Weapon kXM1014{ 25, "XM1014", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {58,  "Predator"},
    {70,  "Antique"},
    {79,  "Walnut"},
    {92,  "Bloomstick"},
    {100, "Caged Steel"},
    {156, "Fish Plaits"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {284, "Baroque Orange"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {775, "Icarus Fell"},
}};

inline Weapon kMAG7{ 27, "MAG-7", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {58,  "Predator"},
    {70,  "Antique"},
    {79,  "Walnut"},
    {92,  "Bloomstick"},
    {100, "Caged Steel"},
    {156, "Fish Plaits"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {284, "Baroque Orange"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
}};

inline Weapon kSawedOff{ 29, "Sawed-Off", {
    {0,   "Default"},
    {33,  "Tornado"},
    {49,  "Ultraviolet"},
    {58,  "Predator"},
    {70,  "Antique"},
    {79,  "Walnut"},
    {92,  "Bloomstick"},
    {100, "Caged Steel"},
    {156, "Fish Plaits"},
    {197, "Nuclear Threat"},
    {203, "Palm"},
    {284, "Baroque Orange"},
    {305, "Ocean Foam"},
    {355, "Stalker"},
    {409, "Tiger Tooth"},
    {460, "Indigo"},
    {528, "Cartel"},
    {631, "Propellant"},
    {671, "Graven"},
    {711, "Conspiracy"},
    {775, "Origami"},
}};

// Music kits (applied via m_unMusicID on CInventoryServices).
inline std::vector<PaintKit> kMusicKits{
    {0,   "Default"},
    {1,   "The 8-bit Kit"},
    {2,   "Counter-Strike: GO"},
    {3,   "Diamond Face"},
    {4,   "Honor"},
    {5,   "For the Defense"},
    {6,   "Swoop"},
    {7,   "Hall of the Dead"},
    {8,   "Anomaly"},
    {9,   "The Revengers"},
    {10,  "Total Domination"},
    {11,  "Deadfall"},
    {12,  "Groundwriter"},
    {13,  "La Cacería"},
    {14,  "The Heist"},
    {15,  "Sentinel"},
    {16,  "♥ Hull Breach"},
    {17,  "Miami Nights"},
    {18,  "Mosaik"},
    {19,  "We Sent You A Mixtape"},
    {20,  "Hotline Miami"},
    {21,  "Military Pop"},
    {22,  "Knockout"},
    {23,  "Pocket Army"},
    {24,  "Unity"},
    {25,  "The Operation"},
    {26,  "Cruise Control"},
    {27,  "Swag"},
    {28,  "Hellfire"},
    {29,  "Flowers of Asphodel"},
    {30,  "Vaporwave"},
    {31,  "Headshots & Lemons"},
    {32,  "Doppler"},
    {33,  "Rust"},
    {34,  "Jukeen"},
    {35,  "Alpha Beast"},
    {36,  "Glitterheim"},
    {37,  "Club Prismatic"},
    {38,  "Apex Predator"},
    {39,  "The Rift"},
    {40,  "Riposte"},
    {41,  "Souvenir Glamour"},
    {42,  "Spectre"},
    {43,  "Contagion"},
    {44,  "Follow Me"},
    {45,  "Nocturne"},
    {46,  "Prismatica"},
    {47,  "Artifice"},
};

// Category groupings for the UI tabs (keyed by defindex).
inline const std::vector<Weapon*>& Rifles() {
    static std::vector<Weapon*> v{ &kAK47, &kM4A4, &kM4A1S, &kGalil, &kFAMAS };
    return v;
}
inline const std::vector<Weapon*>& Snipers() {
    static std::vector<Weapon*> v{ &kAWP, &kSSG08, &kSG553 };
    return v;
}
inline const std::vector<Weapon*>& Pistols() {
    static std::vector<Weapon*> v{ &kDesertEagle, &kGlock, &kUSP, &kP250, &kFiveSeven, &kTec9 };
    return v;
}
inline const std::vector<Weapon*>& SMGs() {
    static std::vector<Weapon*> v{ &kMP9, &kMAC10, &kMP7, &kMP5SD, &kP90, &kUMP };
    return v;
}
inline const std::vector<Weapon*>& Heavy() {
    static std::vector<Weapon*> v{ &kNova, &kXM1014, &kMAG7, &kSawedOff };
    return v;
}

// Lookup a weapon definition by defindex (returns nullptr if unknown).
inline Weapon* FindByDefindex(uint32_t defindex) {
    static std::map<uint32_t, Weapon*> map;
    if (map.empty()) {
        for (auto w : Rifles())  map[w->defindex] = w;
        for (auto w : Snipers()) map[w->defindex] = w;
        for (auto w : Pistols()) map[w->defindex] = w;
        for (auto w : SMGs())    map[w->defindex] = w;
        for (auto w : Heavy())   map[w->defindex] = w;
    }
    auto it = map.find(defindex);
    return it == map.end() ? nullptr : it->second;
}

} // namespace skindb
