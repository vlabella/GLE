#ifndef GLE_COLORS_H
#define GLE_COLORS_H
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
namespace gle::colors {

/// Store packed colors as unsigned 32-bit integers, with 8 bits
// each for the red, green, blue, and alpha channels.
using PackedColor                       					= std::uint32_t;
inline constexpr PackedColor kColorFlag 					= 0x01000000u;
// -----------------------------------------------------------------------------
// Standard CSS/SVG named colors
// -----------------------------------------------------------------------------
inline constexpr PackedColor GLE_COLOR_ALICEBLUE            = 0x01F0F8FFu;
inline constexpr PackedColor GLE_COLOR_ANTIQUEWHITE         = 0x01FAEBD7u;
inline constexpr PackedColor GLE_COLOR_AQUA                 = 0x0100FFFFu;
inline constexpr PackedColor GLE_COLOR_AQUAMARINE           = 0x017FFFD4u;
inline constexpr PackedColor GLE_COLOR_AZURE                = 0x01F0FFFFu;
inline constexpr PackedColor GLE_COLOR_BEIGE                = 0x01F5F5DCu;
inline constexpr PackedColor GLE_COLOR_BISQUE               = 0x01FFE4C4u;
inline constexpr PackedColor GLE_COLOR_BLACK                = 0x01000000u;
inline constexpr PackedColor GLE_COLOR_BLANCHEDALMOND       = 0x01FFEBCDu;
inline constexpr PackedColor GLE_COLOR_BLUE                 = 0x010000FFu;
inline constexpr PackedColor GLE_COLOR_BLUEVIOLET           = 0x018A2BE2u;
inline constexpr PackedColor GLE_COLOR_BROWN                = 0x01A52A2Au;
inline constexpr PackedColor GLE_COLOR_BURLYWOOD            = 0x01DEB887u;
inline constexpr PackedColor GLE_COLOR_CADETBLUE            = 0x015F9EA0u;
inline constexpr PackedColor GLE_COLOR_CHARTREUSE           = 0x017FFF00u;
inline constexpr PackedColor GLE_COLOR_CHOCOLATE            = 0x01D2691Eu;
inline constexpr PackedColor GLE_COLOR_CORAL                = 0x01FF7F50u;
inline constexpr PackedColor GLE_COLOR_CORNFLOWERBLUE       = 0x016495EDu;
inline constexpr PackedColor GLE_COLOR_CORNSILK             = 0x01FFF8DCu;
inline constexpr PackedColor GLE_COLOR_CRIMSON              = 0x01DC143Cu;
inline constexpr PackedColor GLE_COLOR_CYAN                 = 0x0100FFFFu;
inline constexpr PackedColor GLE_COLOR_DARKBLUE             = 0x0100008Bu;
inline constexpr PackedColor GLE_COLOR_DARKCYAN             = 0x01008B8Bu;
inline constexpr PackedColor GLE_COLOR_DARKGOLDENROD        = 0x01B8860Bu;
inline constexpr PackedColor GLE_COLOR_DARKGRAY             = 0x01A9A9A9u;
inline constexpr PackedColor GLE_COLOR_DARKGREEN            = 0x01006400u;
inline constexpr PackedColor GLE_COLOR_DARKGREY             = 0x01A9A9A9u;
inline constexpr PackedColor GLE_COLOR_DARKKHAKI            = 0x01BDB76Bu;
inline constexpr PackedColor GLE_COLOR_DARKMAGENTA          = 0x018B008Bu;
inline constexpr PackedColor GLE_COLOR_DARKOLIVEGREEN       = 0x01556B2Fu;
inline constexpr PackedColor GLE_COLOR_DARKORANGE           = 0x01FF8C00u;
inline constexpr PackedColor GLE_COLOR_DARKORCHID           = 0x019932CCu;
inline constexpr PackedColor GLE_COLOR_DARKRED              = 0x018B0000u;
inline constexpr PackedColor GLE_COLOR_DARKSALMON           = 0x01E9967Au;
inline constexpr PackedColor GLE_COLOR_DARKSEAGREEN         = 0x018FBC8Fu;
inline constexpr PackedColor GLE_COLOR_DARKSLATEBLUE        = 0x01483D8Bu;
inline constexpr PackedColor GLE_COLOR_DARKSLATEGRAY        = 0x012F4F4Fu;
inline constexpr PackedColor GLE_COLOR_DARKSLATEGREY        = 0x012F4F4Fu;
inline constexpr PackedColor GLE_COLOR_DARKTURQUOISE        = 0x0100CED1u;
inline constexpr PackedColor GLE_COLOR_DARKVIOLET           = 0x019400D3u;
inline constexpr PackedColor GLE_COLOR_DEEPPINK             = 0x01FF1493u;
inline constexpr PackedColor GLE_COLOR_DEEPSKYBLUE          = 0x0100BFFFu;
inline constexpr PackedColor GLE_COLOR_DIMGRAY              = 0x01696969u;
inline constexpr PackedColor GLE_COLOR_DIMGREY              = 0x01696969u;
inline constexpr PackedColor GLE_COLOR_DODGERBLUE           = 0x011E90FFu;
inline constexpr PackedColor GLE_COLOR_FIREBRICK            = 0x01B22222u;
inline constexpr PackedColor GLE_COLOR_FLORALWHITE          = 0x01FFFAF0u;
inline constexpr PackedColor GLE_COLOR_FORESTGREEN          = 0x01228B22u;
inline constexpr PackedColor GLE_COLOR_FUCHSIA              = 0x01FF00FFu;
inline constexpr PackedColor GLE_COLOR_GAINSBORO            = 0x01DCDCDCu;
inline constexpr PackedColor GLE_COLOR_GHOSTWHITE           = 0x01F8F8FFu;
inline constexpr PackedColor GLE_COLOR_GOLD                 = 0x01FFD700u;
inline constexpr PackedColor GLE_COLOR_GOLDENROD            = 0x01DAA520u;
inline constexpr PackedColor GLE_COLOR_GRAY                 = 0x01808080u;
inline constexpr PackedColor GLE_COLOR_GREEN                = 0x01008000u;
inline constexpr PackedColor GLE_COLOR_GREENYELLOW          = 0x01ADFF2Fu;
inline constexpr PackedColor GLE_COLOR_GREY                 = 0x01808080u;
inline constexpr PackedColor GLE_COLOR_HONEYDEW             = 0x01F0FFF0u;
inline constexpr PackedColor GLE_COLOR_HOTPINK              = 0x01FF69B4u;
inline constexpr PackedColor GLE_COLOR_INDIANRED            = 0x01CD5C5Cu;
inline constexpr PackedColor GLE_COLOR_INDIGO               = 0x014B0082u;
inline constexpr PackedColor GLE_COLOR_IVORY                = 0x01FFFFF0u;
inline constexpr PackedColor GLE_COLOR_KHAKI                = 0x01F0E68Cu;
inline constexpr PackedColor GLE_COLOR_LAVENDER             = 0x01E6E6FAu;
inline constexpr PackedColor GLE_COLOR_LAVENDERBLUSH        = 0x01FFF0F5u;
inline constexpr PackedColor GLE_COLOR_LAWNGREEN            = 0x017CFC00u;
inline constexpr PackedColor GLE_COLOR_LEMONCHIFFON         = 0x01FFFACDu;
inline constexpr PackedColor GLE_COLOR_LIGHTBLUE            = 0x01ADD8E6u;
inline constexpr PackedColor GLE_COLOR_LIGHTCORAL           = 0x01F08080u;
inline constexpr PackedColor GLE_COLOR_LIGHTCYAN            = 0x01E0FFFFu;
inline constexpr PackedColor GLE_COLOR_LIGHTGOLDENRODYELLOW = 0x01FAFAD2u;
inline constexpr PackedColor GLE_COLOR_LIGHTGRAY            = 0x01D3D3D3u;
inline constexpr PackedColor GLE_COLOR_LIGHTGREEN           = 0x0190EE90u;
inline constexpr PackedColor GLE_COLOR_LIGHTGREY            = 0x01D3D3D3u;
inline constexpr PackedColor GLE_COLOR_LIGHTPINK            = 0x01FFB6C1u;
inline constexpr PackedColor GLE_COLOR_LIGHTSALMON          = 0x01FFA07Au;
inline constexpr PackedColor GLE_COLOR_LIGHTSEAGREEN        = 0x0120B2AAu;
inline constexpr PackedColor GLE_COLOR_LIGHTSKYBLUE         = 0x0187CEFAu;
inline constexpr PackedColor GLE_COLOR_LIGHTSLATEGRAY       = 0x01778899u;
inline constexpr PackedColor GLE_COLOR_LIGHTSLATEGREY       = 0x01778899u;
inline constexpr PackedColor GLE_COLOR_LIGHTSTEELBLUE       = 0x01B0C4DEu;
inline constexpr PackedColor GLE_COLOR_LIGHTYELLOW          = 0x01FFFFE0u;
inline constexpr PackedColor GLE_COLOR_LIME                 = 0x0100FF00u;
inline constexpr PackedColor GLE_COLOR_LIMEGREEN            = 0x0132CD32u;
inline constexpr PackedColor GLE_COLOR_LINEN                = 0x01FAF0E6u;
inline constexpr PackedColor GLE_COLOR_MAGENTA              = 0x01FF00FFu;
inline constexpr PackedColor GLE_COLOR_MAROON               = 0x01800000u;
inline constexpr PackedColor GLE_COLOR_MEDIUMAQUAMARINE     = 0x0166CDAAu;
inline constexpr PackedColor GLE_COLOR_MEDIUMBLUE           = 0x010000CDu;
inline constexpr PackedColor GLE_COLOR_MEDIUMORCHID         = 0x01BA55D3u;
inline constexpr PackedColor GLE_COLOR_MEDIUMPURPLE         = 0x019370DBu;
inline constexpr PackedColor GLE_COLOR_MEDIUMSEAGREEN       = 0x013CB371u;
inline constexpr PackedColor GLE_COLOR_MEDIUMSLATEBLUE      = 0x017B68EEu;
inline constexpr PackedColor GLE_COLOR_MEDIUMSPRINGGREEN    = 0x0100FA9Au;
inline constexpr PackedColor GLE_COLOR_MEDIUMTURQUOISE      = 0x0148D1CCu;
inline constexpr PackedColor GLE_COLOR_MEDIUMVIOLETRED      = 0x01C71585u;
inline constexpr PackedColor GLE_COLOR_MIDNIGHTBLUE         = 0x01191970u;
inline constexpr PackedColor GLE_COLOR_MINTCREAM            = 0x01F5FFFAu;
inline constexpr PackedColor GLE_COLOR_MISTYROSE            = 0x01FFE4E1u;
inline constexpr PackedColor GLE_COLOR_MOCCASIN             = 0x01FFE4B5u;
inline constexpr PackedColor GLE_COLOR_NAVAJOWHITE          = 0x01FFDEADu;
inline constexpr PackedColor GLE_COLOR_NAVY                 = 0x01000080u;
inline constexpr PackedColor GLE_COLOR_OLDLACE              = 0x01FDF5E6u;
inline constexpr PackedColor GLE_COLOR_OLIVE                = 0x01808000u;
inline constexpr PackedColor GLE_COLOR_OLIVEDRAB            = 0x016B8E23u;
inline constexpr PackedColor GLE_COLOR_ORANGE               = 0x01FFA500u;
inline constexpr PackedColor GLE_COLOR_ORANGERED            = 0x01FF4500u;
inline constexpr PackedColor GLE_COLOR_ORCHID               = 0x01DA70D6u;
inline constexpr PackedColor GLE_COLOR_PALEGOLDENROD        = 0x01EEE8AAu;
inline constexpr PackedColor GLE_COLOR_PALEGREEN            = 0x0198FB98u;
inline constexpr PackedColor GLE_COLOR_PALETURQUOISE        = 0x01AFEEEEu;
inline constexpr PackedColor GLE_COLOR_PALEVIOLETRED        = 0x01DB7093u;
inline constexpr PackedColor GLE_COLOR_PAPAYAWHIP           = 0x01FFEFD5u;
inline constexpr PackedColor GLE_COLOR_PEACHPUFF            = 0x01FFDAB9u;
inline constexpr PackedColor GLE_COLOR_PERU                 = 0x01CD853Fu;
inline constexpr PackedColor GLE_COLOR_PINK                 = 0x01FFC0CBu;
inline constexpr PackedColor GLE_COLOR_PLUM                 = 0x01DDA0DDu;
inline constexpr PackedColor GLE_COLOR_POWDERBLUE           = 0x01B0E0E6u;
inline constexpr PackedColor GLE_COLOR_PURPLE               = 0x01800080u;
inline constexpr PackedColor GLE_COLOR_REBECCAPURPLE        = 0x01663399u;
inline constexpr PackedColor GLE_COLOR_RED                  = 0x01FF0000u;
inline constexpr PackedColor GLE_COLOR_ROSYBROWN            = 0x01BC8F8Fu;
inline constexpr PackedColor GLE_COLOR_ROYALBLUE            = 0x014169E1u;
inline constexpr PackedColor GLE_COLOR_SADDLEBROWN          = 0x018B4513u;
inline constexpr PackedColor GLE_COLOR_SALMON               = 0x01FA8072u;
inline constexpr PackedColor GLE_COLOR_SANDYBROWN           = 0x01F4A460u;
inline constexpr PackedColor GLE_COLOR_SEAGREEN             = 0x012E8B57u;
inline constexpr PackedColor GLE_COLOR_SEASHELL             = 0x01FFF5EEu;
inline constexpr PackedColor GLE_COLOR_SIENNA               = 0x01A0522Du;
inline constexpr PackedColor GLE_COLOR_SILVER               = 0x01C0C0C0u;
inline constexpr PackedColor GLE_COLOR_SKYBLUE              = 0x0187CEEBu;
inline constexpr PackedColor GLE_COLOR_SLATEBLUE            = 0x016A5ACDu;
inline constexpr PackedColor GLE_COLOR_SLATEGRAY            = 0x01708090u;
inline constexpr PackedColor GLE_COLOR_SLATEGREY            = 0x01708090u;
inline constexpr PackedColor GLE_COLOR_SNOW                 = 0x01FFFAFAu;
inline constexpr PackedColor GLE_COLOR_SPRINGGREEN          = 0x0100FF7Fu;
inline constexpr PackedColor GLE_COLOR_STEELBLUE            = 0x014682B4u;
inline constexpr PackedColor GLE_COLOR_TAN                  = 0x01D2B48Cu;
inline constexpr PackedColor GLE_COLOR_TEAL                 = 0x01008080u;
inline constexpr PackedColor GLE_COLOR_THISTLE              = 0x01D8BFD8u;
inline constexpr PackedColor GLE_COLOR_TOMATO               = 0x01FF6347u;
inline constexpr PackedColor GLE_COLOR_TURQUOISE            = 0x0140E0D0u;
inline constexpr PackedColor GLE_COLOR_VIOLET               = 0x01EE82EEu;
inline constexpr PackedColor GLE_COLOR_WHEAT                = 0x01F5DEB3u;
inline constexpr PackedColor GLE_COLOR_WHITE                = 0x01FFFFFFu;
inline constexpr PackedColor GLE_COLOR_WHITESMOKE           = 0x01F5F5F5u;
inline constexpr PackedColor GLE_COLOR_YELLOW               = 0x01FFFF00u;
inline constexpr PackedColor GLE_COLOR_YELLOWGREEN          = 0x019ACD32u;
// -----------------------------------------------------------------------------
// GLE custom gray extensions
// -----------------------------------------------------------------------------
inline constexpr PackedColor GLE_COLOR_GRAY1  = 0x01FDFDFDu;
inline constexpr PackedColor GLE_COLOR_GRAY5  = 0x01F0F0F0u;
inline constexpr PackedColor GLE_COLOR_GRAY10 = 0x01C8C8C8u;
inline constexpr PackedColor GLE_COLOR_GRAY20 = 0x01AFAFAFu;
inline constexpr PackedColor GLE_COLOR_GRAY30 = 0x01969696u;
inline constexpr PackedColor GLE_COLOR_GRAY40 = 0x017D7D7Du;
inline constexpr PackedColor GLE_COLOR_GRAY50 = 0x01646464u;
inline constexpr PackedColor GLE_COLOR_GRAY60 = 0x014B4B4Bu;
inline constexpr PackedColor GLE_COLOR_GRAY70 = 0x01323232u;
inline constexpr PackedColor GLE_COLOR_GRAY80 = 0x01191919u;
inline constexpr PackedColor GLE_COLOR_GRAY90 = 0x01060606u;
// -----------------------------------------------------------------------------
// Legacy GLE named-color extensions
// -----------------------------------------------------------------------------
inline constexpr PackedColor GLE_COLOR_BAKERS_CHOCOLATE     = 0x015C3317u;
inline constexpr PackedColor GLE_COLOR_BLUE_VIOLET          = 0x019F5F9Fu;
inline constexpr PackedColor GLE_COLOR_BRASS                = 0x01B5A642u;
inline constexpr PackedColor GLE_COLOR_BRIGHT_GOLD          = 0x01D9D919u;
inline constexpr PackedColor GLE_COLOR_BRONZE               = 0x018C7853u;
inline constexpr PackedColor GLE_COLOR_BRONZE_II            = 0x01A67D3Du;
inline constexpr PackedColor GLE_COLOR_BROWN_WEB            = 0x01A62A2Au;
inline constexpr PackedColor GLE_COLOR_CADET_BLUE           = 0x015F9F9Fu;
inline constexpr PackedColor GLE_COLOR_COOL_COPPER          = 0x01D98719u;
inline constexpr PackedColor GLE_COLOR_COPPER               = 0x01B87333u;
inline constexpr PackedColor GLE_COLOR_CORN_FLOWER_BLUE     = 0x0142426Fu;
inline constexpr PackedColor GLE_COLOR_DARK_BROWN           = 0x015C4033u;
inline constexpr PackedColor GLE_COLOR_DARK_GREEN           = 0x012F4F2Fu;
inline constexpr PackedColor GLE_COLOR_DARK_GREEN_COPPER    = 0x014A766Eu;
inline constexpr PackedColor GLE_COLOR_DARK_OLIVE_GREEN     = 0x014F4F2Fu;
inline constexpr PackedColor GLE_COLOR_DARK_ORCHID          = 0x019932CDu;
inline constexpr PackedColor GLE_COLOR_DARK_PURPLE          = 0x01871F78u;
inline constexpr PackedColor GLE_COLOR_DARK_SLATE_BLUE      = 0x016B238Eu;
inline constexpr PackedColor GLE_COLOR_DARK_SLATE_GRAY      = 0x012F4F4Fu;
inline constexpr PackedColor GLE_COLOR_DARK_SLATE_GREY      = 0x012F4F4Fu;
inline constexpr PackedColor GLE_COLOR_DARK_TAN             = 0x0197694Fu;
inline constexpr PackedColor GLE_COLOR_DARK_TURQUOISE       = 0x017093DBu;
inline constexpr PackedColor GLE_COLOR_DARK_WOOD            = 0x01855E42u;
inline constexpr PackedColor GLE_COLOR_DIM_GRAY             = 0x01545454u;
inline constexpr PackedColor GLE_COLOR_DIM_GREY             = 0x01545454u;
inline constexpr PackedColor GLE_COLOR_DUSTY_ROSE           = 0x01856363u;
inline constexpr PackedColor GLE_COLOR_FELDSPAR             = 0x01D19275u;
inline constexpr PackedColor GLE_COLOR_FOREST_GREEN         = 0x01228B22u;
inline constexpr PackedColor GLE_COLOR_FOREST_GREEN_WEB     = 0x01238E23u;
inline constexpr PackedColor GLE_COLOR_GRAY_WEB             = 0x01C0C0C0u;
inline constexpr PackedColor GLE_COLOR_GREEN_COPPER         = 0x01527F76u;
inline constexpr PackedColor GLE_COLOR_GREEN_YELLOW         = 0x0193DB70u;
inline constexpr PackedColor GLE_COLOR_GREY1                = 0x01FDFDFDu;
inline constexpr PackedColor GLE_COLOR_GREY10               = 0x01C8C8C8u;
inline constexpr PackedColor GLE_COLOR_GREY20               = 0x01AFAFAFu;
inline constexpr PackedColor GLE_COLOR_GREY30               = 0x01969696u;
inline constexpr PackedColor GLE_COLOR_GREY40               = 0x017D7D7Du;
inline constexpr PackedColor GLE_COLOR_GREY5                = 0x01F0F0F0u;
inline constexpr PackedColor GLE_COLOR_GREY50               = 0x01646464u;
inline constexpr PackedColor GLE_COLOR_GREY60               = 0x014B4B4Bu;
inline constexpr PackedColor GLE_COLOR_GREY70               = 0x01323232u;
inline constexpr PackedColor GLE_COLOR_GREY80               = 0x01191919u;
inline constexpr PackedColor GLE_COLOR_GREY90               = 0x01060606u;
inline constexpr PackedColor GLE_COLOR_GREY_WEB             = 0x01C0C0C0u;
inline constexpr PackedColor GLE_COLOR_HUNTER_GREEN         = 0x01215E21u;
inline constexpr PackedColor GLE_COLOR_INDIAN_RED           = 0x014E2F2Fu;
inline constexpr PackedColor GLE_COLOR_LAWN_GREEN           = 0x017CFC00u;
inline constexpr PackedColor GLE_COLOR_LIGHT_BLUE           = 0x01C0D9D9u;
inline constexpr PackedColor GLE_COLOR_LIGHT_GRAY           = 0x01A8A8A8u;
inline constexpr PackedColor GLE_COLOR_LIGHT_GREY           = 0x01A8A8A8u;
inline constexpr PackedColor GLE_COLOR_LIGHT_STEEL_BLUE     = 0x018F8FBDu;
inline constexpr PackedColor GLE_COLOR_LIGHT_WOOD           = 0x01E9C2A6u;
inline constexpr PackedColor GLE_COLOR_LIME_GREEN           = 0x0132CD32u;
inline constexpr PackedColor GLE_COLOR_MANDARIAN_ORANGE     = 0x01E47833u;
inline constexpr PackedColor GLE_COLOR_MAROON_WEB           = 0x018E236Bu;
inline constexpr PackedColor GLE_COLOR_MEDIUM_AQUAMARINE    = 0x0132CD99u;
inline constexpr PackedColor GLE_COLOR_MEDIUM_BLUE          = 0x013232CDu;
inline constexpr PackedColor GLE_COLOR_MEDIUM_FOREST_GREEN  = 0x016B8E23u;
inline constexpr PackedColor GLE_COLOR_MEDIUM_GOLDENROD     = 0x01EAEAAEu;
inline constexpr PackedColor GLE_COLOR_MEDIUM_ORCHID        = 0x019370DBu;
inline constexpr PackedColor GLE_COLOR_MEDIUM_SEA_GREEN     = 0x01426F42u;
inline constexpr PackedColor GLE_COLOR_MEDIUM_SLATE_BLUE    = 0x017F00FFu;
inline constexpr PackedColor GLE_COLOR_MEDIUM_SPRING_GREEN  = 0x017FFF00u;
inline constexpr PackedColor GLE_COLOR_MEDIUM_TURQUOISE     = 0x0170DBDBu;
inline constexpr PackedColor GLE_COLOR_MEDIUM_VIOLET_RED    = 0x01DB7093u;
inline constexpr PackedColor GLE_COLOR_MEDIUM_WOOD          = 0x01A68064u;
inline constexpr PackedColor GLE_COLOR_MIDNIGHT_BLUE        = 0x012F2F4Fu;
inline constexpr PackedColor GLE_COLOR_NAVY_BLUE            = 0x0123238Eu;
inline constexpr PackedColor GLE_COLOR_NEON_BLUE            = 0x014D4DFFu;
inline constexpr PackedColor GLE_COLOR_NEON_PINK            = 0x01FF6EC7u;
inline constexpr PackedColor GLE_COLOR_NEW_MIDNIGHT_BLUE    = 0x0100009Cu;
inline constexpr PackedColor GLE_COLOR_NEW_TAN              = 0x01EBC79Eu;
inline constexpr PackedColor GLE_COLOR_OLD_GOLD             = 0x01CFB53Bu;
inline constexpr PackedColor GLE_COLOR_ORANGE_RED           = 0x01FF2400u;
inline constexpr PackedColor GLE_COLOR_ORANGE_WEB           = 0x01FF7F00u;
inline constexpr PackedColor GLE_COLOR_PALE_GREEN           = 0x018FBC8Fu;
inline constexpr PackedColor GLE_COLOR_PINK_WEB             = 0x01BC8F8Fu;
inline constexpr PackedColor GLE_COLOR_QUARTZ               = 0x01D9D9F3u;
inline constexpr PackedColor GLE_COLOR_RICH_BLUE            = 0x015959ABu;
inline constexpr PackedColor GLE_COLOR_SCARLET              = 0x018C1717u;
inline constexpr PackedColor GLE_COLOR_SEA_GREEN            = 0x01238E68u;
inline constexpr PackedColor GLE_COLOR_SEMI_SWEET_CHOCOLATE = 0x016B4226u;
inline constexpr PackedColor GLE_COLOR_SILVER_WEB           = 0x01E6E8FAu;
inline constexpr PackedColor GLE_COLOR_SKY_BLUE             = 0x013299CCu;
inline constexpr PackedColor GLE_COLOR_SLATE_BLUE           = 0x01007FFFu;
inline constexpr PackedColor GLE_COLOR_SPICY_PINK           = 0x01FF1CAEu;
inline constexpr PackedColor GLE_COLOR_SPRING_GREEN         = 0x0100FF7Fu;
inline constexpr PackedColor GLE_COLOR_STEEL_BLUE           = 0x01236B8Eu;
inline constexpr PackedColor GLE_COLOR_SUMMER_SKY           = 0x0138B0DEu;
inline constexpr PackedColor GLE_COLOR_TAN_COLOR            = 0x01008080u;
inline constexpr PackedColor GLE_COLOR_VERY_DARK_BROWN      = 0x015C4033u;
inline constexpr PackedColor GLE_COLOR_VERY_LIGHT_GRAY      = 0x01CDCDCDu;
inline constexpr PackedColor GLE_COLOR_VERY_LIGHT_GREY      = 0x01CDCDCDu;
inline constexpr PackedColor GLE_COLOR_VIOLET_RED           = 0x01CC3299u;
inline constexpr PackedColor GLE_COLOR_VIOLET_WEB           = 0x014F2F4Fu;
inline constexpr PackedColor GLE_COLOR_YELLOW_GREEN         = 0x0199CC32u;
//
// -- for intensity calculations
//
constexpr double kRedIntensity   = 0.299;
constexpr double kGreenIntensity = 0.587;
constexpr double kBlueIntensity  = 0.114;
//
// -- Simple Color struct for packing and unpacking into components
//
struct Color {
	std::uint8_t red{0},green{0},blue{0},alpha{255};
	constexpr bool operator==(const Color& o) const noexcept
	{
		return red==o.red&&green==o.green&&blue==o.blue&&alpha==o.alpha;
	}
};
constexpr PackedColor pack(Color c) noexcept {
	return kColorFlag|(PackedColor(c.red)<<16)|(PackedColor(c.green)<<8)|c.blue;
}
constexpr Color unpack(PackedColor v) noexcept {
	return {std::uint8_t((v>>16)&255),std::uint8_t((v>>8)&255),std::uint8_t(v&255),255};
}

inline double colorIntensity(Color color) noexcept
{
    return
        kRedIntensity   * color.red +
        kGreenIntensity * color.green +
        kBlueIntensity  * color.blue;
}

inline double colorIntensity(PackedColor color) noexcept
{
    return colorIntensity(unpack(color));
}

inline double colorIntensity(double red, double green, double blue) noexcept
{
    return 255.0 * (
        kRedIntensity   * red +
        kGreenIntensity * green +
        kBlueIntensity  * blue
    );
}
//
// -- named color for associating string names to the color
//
struct NamedColor {
	std::string_view name;
	PackedColor value;
};
const NamedColor* canonicalColors() noexcept; std::size_t canonicalColorCount() noexcept;
const NamedColor* legacyColors() noexcept; std::size_t legacyColorCount() noexcept;
std::optional<PackedColor> findColor(std::string_view name) noexcept;
double colorIntensity(Color color) noexcept;
double colorIntensity(PackedColor color) noexcept;
//
// -- color scales - definition tables in source code
//
enum class ColorScale {
	Gray,Red,Green,Blue,Cyan,Magenta,Yellow,Verdigris,
	Thermal,Cool,Rainbow,Viridis,Plasma,Inferno,
	Magma,Cividis,Turbo,Coolwarm,Spectral,Twilight,
	BlueWhiteRed,RedWhiteBlue,Davos,Devon,Oslo
};
Color colorLerp(Color,Color,double) noexcept;
PackedColor colorLerp(PackedColor,PackedColor,double) noexcept;
Color colorScale(Color,Color,double) noexcept;
PackedColor colorScale(PackedColor,PackedColor,double) noexcept;
Color colorScale(ColorScale,double) noexcept;
std::optional<Color> colorScale(std::string_view,double) noexcept;
std::optional<ColorScale> parseColorScale(std::string_view) noexcept;
std::string_view colorScaleName(ColorScale) noexcept;
//
// -- ANSI console colors and styles
//
#ifdef NO_CONSOLE_COLORS
#define ANSI_COLOR(code) ""
#else
#define ANSI_COLOR(code) "\x1b[" code "m"
#endif

namespace ansi {
	enum class BasicColor:std::uint8_t {
		Black,Red,Green,Yellow,Blue,Magenta,Cyan,White
	};
	enum class Style:std::uint8_t {
		Reset=0,Bold=1,Underline=4,Inverse=7
	};
	// standard ANSI colors
	// Reset
	inline constexpr std::string_view RESET = ANSI_COLOR("0");
	// Styles
	inline constexpr std::string_view BOLD      = ANSI_COLOR("1");
	inline constexpr std::string_view UNDERLINE = ANSI_COLOR("4");
	inline constexpr std::string_view INVERSE   = ANSI_COLOR("7");
	// Standard foreground colors
	inline constexpr std::string_view BLACK   = ANSI_COLOR("30");
	inline constexpr std::string_view RED     = ANSI_COLOR("31");
	inline constexpr std::string_view GREEN   = ANSI_COLOR("32");
	inline constexpr std::string_view YELLOW  = ANSI_COLOR("33");
	inline constexpr std::string_view BLUE    = ANSI_COLOR("34");
	inline constexpr std::string_view MAGENTA = ANSI_COLOR("35");
	inline constexpr std::string_view CYAN    = ANSI_COLOR("36");
	inline constexpr std::string_view WHITE   = ANSI_COLOR("37");
	// Bright foreground colors
	inline constexpr std::string_view BRIGHT_BLACK   = ANSI_COLOR("90");
	inline constexpr std::string_view BRIGHT_RED     = ANSI_COLOR("91");
	inline constexpr std::string_view BRIGHT_GREEN   = ANSI_COLOR("92");
	inline constexpr std::string_view BRIGHT_YELLOW  = ANSI_COLOR("93");
	inline constexpr std::string_view BRIGHT_BLUE    = ANSI_COLOR("94");
	inline constexpr std::string_view BRIGHT_MAGENTA = ANSI_COLOR("95");
	inline constexpr std::string_view BRIGHT_CYAN    = ANSI_COLOR("96");
	inline constexpr std::string_view BRIGHT_WHITE   = ANSI_COLOR("97");
	// Standard background colors
	inline constexpr std::string_view BG_BLACK   = ANSI_COLOR("40");
	inline constexpr std::string_view BG_RED     = ANSI_COLOR("41");
	inline constexpr std::string_view BG_GREEN   = ANSI_COLOR("42");
	inline constexpr std::string_view BG_YELLOW  = ANSI_COLOR("43");
	inline constexpr std::string_view BG_BLUE    = ANSI_COLOR("44");
	inline constexpr std::string_view BG_MAGENTA = ANSI_COLOR("45");
	inline constexpr std::string_view BG_CYAN    = ANSI_COLOR("46");
	inline constexpr std::string_view BG_WHITE   = ANSI_COLOR("47");
	// Bright background colors
	inline constexpr std::string_view BG_BRIGHT_BLACK   = ANSI_COLOR("100");
	inline constexpr std::string_view BG_BRIGHT_RED     = ANSI_COLOR("101");
	inline constexpr std::string_view BG_BRIGHT_GREEN   = ANSI_COLOR("102");
	inline constexpr std::string_view BG_BRIGHT_YELLOW  = ANSI_COLOR("103");
	inline constexpr std::string_view BG_BRIGHT_BLUE    = ANSI_COLOR("104");
	inline constexpr std::string_view BG_BRIGHT_MAGENTA = ANSI_COLOR("105");
	inline constexpr std::string_view BG_BRIGHT_CYAN    = ANSI_COLOR("106");
	inline constexpr std::string_view BG_BRIGHT_WHITE   = ANSI_COLOR("107");
	std::string style(Style);
	std::string foreground(BasicColor,bool bright=false);
	std::string background(BasicColor,bool bright=false);
	std::string foreground256(std::uint8_t);
	std::string background256(std::uint8_t);
	std::string foreground(Color);
	std::string background(Color);
	std::string foreground(PackedColor);
	std::string background(PackedColor);
	std::optional<std::string> foreground(std::string_view gleColorName);
	std::optional<std::string> background(std::string_view gleColorName);
	std::string paint(std::string_view text,std::string_view color,bool reset=true);
	namespace semantic {
		inline constexpr std::string_view INPUT_FILE		= BRIGHT_BLUE;
		inline constexpr std::string_view OUTPUT_FILE		= BRIGHT_GREEN;
		inline constexpr std::string_view GLE_CODE			= BRIGHT_GREEN;
		inline constexpr std::string_view LINE_NUMBER		= BRIGHT_CYAN;
		inline constexpr std::string_view ERROR_MESSAGE		= BRIGHT_RED;
		inline constexpr std::string_view WARNING_MESSAGE	= BRIGHT_YELLOW;
	}
	std::string colorInputFile(std::string_view);
	std::string colorOutputFile(std::string_view);
	std::string colorGLECode(std::string_view);
	std::string colorLineNumber(int);
	std::string colorErrorMessage(std::string_view);
	std::string colorWarningMessage(std::string_view);
	std::string gleLogo();
} // namespace ansi


class AlignedPrint {
public:
    AlignedPrint(
        std::size_t width = 24,
        std::string_view separator = ":",
        std::string_view color1 = ansi::BRIGHT_WHITE,
        std::string_view color2 = ansi::BRIGHT_WHITE
    )
        : m_width(width),
          m_separator(separator),
          m_color1(color1),
          m_color2(color2),
          m_skipEmpty(false)
    {
    }

    std::string operator()(
        std::string_view column1,
        std::string_view column2
    ) const;
    void print(
	    std::string_view column1,
	    std::string_view column2,
	    std::ostream& out = std::cout
	) const;

    std::size_t m_width;
    std::string m_separator;
    std::string m_color1;
    std::string m_color2;
    bool m_skipEmpty;
};
class AlignedHeading {
public:
    AlignedHeading(
        std::size_t width = 60,
        std::string_view fill = "-",
        std::string_view color = ansi::BRIGHT_WHITE
    )
        : m_width(width),
          m_fill(fill.empty() ? '-' : fill[0]),
          m_color(color)
    {
    }

    std::string operator()(std::string_view heading) const;

    std::size_t m_width;
    char m_fill;
    std::string m_color;
};

} // namespace gle::colors
#endif
