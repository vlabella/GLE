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
    {"ALICEBLUE",GLE_COLOR_ALICEBLUE},
    {"ANTIQUEWHITE",GLE_COLOR_ANTIQUEWHITE},
    {"AQUA",GLE_COLOR_AQUA},
    {"AQUAMARINE",GLE_COLOR_AQUAMARINE},
    {"AZURE",GLE_COLOR_AZURE},
    {"BEIGE",GLE_COLOR_BEIGE},
    {"BISQUE",GLE_COLOR_BISQUE},
    {"BLACK",GLE_COLOR_BLACK},
    {"BLANCHEDALMOND",GLE_COLOR_BLANCHEDALMOND},
    {"BLUE",GLE_COLOR_BLUE},
    {"BLUEVIOLET",GLE_COLOR_BLUEVIOLET},
    {"BROWN",GLE_COLOR_BROWN},
    {"BURLYWOOD",GLE_COLOR_BURLYWOOD},
    {"CADETBLUE",GLE_COLOR_CADETBLUE},
    {"CHARTREUSE",GLE_COLOR_CHARTREUSE},
    {"CHOCOLATE",GLE_COLOR_CHOCOLATE},
    {"CORAL",GLE_COLOR_CORAL},
    {"CORNFLOWERBLUE",GLE_COLOR_CORNFLOWERBLUE},
    {"CORNSILK",GLE_COLOR_CORNSILK},
    {"CRIMSON",GLE_COLOR_CRIMSON},
    {"CYAN",GLE_COLOR_CYAN},
    {"DARKBLUE",GLE_COLOR_DARKBLUE},
    {"DARKCYAN",GLE_COLOR_DARKCYAN},
    {"DARKGOLDENROD",GLE_COLOR_DARKGOLDENROD},
    {"DARKGRAY",GLE_COLOR_DARKGRAY},
    {"DARKGREEN",GLE_COLOR_DARKGREEN},
    {"DARKGREY",GLE_COLOR_DARKGREY},
    {"DARKKHAKI",GLE_COLOR_DARKKHAKI},
    {"DARKMAGENTA",GLE_COLOR_DARKMAGENTA},
    {"DARKOLIVEGREEN",GLE_COLOR_DARKOLIVEGREEN},
    {"DARKORANGE",GLE_COLOR_DARKORANGE},
    {"DARKORCHID",GLE_COLOR_DARKORCHID},
    {"DARKRED",GLE_COLOR_DARKRED},
    {"DARKSALMON",GLE_COLOR_DARKSALMON},
    {"DARKSEAGREEN",GLE_COLOR_DARKSEAGREEN},
    {"DARKSLATEBLUE",GLE_COLOR_DARKSLATEBLUE},
    {"DARKSLATEGRAY",GLE_COLOR_DARKSLATEGRAY},
    {"DARKSLATEGREY",GLE_COLOR_DARKSLATEGREY},
    {"DARKTURQUOISE",GLE_COLOR_DARKTURQUOISE},
    {"DARKVIOLET",GLE_COLOR_DARKVIOLET},
    {"DEEPPINK",GLE_COLOR_DEEPPINK},
    {"DEEPSKYBLUE",GLE_COLOR_DEEPSKYBLUE},
    {"DIMGRAY",GLE_COLOR_DIMGRAY},
    {"DIMGREY",GLE_COLOR_DIMGREY},
    {"DODGERBLUE",GLE_COLOR_DODGERBLUE},
    {"FIREBRICK",GLE_COLOR_FIREBRICK},
    {"FLORALWHITE",GLE_COLOR_FLORALWHITE},
    {"FORESTGREEN",GLE_COLOR_FORESTGREEN},
    {"FUCHSIA",GLE_COLOR_FUCHSIA},
    {"GAINSBORO",GLE_COLOR_GAINSBORO},
    {"GHOSTWHITE",GLE_COLOR_GHOSTWHITE},
    {"GOLD",GLE_COLOR_GOLD},
    {"GOLDENROD",GLE_COLOR_GOLDENROD},
    {"GRAY",GLE_COLOR_GRAY},
    {"GRAY1",GLE_COLOR_GRAY1},
    {"GRAY10",GLE_COLOR_GRAY10},
    {"GRAY20",GLE_COLOR_GRAY20},
    {"GRAY30",GLE_COLOR_GRAY30},
    {"GRAY40",GLE_COLOR_GRAY40},
    {"GRAY5",GLE_COLOR_GRAY5},
    {"GRAY50",GLE_COLOR_GRAY50},
    {"GRAY60",GLE_COLOR_GRAY60},
    {"GRAY70",GLE_COLOR_GRAY70},
    {"GRAY80",GLE_COLOR_GRAY80},
    {"GRAY90",GLE_COLOR_GRAY90},
    {"GREEN",GLE_COLOR_GREEN},
    {"GREENYELLOW",GLE_COLOR_GREENYELLOW},
    {"GREY",GLE_COLOR_GREY},
    {"HONEYDEW",GLE_COLOR_HONEYDEW},
    {"HOTPINK",GLE_COLOR_HOTPINK},
    {"INDIANRED",GLE_COLOR_INDIANRED},
    {"INDIGO",GLE_COLOR_INDIGO},
    {"IVORY",GLE_COLOR_IVORY},
    {"KHAKI",GLE_COLOR_KHAKI},
    {"LAVENDER",GLE_COLOR_LAVENDER},
    {"LAVENDERBLUSH",GLE_COLOR_LAVENDERBLUSH},
    {"LAWNGREEN",GLE_COLOR_LAWNGREEN},
    {"LEMONCHIFFON",GLE_COLOR_LEMONCHIFFON},
    {"LIGHTBLUE",GLE_COLOR_LIGHTBLUE},
    {"LIGHTCORAL",GLE_COLOR_LIGHTCORAL},
    {"LIGHTCYAN",GLE_COLOR_LIGHTCYAN},
    {"LIGHTGOLDENRODYELLOW",GLE_COLOR_LIGHTGOLDENRODYELLOW},
    {"LIGHTGRAY",GLE_COLOR_LIGHTGRAY},
    {"LIGHTGREEN",GLE_COLOR_LIGHTGREEN},
    {"LIGHTGREY",GLE_COLOR_LIGHTGREY},
    {"LIGHTPINK",GLE_COLOR_LIGHTPINK},
    {"LIGHTSALMON",GLE_COLOR_LIGHTSALMON},
    {"LIGHTSEAGREEN",GLE_COLOR_LIGHTSEAGREEN},
    {"LIGHTSKYBLUE",GLE_COLOR_LIGHTSKYBLUE},
    {"LIGHTSLATEGRAY",GLE_COLOR_LIGHTSLATEGRAY},
    {"LIGHTSLATEGREY",GLE_COLOR_LIGHTSLATEGREY},
    {"LIGHTSTEELBLUE",GLE_COLOR_LIGHTSTEELBLUE},
    {"LIGHTYELLOW",GLE_COLOR_LIGHTYELLOW},
    {"LIME",GLE_COLOR_LIME},
    {"LIMEGREEN",GLE_COLOR_LIMEGREEN},
    {"LINEN",GLE_COLOR_LINEN},
    {"MAGENTA",GLE_COLOR_MAGENTA},
    {"MAROON",GLE_COLOR_MAROON},
    {"MEDIUMAQUAMARINE",GLE_COLOR_MEDIUMAQUAMARINE},
    {"MEDIUMBLUE",GLE_COLOR_MEDIUMBLUE},
    {"MEDIUMORCHID",GLE_COLOR_MEDIUMORCHID},
    {"MEDIUMPURPLE",GLE_COLOR_MEDIUMPURPLE},
    {"MEDIUMSEAGREEN",GLE_COLOR_MEDIUMSEAGREEN},
    {"MEDIUMSLATEBLUE",GLE_COLOR_MEDIUMSLATEBLUE},
    {"MEDIUMSPRINGGREEN",GLE_COLOR_MEDIUMSPRINGGREEN},
    {"MEDIUMTURQUOISE",GLE_COLOR_MEDIUMTURQUOISE},
    {"MEDIUMVIOLETRED",GLE_COLOR_MEDIUMVIOLETRED},
    {"MIDNIGHTBLUE",GLE_COLOR_MIDNIGHTBLUE},
    {"MINTCREAM",GLE_COLOR_MINTCREAM},
    {"MISTYROSE",GLE_COLOR_MISTYROSE},
    {"MOCCASIN",GLE_COLOR_MOCCASIN},
    {"NAVAJOWHITE",GLE_COLOR_NAVAJOWHITE},
    {"NAVY",GLE_COLOR_NAVY},
    {"OLDLACE",GLE_COLOR_OLDLACE},
    {"OLIVE",GLE_COLOR_OLIVE},
    {"OLIVEDRAB",GLE_COLOR_OLIVEDRAB},
    {"ORANGE",GLE_COLOR_ORANGE},
    {"ORANGERED",GLE_COLOR_ORANGERED},
    {"ORCHID",GLE_COLOR_ORCHID},
    {"PALEGOLDENROD",GLE_COLOR_PALEGOLDENROD},
    {"PALEGREEN",GLE_COLOR_PALEGREEN},
    {"PALETURQUOISE",GLE_COLOR_PALETURQUOISE},
    {"PALEVIOLETRED",GLE_COLOR_PALEVIOLETRED},
    {"PAPAYAWHIP",GLE_COLOR_PAPAYAWHIP},
    {"PEACHPUFF",GLE_COLOR_PEACHPUFF},
    {"PERU",GLE_COLOR_PERU},
    {"PINK",GLE_COLOR_PINK},
    {"PLUM",GLE_COLOR_PLUM},
    {"POWDERBLUE",GLE_COLOR_POWDERBLUE},
    {"PURPLE",GLE_COLOR_PURPLE},
    {"REBECCAPURPLE",GLE_COLOR_REBECCAPURPLE},
    {"RED",GLE_COLOR_RED},
    {"ROSYBROWN",GLE_COLOR_ROSYBROWN},
    {"ROYALBLUE",GLE_COLOR_ROYALBLUE},
    {"SADDLEBROWN",GLE_COLOR_SADDLEBROWN},
    {"SALMON",GLE_COLOR_SALMON},
    {"SANDYBROWN",GLE_COLOR_SANDYBROWN},
    {"SEAGREEN",GLE_COLOR_SEAGREEN},
    {"SEASHELL",GLE_COLOR_SEASHELL},
    {"SIENNA",GLE_COLOR_SIENNA},
    {"SILVER",GLE_COLOR_SILVER},
    {"SKYBLUE",GLE_COLOR_SKYBLUE},
    {"SLATEBLUE",GLE_COLOR_SLATEBLUE},
    {"SLATEGRAY",GLE_COLOR_SLATEGRAY},
    {"SLATEGREY",GLE_COLOR_SLATEGREY},
    {"SNOW",GLE_COLOR_SNOW},
    {"SPRINGGREEN",GLE_COLOR_SPRINGGREEN},
    {"STEELBLUE",GLE_COLOR_STEELBLUE},
    {"TAN",GLE_COLOR_TAN},
    {"TEAL",GLE_COLOR_TEAL},
    {"THISTLE",GLE_COLOR_THISTLE},
    {"TOMATO",GLE_COLOR_TOMATO},
    {"TURQUOISE",GLE_COLOR_TURQUOISE},
    {"VIOLET",GLE_COLOR_VIOLET},
    {"WHEAT",GLE_COLOR_WHEAT},
    {"WHITE",GLE_COLOR_WHITE},
    {"WHITESMOKE",GLE_COLOR_WHITESMOKE},
    {"YELLOW",GLE_COLOR_YELLOW},
    {"YELLOWGREEN",GLE_COLOR_YELLOWGREEN}
};
constexpr NamedColor kLegacy[]={
    {"BAKERS_CHOCOLATE",GLE_COLOR_BAKERS_CHOCOLATE},
    {"BLUE_VIOLET",GLE_COLOR_BLUE_VIOLET},
    {"BRASS",GLE_COLOR_BRASS},
    {"BRIGHT_GOLD",GLE_COLOR_BRIGHT_GOLD},
    {"BRONZE",GLE_COLOR_BRONZE},
    {"BRONZE_II",GLE_COLOR_BRONZE_II},
    {"BROWN_WEB",GLE_COLOR_BROWN_WEB},
    {"CADET_BLUE",GLE_COLOR_CADET_BLUE},
    {"COOL_COPPER",GLE_COLOR_COOL_COPPER},
    {"COPPER",GLE_COLOR_COPPER},
    {"CORN_FLOWER_BLUE",GLE_COLOR_CORN_FLOWER_BLUE},
    {"DARK_BROWN",GLE_COLOR_DARK_BROWN},
    {"DARK_GREEN",GLE_COLOR_DARK_GREEN},
    {"DARK_GREEN_COPPER",GLE_COLOR_DARK_GREEN_COPPER},
    {"DARK_OLIVE_GREEN",GLE_COLOR_DARK_OLIVE_GREEN},
    {"DARK_ORCHID",GLE_COLOR_DARK_ORCHID},
    {"DARK_PURPLE",GLE_COLOR_DARK_PURPLE},
    {"DARK_SLATE_BLUE",GLE_COLOR_DARK_SLATE_BLUE},
    {"DARK_SLATE_GRAY",GLE_COLOR_DARK_SLATE_GRAY},
    {"DARK_SLATE_GREY",GLE_COLOR_DARK_SLATE_GREY},
    {"DARK_TAN",GLE_COLOR_DARK_TAN},
    {"DARK_TURQUOISE",GLE_COLOR_DARK_TURQUOISE},
    {"DARK_WOOD",GLE_COLOR_DARK_WOOD},
    {"DIM_GRAY",GLE_COLOR_DIM_GRAY},
    {"DIM_GREY",GLE_COLOR_DIM_GREY},
    {"DUSTY_ROSE",GLE_COLOR_DUSTY_ROSE},
    {"FELDSPAR",GLE_COLOR_FELDSPAR},
    {"FOREST_GREEN",GLE_COLOR_FOREST_GREEN},
    {"FOREST_GREEN_WEB",GLE_COLOR_FOREST_GREEN_WEB},
    {"GRAY_WEB",GLE_COLOR_GRAY_WEB},
    {"GREEN_COPPER",GLE_COLOR_GREEN_COPPER},
    {"GREEN_YELLOW",GLE_COLOR_GREEN_YELLOW},
    {"GREY1",GLE_COLOR_GREY1},
    {"GREY10",GLE_COLOR_GREY10},
    {"GREY20",GLE_COLOR_GREY20},
    {"GREY30",GLE_COLOR_GREY30},
    {"GREY40",GLE_COLOR_GREY40},
    {"GREY5",GLE_COLOR_GREY5},
    {"GREY50",GLE_COLOR_GREY50},
    {"GREY60",GLE_COLOR_GREY60},
    {"GREY70",GLE_COLOR_GREY70},
    {"GREY80",GLE_COLOR_GREY80},
    {"GREY90",GLE_COLOR_GREY90},
    {"GREY_WEB",GLE_COLOR_GREY_WEB},
    {"HUNTER_GREEN",GLE_COLOR_HUNTER_GREEN},
    {"INDIAN_RED",GLE_COLOR_INDIAN_RED},
    {"LAWN_GREEN",GLE_COLOR_LAWN_GREEN},
    {"LIGHT_BLUE",GLE_COLOR_LIGHT_BLUE},
    {"LIGHT_GRAY",GLE_COLOR_LIGHT_GRAY},
    {"LIGHT_GREY",GLE_COLOR_LIGHT_GREY},
    {"LIGHT_STEEL_BLUE",GLE_COLOR_LIGHT_STEEL_BLUE},
    {"LIGHT_WOOD",GLE_COLOR_LIGHT_WOOD},
    {"LIME_GREEN",GLE_COLOR_LIME_GREEN},
    {"MANDARIAN_ORANGE",GLE_COLOR_MANDARIAN_ORANGE},
    {"MAROON_WEB",GLE_COLOR_MAROON_WEB},
    {"MEDIUM_AQUAMARINE",GLE_COLOR_MEDIUM_AQUAMARINE},
    {"MEDIUM_BLUE",GLE_COLOR_MEDIUM_BLUE},
    {"MEDIUM_FOREST_GREEN",GLE_COLOR_MEDIUM_FOREST_GREEN},
    {"MEDIUM_GOLDENROD",GLE_COLOR_MEDIUM_GOLDENROD},
    {"MEDIUM_ORCHID",GLE_COLOR_MEDIUM_ORCHID},
    {"MEDIUM_SEA_GREEN",GLE_COLOR_MEDIUM_SEA_GREEN},
    {"MEDIUM_SLATE_BLUE",GLE_COLOR_MEDIUM_SLATE_BLUE},
    {"MEDIUM_SPRING_GREEN",GLE_COLOR_MEDIUM_SPRING_GREEN},
    {"MEDIUM_TURQUOISE",GLE_COLOR_MEDIUM_TURQUOISE},
    {"MEDIUM_VIOLET_RED",GLE_COLOR_MEDIUM_VIOLET_RED},
    {"MEDIUM_WOOD",GLE_COLOR_MEDIUM_WOOD},
    {"MIDNIGHT_BLUE",GLE_COLOR_MIDNIGHT_BLUE},
    {"NAVY_BLUE",GLE_COLOR_NAVY_BLUE},
    {"NEON_BLUE",GLE_COLOR_NEON_BLUE},
    {"NEON_PINK",GLE_COLOR_NEON_PINK},
    {"NEW_MIDNIGHT_BLUE",GLE_COLOR_NEW_MIDNIGHT_BLUE},
    {"NEW_TAN",GLE_COLOR_NEW_TAN},
    {"OLD_GOLD",GLE_COLOR_OLD_GOLD},
    {"ORANGE_RED",GLE_COLOR_ORANGE_RED},
    {"ORANGE_WEB",GLE_COLOR_ORANGE_WEB},
    {"PALE_GREEN",GLE_COLOR_PALE_GREEN},
    {"PINK_WEB",GLE_COLOR_PINK_WEB},
    {"QUARTZ",GLE_COLOR_QUARTZ},
    {"RICH_BLUE",GLE_COLOR_RICH_BLUE},
    {"SCARLET",GLE_COLOR_SCARLET},
    {"SEA_GREEN",GLE_COLOR_SEA_GREEN},
    {"SEMI_SWEET_CHOCOLATE",GLE_COLOR_SEMI_SWEET_CHOCOLATE},
    {"SILVER_WEB",GLE_COLOR_SILVER_WEB},
    {"SKY_BLUE",GLE_COLOR_SKY_BLUE},
    {"SLATE_BLUE",GLE_COLOR_SLATE_BLUE},
    {"SPICY_PINK",GLE_COLOR_SPICY_PINK},
    {"SPRING_GREEN",GLE_COLOR_SPRING_GREEN},
    {"STEEL_BLUE",GLE_COLOR_STEEL_BLUE},
    {"SUMMER_SKY",GLE_COLOR_SUMMER_SKY},
    {"TAN_COLOR",GLE_COLOR_TAN_COLOR},
    {"VERY_DARK_BROWN",GLE_COLOR_VERY_DARK_BROWN},
    {"VERY_LIGHT_GRAY",GLE_COLOR_VERY_LIGHT_GRAY},
    {"VERY_LIGHT_GREY",GLE_COLOR_VERY_LIGHT_GREY},
    {"VIOLET_RED",GLE_COLOR_VIOLET_RED},
    {"VIOLET_WEB",GLE_COLOR_VIOLET_WEB},
    {"YELLOW_GREEN",GLE_COLOR_YELLOW_GREEN}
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

std::string gleLogo()
{
    return std::string(BRIGHT_RED) +
           "G" +
           std::string(BRIGHT_GREEN) +
           "L" +
           std::string(BRIGHT_BLUE) +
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
    if(!s.empty()){s+=" ";}
    out << m_color1
        << std::left
        << std::setw(static_cast<int>(m_width))
        << column1
        << ansi::RESET
        << s
        << m_color2
        << column2
        << ansi::RESET;

    return out.str();
}

void AlignedPrint::print(
    std::string_view column1,
    std::string_view column2,
    std::ostream& out
) const
{
    if (m_skipEmpty && column2.empty())
        return;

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

static_assert(GLE_COLOR_AQUA==GLE_COLOR_CYAN);
static_assert(GLE_COLOR_FUCHSIA==GLE_COLOR_MAGENTA);
static_assert(GLE_COLOR_GRAY==GLE_COLOR_GREY);

} // namespace gle::colors