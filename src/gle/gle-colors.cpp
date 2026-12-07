#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

#include "gle-colors.h"

namespace gle::colors {
    namespace {

    constexpr NamedColor kCanonical[]={
    {"ALICEBLUE",ALICEBLUE},
    {"ANTIQUEWHITE",ANTIQUEWHITE},
    {"AQUA",AQUA},
    {"AQUAMARINE",AQUAMARINE},
    {"AZURE",AZURE},
    {"BEIGE",BEIGE},
    {"BISQUE",BISQUE},
    {"BLACK",BLACK},
    {"BLANCHEDALMOND",BLANCHEDALMOND},
    {"BLUE",BLUE},
    {"BLUEVIOLET",BLUEVIOLET},
    {"BROWN",BROWN},
    {"BURLYWOOD",BURLYWOOD},
    {"CADETBLUE",CADETBLUE},
    {"CHARTREUSE",CHARTREUSE},
    {"CHOCOLATE",CHOCOLATE},
    {"CORAL",CORAL},
    {"CORNFLOWERBLUE",CORNFLOWERBLUE},
    {"CORNSILK",CORNSILK},
    {"CRIMSON",CRIMSON},
    {"CYAN",CYAN},
    {"DARKBLUE",DARKBLUE},
    {"DARKCYAN",DARKCYAN},
    {"DARKGOLDENROD",DARKGOLDENROD},
    {"DARKGRAY",DARKGRAY},
    {"DARKGREEN",DARKGREEN},
    {"DARKGREY",DARKGREY},
    {"DARKKHAKI",DARKKHAKI},
    {"DARKMAGENTA",DARKMAGENTA},
    {"DARKOLIVEGREEN",DARKOLIVEGREEN},
    {"DARKORANGE",DARKORANGE},
    {"DARKORCHID",DARKORCHID},
    {"DARKRED",DARKRED},
    {"DARKSALMON",DARKSALMON},
    {"DARKSEAGREEN",DARKSEAGREEN},
    {"DARKSLATEBLUE",DARKSLATEBLUE},
    {"DARKSLATEGRAY",DARKSLATEGRAY},
    {"DARKSLATEGREY",DARKSLATEGREY},
    {"DARKTURQUOISE",DARKTURQUOISE},
    {"DARKVIOLET",DARKVIOLET},
    {"DEEPPINK",DEEPPINK},
    {"DEEPSKYBLUE",DEEPSKYBLUE},
    {"DIMGRAY",DIMGRAY},
    {"DIMGREY",DIMGREY},
    {"DODGERBLUE",DODGERBLUE},
    {"FIREBRICK",FIREBRICK},
    {"FLORALWHITE",FLORALWHITE},
    {"FORESTGREEN",FORESTGREEN},
    {"FUCHSIA",FUCHSIA},
    {"GAINSBORO",GAINSBORO},
    {"GHOSTWHITE",GHOSTWHITE},
    {"GOLD",GOLD},
    {"GOLDENROD",GOLDENROD},
    {"GRAY",GRAY},
    {"GRAY1",GRAY1},
    {"GRAY10",GRAY10},
    {"GRAY20",GRAY20},
    {"GRAY30",GRAY30},
    {"GRAY40",GRAY40},
    {"GRAY5",GRAY5},
    {"GRAY50",GRAY50},
    {"GRAY60",GRAY60},
    {"GRAY70",GRAY70},
    {"GRAY80",GRAY80},
    {"GRAY90",GRAY90},
    {"GREEN",GREEN},
    {"GREENYELLOW",GREENYELLOW},
    {"GREY",GREY},
    {"HONEYDEW",HONEYDEW},
    {"HOTPINK",HOTPINK},
    {"INDIANRED",INDIANRED},
    {"INDIGO",INDIGO},
    {"IVORY",IVORY},
    {"KHAKI",KHAKI},
    {"LAVENDER",LAVENDER},
    {"LAVENDERBLUSH",LAVENDERBLUSH},
    {"LAWNGREEN",LAWNGREEN},
    {"LEMONCHIFFON",LEMONCHIFFON},
    {"LIGHTBLUE",LIGHTBLUE},
    {"LIGHTCORAL",LIGHTCORAL},
    {"LIGHTCYAN",LIGHTCYAN},
    {"LIGHTGOLDENRODYELLOW",LIGHTGOLDENRODYELLOW},
    {"LIGHTGRAY",LIGHTGRAY},
    {"LIGHTGREEN",LIGHTGREEN},
    {"LIGHTGREY",LIGHTGREY},
    {"LIGHTPINK",LIGHTPINK},
    {"LIGHTSALMON",LIGHTSALMON},
    {"LIGHTSEAGREEN",LIGHTSEAGREEN},
    {"LIGHTSKYBLUE",LIGHTSKYBLUE},
    {"LIGHTSLATEGRAY",LIGHTSLATEGRAY},
    {"LIGHTSLATEGREY",LIGHTSLATEGREY},
    {"LIGHTSTEELBLUE",LIGHTSTEELBLUE},
    {"LIGHTYELLOW",LIGHTYELLOW},
    {"LIME",LIME},
    {"LIMEGREEN",LIMEGREEN},
    {"LINEN",LINEN},
    {"MAGENTA",MAGENTA},
    {"MAROON",MAROON},
    {"MEDIUMAQUAMARINE",MEDIUMAQUAMARINE},
    {"MEDIUMBLUE",MEDIUMBLUE},
    {"MEDIUMORCHID",MEDIUMORCHID},
    {"MEDIUMPURPLE",MEDIUMPURPLE},
    {"MEDIUMSEAGREEN",MEDIUMSEAGREEN},
    {"MEDIUMSLATEBLUE",MEDIUMSLATEBLUE},
    {"MEDIUMSPRINGGREEN",MEDIUMSPRINGGREEN},
    {"MEDIUMTURQUOISE",MEDIUMTURQUOISE},
    {"MEDIUMVIOLETRED",MEDIUMVIOLETRED},
    {"MIDNIGHTBLUE",MIDNIGHTBLUE},
    {"MINTCREAM",MINTCREAM},
    {"MISTYROSE",MISTYROSE},
    {"MOCCASIN",MOCCASIN},
    {"NAVAJOWHITE",NAVAJOWHITE},
    {"NAVY",NAVY},
    {"OLDLACE",OLDLACE},
    {"OLIVE",OLIVE},
    {"OLIVEDRAB",OLIVEDRAB},
    {"ORANGE",ORANGE},
    {"ORANGERED",ORANGERED},
    {"ORCHID",ORCHID},
    {"PALEGOLDENROD",PALEGOLDENROD},
    {"PALEGREEN",PALEGREEN},
    {"PALETURQUOISE",PALETURQUOISE},
    {"PALEVIOLETRED",PALEVIOLETRED},
    {"PAPAYAWHIP",PAPAYAWHIP},
    {"PEACHPUFF",PEACHPUFF},
    {"PERU",PERU},
    {"PINK",PINK},
    {"PLUM",PLUM},
    {"POWDERBLUE",POWDERBLUE},
    {"PURPLE",PURPLE},
    {"REBECCAPURPLE",REBECCAPURPLE},
    {"RED",RED},
    {"ROSYBROWN",ROSYBROWN},
    {"ROYALBLUE",ROYALBLUE},
    {"SADDLEBROWN",SADDLEBROWN},
    {"SALMON",SALMON},
    {"SANDYBROWN",SANDYBROWN},
    {"SEAGREEN",SEAGREEN},
    {"SEASHELL",SEASHELL},
    {"SIENNA",SIENNA},
    {"SILVER",SILVER},
    {"SKYBLUE",SKYBLUE},
    {"SLATEBLUE",SLATEBLUE},
    {"SLATEGRAY",SLATEGRAY},
    {"SLATEGREY",SLATEGREY},
    {"SNOW",SNOW},
    {"SPRINGGREEN",SPRINGGREEN},
    {"STEELBLUE",STEELBLUE},
    {"TAN",TAN},
    {"TEAL",TEAL},
    {"THISTLE",THISTLE},
    {"TOMATO",TOMATO},
    {"TURQUOISE",TURQUOISE},
    {"VIOLET",VIOLET},
    {"WHEAT",WHEAT},
    {"WHITE",WHITE},
    {"WHITESMOKE",WHITESMOKE},
    {"YELLOW",YELLOW},
    {"YELLOWGREEN",YELLOWGREEN}
};
constexpr NamedColor kLegacy[]={
    {"BAKERS_CHOCOLATE",BAKERS_CHOCOLATE},
    {"BLUE_VIOLET",BLUE_VIOLET},
    {"BRASS",BRASS},
    {"BRIGHT_GOLD",BRIGHT_GOLD},
    {"BRONZE",BRONZE},
    {"BRONZE_II",BRONZE_II},
    {"BROWN_WEB",BROWN_WEB},
    {"CADET_BLUE",CADET_BLUE},
    {"COOL_COPPER",COOL_COPPER},
    {"COPPER",COPPER},
    {"CORN_FLOWER_BLUE",CORN_FLOWER_BLUE},
    {"DARK_BROWN",DARK_BROWN},
    {"DARK_GREEN",DARK_GREEN},
    {"DARK_GREEN_COPPER",DARK_GREEN_COPPER},
    {"DARK_OLIVE_GREEN",DARK_OLIVE_GREEN},
    {"DARK_ORCHID",DARK_ORCHID},
    {"DARK_PURPLE",DARK_PURPLE},
    {"DARK_SLATE_BLUE",DARK_SLATE_BLUE},
    {"DARK_SLATE_GRAY",DARK_SLATE_GRAY},
    {"DARK_SLATE_GREY",DARK_SLATE_GREY},
    {"DARK_TAN",DARK_TAN},
    {"DARK_TURQUOISE",DARK_TURQUOISE},
    {"DARK_WOOD",DARK_WOOD},
    {"DIM_GRAY",DIM_GRAY},
    {"DIM_GREY",DIM_GREY},
    {"DUSTY_ROSE",DUSTY_ROSE},
    {"FELDSPAR",FELDSPAR},
    {"FOREST_GREEN",FOREST_GREEN},
    {"FOREST_GREEN_WEB",FOREST_GREEN_WEB},
    {"GRAY_WEB",GRAY_WEB},
    {"GREEN_COPPER",GREEN_COPPER},
    {"GREEN_YELLOW",GREEN_YELLOW},
    {"GREY1",GREY1},
    {"GREY10",GREY10},
    {"GREY20",GREY20},
    {"GREY30",GREY30},
    {"GREY40",GREY40},
    {"GREY5",GREY5},
    {"GREY50",GREY50},
    {"GREY60",GREY60},
    {"GREY70",GREY70},
    {"GREY80",GREY80},
    {"GREY90",GREY90},
    {"GREY_WEB",GREY_WEB},
    {"HUNTER_GREEN",HUNTER_GREEN},
    {"INDIAN_RED",INDIAN_RED},
    {"LAWN_GREEN",LAWN_GREEN},
    {"LIGHT_BLUE",LIGHT_BLUE},
    {"LIGHT_GRAY",LIGHT_GRAY},
    {"LIGHT_GREY",LIGHT_GREY},
    {"LIGHT_STEEL_BLUE",LIGHT_STEEL_BLUE},
    {"LIGHT_WOOD",LIGHT_WOOD},
    {"LIME_GREEN",LIME_GREEN},
    {"MANDARIAN_ORANGE",MANDARIAN_ORANGE},
    {"MAROON_WEB",MAROON_WEB},
    {"MEDIUM_AQUAMARINE",MEDIUM_AQUAMARINE},
    {"MEDIUM_BLUE",MEDIUM_BLUE},
    {"MEDIUM_FOREST_GREEN",MEDIUM_FOREST_GREEN},
    {"MEDIUM_GOLDENROD",MEDIUM_GOLDENROD},
    {"MEDIUM_ORCHID",MEDIUM_ORCHID},
    {"MEDIUM_SEA_GREEN",MEDIUM_SEA_GREEN},
    {"MEDIUM_SLATE_BLUE",MEDIUM_SLATE_BLUE},
    {"MEDIUM_SPRING_GREEN",MEDIUM_SPRING_GREEN},
    {"MEDIUM_TURQUOISE",MEDIUM_TURQUOISE},
    {"MEDIUM_VIOLET_RED",MEDIUM_VIOLET_RED},
    {"MEDIUM_WOOD",MEDIUM_WOOD},
    {"MIDNIGHT_BLUE",MIDNIGHT_BLUE},
    {"NAVY_BLUE",NAVY_BLUE},
    {"NEON_BLUE",NEON_BLUE},
    {"NEON_PINK",NEON_PINK},
    {"NEW_MIDNIGHT_BLUE",NEW_MIDNIGHT_BLUE},
    {"NEW_TAN",NEW_TAN},
    {"OLD_GOLD",OLD_GOLD},
    {"ORANGE_RED",ORANGE_RED},
    {"ORANGE_WEB",ORANGE_WEB},
    {"PALE_GREEN",PALE_GREEN},
    {"PINK_WEB",PINK_WEB},
    {"QUARTZ",QUARTZ},
    {"RICH_BLUE",RICH_BLUE},
    {"SCARLET",SCARLET},
    {"SEA_GREEN",SEA_GREEN},
    {"SEMI_SWEET_CHOCOLATE",SEMI_SWEET_CHOCOLATE},
    {"SILVER_WEB",SILVER_WEB},
    {"SKY_BLUE",SKY_BLUE},
    {"SLATE_BLUE",SLATE_BLUE},
    {"SPICY_PINK",SPICY_PINK},
    {"SPRING_GREEN",SPRING_GREEN},
    {"STEEL_BLUE",STEEL_BLUE},
    {"SUMMER_SKY",SUMMER_SKY},
    {"TAN_COLOR",TAN_COLOR},
    {"VERY_DARK_BROWN",VERY_DARK_BROWN},
    {"VERY_LIGHT_GRAY",VERY_LIGHT_GRAY},
    {"VERY_LIGHT_GREY",VERY_LIGHT_GREY},
    {"VIOLET_RED",VIOLET_RED},
    {"VIOLET_WEB",VIOLET_WEB},
    {"YELLOW_GREEN",YELLOW_GREEN}
};
struct Stop{double position;Color color;};
constexpr std::array<Stop,5> kVerdigris{{
    {0.0000,{0,30,25,255}},
    {0.2500,{0,80,70,255}},
    {0.5000,{67,145,132,255}},
    {0.7500,{120,190,170,255}},
    {1.0000,{225,245,235,255}}
}};
constexpr std::array<Stop,6> kThermal{{
    {0.0000,{0,0,0,255}},
    {0.2000,{0,0,255,255}},
    {0.4000,{0,255,255,255}},
    {0.6000,{0,255,0,255}},
    {0.8000,{255,255,0,255}},
    {1.0000,{255,0,0,255}}
}};
constexpr std::array<Stop,2> kCool{{
    {0.0000,{0,255,255,255}},
    {1.0000,{255,0,255,255}}
}};
constexpr std::array<Stop,6> kRainbow{{
    {0.0000,{148,0,211,255}},
    {0.2000,{0,0,255,255}},
    {0.4000,{0,255,255,255}},
    {0.6000,{0,255,0,255}},
    {0.8000,{255,255,0,255}},
    {1.0000,{255,0,0,255}}
}};
constexpr std::array<Stop,3> kBlueWhiteRed{{
    {0.0000,{0,0,255,255}},
    {0.5000,{255,255,255,255}},
    {1.0000,{255,0,0,255}}
}};
constexpr std::array<Stop,3> kRedWhiteBlue{{
    {0.0000,{255,0,0,255}},
    {0.5000,{255,255,255,255}},
    {1.0000,{0,0,255,255}}
}};
constexpr std::array<Stop,17> kViridis{{
    {0.0000,{68,1,84,255}},
    {0.0625,{72,24,106,255}},
    {0.1250,{71,45,123,255}},
    {0.1875,{66,64,134,255}},
    {0.2500,{59,82,139,255}},
    {0.3125,{51,99,141,255}},
    {0.3750,{44,114,142,255}},
    {0.4375,{38,130,142,255}},
    {0.5000,{33,145,140,255}},
    {0.5625,{31,160,136,255}},
    {0.6250,{40,174,128,255}},
    {0.6875,{63,188,115,255}},
    {0.7500,{94,201,98,255}},
    {0.8125,{132,212,75,255}},
    {0.8750,{173,220,48,255}},
    {0.9375,{216,226,25,255}},
    {1.0000,{253,231,37,255}}
}};
constexpr std::array<Stop,17> kPlasma{{
    {0.0000,{13,8,135,255}},
    {0.0625,{49,5,151,255}},
    {0.1250,{76,2,161,255}},
    {0.1875,{102,0,167,255}},
    {0.2500,{126,3,168,255}},
    {0.3125,{149,17,161,255}},
    {0.3750,{170,35,149,255}},
    {0.4375,{188,53,135,255}},
    {0.5000,{204,71,120,255}},
    {0.5625,{218,90,106,255}},
    {0.6250,{230,108,92,255}},
    {0.6875,{240,128,78,255}},
    {0.7500,{248,149,64,255}},
    {0.8125,{253,172,51,255}},
    {0.8750,{253,197,39,255}},
    {0.9375,{248,223,37,255}},
    {1.0000,{240,249,33,255}}
}};
constexpr std::array<Stop,17> kInferno{{
    {0.0000,{0,0,4,255}},
    {0.0625,{11,7,36,255}},
    {0.1250,{33,12,74,255}},
    {0.1875,{61,9,101,255}},
    {0.2500,{87,16,110,255}},
    {0.3125,{113,25,110,255}},
    {0.3750,{138,34,106,255}},
    {0.4375,{163,44,97,255}},
    {0.5000,{188,55,84,255}},
    {0.5625,{210,70,68,255}},
    {0.6250,{228,90,49,255}},
    {0.6875,{241,115,29,255}},
    {0.7500,{249,142,9,255}},
    {0.8125,{252,172,17,255}},
    {0.8750,{249,203,53,255}},
    {0.9375,{242,234,105,255}},
    {1.0000,{252,255,164,255}}
}};
constexpr std::array<Stop,17> kMagma{{
    {0.0000,{0,0,4,255}},
    {0.0625,{10,8,34,255}},
    {0.1250,{29,17,71,255}},
    {0.1875,{54,16,107,255}},
    {0.2500,{81,18,124,255}},
    {0.3125,{106,28,129,255}},
    {0.3750,{131,38,129,255}},
    {0.4375,{156,46,127,255}},
    {0.5000,{183,55,121,255}},
    {0.5625,{208,65,111,255}},
    {0.6250,{231,82,99,255}},
    {0.6875,{245,107,92,255}},
    {0.7500,{252,137,97,255}},
    {0.8125,{254,167,114,255}},
    {0.8750,{254,196,136,255}},
    {0.9375,{253,226,163,255}},
    {1.0000,{252,253,191,255}}
}};
constexpr std::array<Stop,17> kCividis{{
    {0.0000,{0,34,78,255}},
    {0.0625,{0,46,106,255}},
    {0.1250,{26,56,111,255}},
    {0.1875,{50,67,109,255}},
    {0.2500,{67,78,108,255}},
    {0.3125,{83,90,109,255}},
    {0.3750,{97,101,111,255}},
    {0.4375,{111,112,115,255}},
    {0.5000,{125,124,120,255}},
    {0.5625,{140,136,120,255}},
    {0.6250,{155,148,118,255}},
    {0.6875,{171,160,114,255}},
    {0.7500,{188,174,108,255}},
    {0.8125,{205,187,99,255}},
    {0.8750,{222,201,88,255}},
    {0.9375,{240,216,70,255}},
    {1.0000,{254,232,56,255}}
}};
constexpr std::array<Stop,17> kTurbo{{
    {0.0000,{48,18,59,255}},
    {0.0625,{64,64,162,255}},
    {0.1250,{70,107,227,255}},
    {0.1875,{66,148,255,255}},
    {0.2500,{40,188,235,255}},
    {0.3125,{24,221,194,255}},
    {0.3750,{50,242,152,255}},
    {0.4375,{109,254,98,255}},
    {0.5000,{164,252,60,255}},
    {0.5625,{205,236,52,255}},
    {0.6250,{238,207,58,255}},
    {0.6875,{253,172,52,255}},
    {0.7500,{251,126,33,255}},
    {0.8125,{235,80,14,255}},
    {0.8750,{208,47,5,255}},
    {0.9375,{169,22,1,255}},
    {1.0000,{122,4,3,255}}
}};
constexpr std::array<Stop,17> kCoolwarm{{
    {0.0000,{59,76,192,255}},
    {0.0625,{78,104,216,255}},
    {0.1250,{98,130,234,255}},
    {0.1875,{119,154,247,255}},
    {0.2500,{141,176,254,255}},
    {0.3125,{163,194,254,255}},
    {0.3750,{185,208,249,255}},
    {0.4375,{204,217,237,255}},
    {0.5000,{221,220,220,255}},
    {0.5625,{236,211,197,255}},
    {0.6250,{245,196,172,255}},
    {0.6875,{247,176,147,255}},
    {0.7500,{244,152,122,255}},
    {0.8125,{235,125,98,255}},
    {0.8750,{221,95,75,255}},
    {0.9375,{202,59,55,255}},
    {1.0000,{180,4,38,255}}
}};
constexpr std::array<Stop,17> kSpectral{{
    {0.0000,{158,1,66,255}},
    {0.0625,{193,39,74,255}},
    {0.1250,{221,74,76,255}},
    {0.1875,{240,103,68,255}},
    {0.2500,{249,142,82,255}},
    {0.3125,{253,181,103,255}},
    {0.3750,{254,212,129,255}},
    {0.4375,{254,236,159,255}},
    {0.5000,{255,255,190,255}},
    {0.5625,{239,249,166,255}},
    {0.6250,{214,238,155,255}},
    {0.6875,{177,223,163,255}},
    {0.7500,{134,207,165,255}},
    {0.8125,{94,185,169,255}},
    {0.8750,{61,149,184,255}},
    {0.9375,{68,113,178,255}},
    {1.0000,{94,79,162,255}}
}};
constexpr std::array<Stop,17> kTwilight{{
    {0.0000,{226,217,226,255}},
    {0.0625,{196,206,212,255}},
    {0.1250,{149,181,199,255}},
    {0.1875,{114,151,193,255}},
    {0.2500,{98,118,186,255}},
    {0.3125,{94,81,173,255}},
    {0.3750,{89,42,143,255}},
    {0.4375,{69,19,92,255}},
    {0.5000,{47,20,54,255}},
    {0.5625,{74,19,66,255}},
    {0.6250,{116,30,79,255}},
    {0.6875,{152,53,80,255}},
    {0.7500,{178,86,82,255}},
    {0.8125,{194,124,99,255}},
    {0.8750,{204,163,137,255}},
    {0.9375,{216,199,190,255}},
    {1.0000,{226,217,226,255}}
}};

constexpr std::array<Stop, 11> kDavos = {{
    {0.00, { 44,  26,  76, 255}},
    {0.10, { 40,  59, 110, 255}},
    {0.20, { 42,  94, 151, 255}},
    {0.30, { 68, 117, 193, 255}},
    {0.40, { 96, 137, 190, 255}},
    {0.50, {125, 156, 181, 255}},
    {0.60, {155, 175, 172, 255}},
    {0.70, {186, 196, 163, 255}},
    {0.80, {215, 217, 161, 255}},
    {0.90, {237, 236, 206, 255}},
    {1.00, {255, 255, 255, 255}}
}};

constexpr std::array<Stop, 11> kDevon = {{
    {0.00, { 43,  26,  76, 255}},
    {0.10, { 41,  50, 101, 255}},
    {0.20, { 38,  76, 127, 255}},
    {0.30, { 46,  98, 159, 255}},
    {0.40, { 68, 117, 195, 255}},
    {0.50, {121, 140, 219, 255}},
    {0.60, {166, 162, 236, 255}},
    {0.70, {190, 184, 242, 255}},
    {0.80, {211, 207, 246, 255}},
    {0.90, {233, 231, 250, 255}},
    {1.00, {255, 255, 255, 255}}
}};

constexpr std::array<Stop, 11> kOslo = {{
    {0.00, {  0,   1,   0, 255}},
    {0.10, { 11,  25,  39, 255}},
    {0.20, { 17,  48,  77, 255}},
    {0.30, { 27,  73, 117, 255}},
    {0.40, { 46,  98, 160, 255}},
    {0.50, { 78, 125, 199, 255}},
    {0.60, {111, 146, 202, 255}},
    {0.70, {144, 166, 201, 255}},
    {0.80, {176, 185, 200, 255}},
    {0.90, {215, 215, 216, 255}},
    {1.00, {255, 255, 255, 255}}
}};

struct ScaleEntry {
    std::string_view name;
    ColorScale scale;
};

constexpr std::array<ScaleEntry, 26> kColorScales = {{
    {"GRAY",           ColorScale::Gray},
    {"GREY",           ColorScale::Gray},
    {"RED",            ColorScale::Red},
    {"GREEN",          ColorScale::Green},
    {"BLUE",           ColorScale::Blue},
    {"CYAN",           ColorScale::Cyan},
    {"MAGENTA",        ColorScale::Magenta},
    {"YELLOW",         ColorScale::Yellow},
    {"VERDIGRIS",      ColorScale::Verdigris},
    {"THERMAL",        ColorScale::Thermal},
    {"COOL",           ColorScale::Cool},
    {"RAINBOW",        ColorScale::Rainbow},
    {"VIRIDIS",        ColorScale::Viridis},
    {"PLASMA",         ColorScale::Plasma},
    {"INFERNO",        ColorScale::Inferno},
    {"MAGMA",          ColorScale::Magma},
    {"CIVIDIS",        ColorScale::Cividis},
    {"TURBO",          ColorScale::Turbo},
    {"COOLWARM",       ColorScale::Coolwarm},
    {"SPECTRAL",       ColorScale::Spectral},
    {"TWILIGHT",       ColorScale::Twilight},
    {"BLUE_WHITE_RED", ColorScale::BlueWhiteRed},
    {"RED_WHITE_BLUE", ColorScale::RedWhiteBlue},
    {"DAVOS",          ColorScale::Davos},
    {"DEVON",          ColorScale::Devon},
    {"OSLO",           ColorScale::Oslo}
}};

std::string norm(std::string_view str)
{
    std::string result;
    result.reserve(str.size());

    for (unsigned char ch : str) {
        if (ch == '-' || ch == ' ') {
            ch = '_';
        }

        result.push_back(
            static_cast<char>(std::toupper(ch))
        );
    }

    return result;
}

double unit(double value) noexcept
{
    return std::isnan(value)
        ? 0.0
        : std::clamp(value, 0.0, 1.0);
}

std::uint8_t lc(
    std::uint8_t a,
    std::uint8_t b,
    double t) noexcept
{
    return static_cast<std::uint8_t>(
        std::lround(
            a + t * (int(b) - int(a))
        )
    );
}

template<std::size_t N>
Color sample(
    const std::array<Stop, N>& stops,
    double value) noexcept
{
    const double t = unit(value);

    if (t <= stops.front().position) {
        return stops.front().color;
    }

    if (t >= stops.back().position) {
        return stops.back().color;
    }

    for (std::size_t i = 1; i < N; ++i) {
        if (t <= stops[i].position) {
            const auto& a = stops[i - 1];
            const auto& b = stops[i];

            return colorLerp(
                a.color,
                b.color,
                (t - a.position) /
                    (b.position - a.position)
            );
        }
    }

    return stops.back().color;
}
} // namespace

const NamedColor* canonicalColors() noexcept
{
    return kCanonical;
}

std::size_t canonicalColorCount() noexcept
{
    return std::size(kCanonical);
}

const NamedColor* legacyColors() noexcept
{
    return kLegacy;
}

std::size_t legacyColorCount() noexcept
{
    return std::size(kLegacy);
}

std::optional<PackedColor> findColor(std::string_view name) noexcept
{
    const auto key = norm(name);

    for (const auto& entry : kCanonical) {
        if (entry.name == key) {
            return entry.value;
        }
    }

    for (const auto& entry : kLegacy) {
        if (entry.name == key) {
            return entry.value;
        }
    }

    return std::nullopt;
}

Color colorLerp(
    Color a,
    Color b,
    double value) noexcept
{
    const double t = unit(value);

    return {
        lc(a.red,   b.red,   t),
        lc(a.green, b.green, t),
        lc(a.blue,  b.blue,  t),
        lc(a.alpha, b.alpha, t)
    };
}

PackedColor colorLerp(
    PackedColor a,
    PackedColor b,
    double value) noexcept
{
    return pack(
        colorLerp(
            unpack(a),
            unpack(b),
            value
        )
    );
}

Color colorScale(
    Color a,
    Color b,
    double value) noexcept
{
    return colorLerp(a, b, value);
}

PackedColor colorScale(
    PackedColor a,
    PackedColor b,
    double value) noexcept
{
    return colorLerp(a, b, value);
}

std::optional<ColorScale> parseColorScale(
    std::string_view name) noexcept
{
    const auto key = norm(name);

    for (const auto& entry : kColorScales) {
        if (entry.name == key) {
            return entry.scale;
        }
    }

    return std::nullopt;
}

std::string_view colorScaleName(ColorScale scale) noexcept
{
    for (const auto& entry : kColorScales) {
        if (entry.scale == scale) {
            return entry.name;
        }
    }
    return {};
}

Color colorScale(ColorScale scale, double value) noexcept
{
    const double t = unit(value);
    auto monochrome = [t](Color end) {
        return colorLerp(
            {0, 0, 0, 255},
            end,
            t
        );
    };
    switch (scale) {
    case ColorScale::Gray:
        return monochrome({255, 255, 255, 255});
    case ColorScale::Red:
        return monochrome({255, 0, 0, 255});
    case ColorScale::Green:
        return monochrome({0, 255, 0, 255});
    case ColorScale::Blue:
        return monochrome({0, 0, 255, 255});
    case ColorScale::Cyan:
        return monochrome({0, 255, 255, 255});
    case ColorScale::Magenta:
        return monochrome({255, 0, 255, 255});
    case ColorScale::Yellow:
        return monochrome({255, 255, 0, 255});
    case ColorScale::Verdigris:
        return sample(kVerdigris, t);
    case ColorScale::Thermal:
        return sample(kThermal, t);
    case ColorScale::Cool:
        return sample(kCool, t);
    case ColorScale::Rainbow:
        return sample(kRainbow, t);
    case ColorScale::Viridis:
        return sample(kViridis, t);
    case ColorScale::Plasma:
        return sample(kPlasma, t);
    case ColorScale::Inferno:
        return sample(kInferno, t);
    case ColorScale::Magma:
        return sample(kMagma, t);
    case ColorScale::Cividis:
        return sample(kCividis, t);
    case ColorScale::Turbo:
        return sample(kTurbo, t);
    case ColorScale::Coolwarm:
        return sample(kCoolwarm, t);
    case ColorScale::Spectral:
        return sample(kSpectral, t);
    case ColorScale::Twilight:
        return sample(kTwilight, t);
    case ColorScale::BlueWhiteRed:
        return sample(kBlueWhiteRed, t);
    case ColorScale::RedWhiteBlue:
        return sample(kRedWhiteBlue, t);
    case ColorScale::Davos:
        return sample(kDavos, t);
    case ColorScale::Devon:
        return sample(kDevon, t);
    case ColorScale::Oslo:
        return sample(kOslo, t);
    }
    return {};
}

std::optional<Color> colorScale(std::string_view name, double value) noexcept
{
    auto key = norm(name);

    const bool reverse =
        key.size() > 2 &&
        key.compare(key.size() - 2, 2, "_R") == 0;

    if (reverse) {
        key.resize(key.size() - 2);
    }
    const auto scale = parseColorScale(key);
    if (!scale) {
        return std::nullopt;
    }
    return colorScale(
        *scale,
        reverse ? 1.0 - unit(value) : value
    );
}


namespace ansi {

std::string ansiCode(std::string_view code)
{
#ifdef NO_CONSOLE_COLORS
    return {};
#else
    return "\x1b[" + std::string(code) + "m";
#endif
}

std::string ansiCode(int code)
{
    return ansiCode(std::to_string(code));
}

std::string style(Style style)
{
    return ansiCode(static_cast<int>(style));
}

std::string foreground(BasicColor color, bool bright)
{
    return ansiCode(
        (bright ? 90 : 30) +
        static_cast<int>(color)
    );
}

std::string background(BasicColor color, bool bright)
{
    return ansiCode(
        (bright ? 100 : 40) +
        static_cast<int>(color)
    );
}

std::string foreground256(std::uint8_t index)
{
    return ansiCode(
        "38;5;" + std::to_string(index)
    );
}

std::string background256(std::uint8_t index)
{
    return ansiCode(
        "48;5;" + std::to_string(index)
    );
}

std::string foreground(Color color)
{
    return ansiCode(
        "38;2;" +
        std::to_string(color.red) + ";" +
        std::to_string(color.green) + ";" +
        std::to_string(color.blue)
    );
}

std::string background(Color color)
{
    return ansiCode(
        "48;2;" +
        std::to_string(color.red) + ";" +
        std::to_string(color.green) + ";" +
        std::to_string(color.blue)
    );
}

std::string foreground(PackedColor color)
{
    return foreground(unpack(color));
}

std::string background(PackedColor color)
{
    return background(unpack(color));
}

std::optional<std::string> foreground(std::string_view name)
{
    const auto color = findColor(name);

    if (!color) {
        return std::nullopt;
    }

    return foreground(*color);
}

std::optional<std::string> background(std::string_view name)
{
    const auto color = findColor(name);
    if (!color) {
        return std::nullopt;
    }
    return background(*color);
}

std::string paint(std::string_view text,std::string_view color,bool reset)
{
    if (color.empty()) {
        return std::string(text);
    }
    return std::string(color) +
           std::string(text) +
           (reset ? std::string(RESET) : std::string());
}

std::string paint(std::string_view text, PackedColor color, bool reset)
{
    return paint(text, foreground(color), reset);
}

std::string colorInputFile(std::string_view text)
{
    return paint(text, semantic::INPUT_FILE);
}

std::string colorOutputFile(std::string_view text)
{
    return paint(text, semantic::OUTPUT_FILE);
}

std::string colorGLECode(std::string_view text)
{
    return paint(text, semantic::GLE_CODE);
}

std::string colorLineNumber(int line)
{
    return paint(
        std::to_string(line),
        semantic::LINE_NUMBER
    );
}

std::string colorErrorMessage(std::string_view text)
{
    return paint(text, semantic::ERROR_MESSAGE);
}

std::string colorWarningMessage(std::string_view text)
{
    return paint(text, semantic::WARNING_MESSAGE);
}

std::string gleLogo(bool color)
{
    if (!color)
        return "GLE";

    return foreground(gle::colors::RED) +
           "G" +
           foreground(gle::colors::LIMEGREEN) +
           "L" +
           foreground(gle::colors::DODGERBLUE) +
           "E" +
           std::string(RESET);
}

} // namespace ansi

std::string AlignedPrint::operator()(
    std::string_view column1,
    std::string_view column2) const
{
    std::ostringstream out;

    std::string s = m_separator;
    if (!s.empty())
        s += " ";

    if (m_color)
        out << m_color1;

    out << std::left
        << std::setw(static_cast<int>(m_width))
        << column1;

    if (m_color)
        out << ansi::RESET;

    out << s;

    if (m_color)
        out << m_color2;

    out << column2;

    if (m_color)
        out << ansi::RESET;

    return out.str();
}

void AlignedPrint::print(
    std::string_view column1,
    std::string_view column2,
    std::ostream& out
) const
{
    print(column1, column2, m_skipEmpty, out);
}

void AlignedPrint::print(
    std::string_view column1,
    std::string_view column2,
    bool skipEmpty,
    std::ostream& out
) const
{
    // cna override class setting
    if (skipEmpty && column2.empty())
        return;

    // - does not override class setting
    //if ((m_skipEmpty || skipEmpty) && column2.empty())
    //    return;

    out << (*this)(column1, column2) << '\n';
}

std::string AlignedHeading::operator()(std::string_view heading) const
{
    std::string text = " ";
    text += heading;
    text += " ";

    const size_t padding =
        m_width > text.size() ? m_width - text.size() : 0;

    const size_t left = padding / 2;
    const size_t right = padding - left;

    std::string result = m_color;
    result += std::string(left, m_fill);
    result += text;
    result += std::string(right, m_fill);
    result += ansi::RESET;

    return result;
}

static_assert(AQUA==CYAN);
static_assert(FUCHSIA==MAGENTA);
static_assert(GRAY==GREY);

} // namespace gle::colors