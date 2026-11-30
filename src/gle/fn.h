/************************************************************************
 *                                                                      *
 * GLE - Graphics Layout Engine <http://glx.sourceforge.net/>          *
 *                                                                      *
 * Modified BSD License                                                 *
 *                                                                      *
 * Copyright (C) 2009 GLE.                                              *
 *                                                                      *
 * Redistribution and use in source and binary forms, with or without   *
 * modification, are permitted provided that the following conditions   *
 * are met:                                                             *
 *                                                                      *
 *    1. Redistributions of source code must retain the above copyright *
 * notice, this list of conditions and the following disclaimer.        *
 *                                                                      *
 *    2. Redistributions in binary form must reproduce the above        *
 * copyright notice, this list of conditions and the following          *
 * disclaimer in the documentation and/or other materials provided with *
 * the distribution.                                                    *
 *                                                                      *
 *    3. The name of the author may not be used to endorse or promote   *
 * products derived from this software without specific prior written   *
 * permission.                                                          *
 *                                                                      *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR "AS IS" AND ANY EXPRESS OR   *
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED       *
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE   *
 * ARE DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY       *
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL   *
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE    *
 * GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS        *
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER *
 * IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR      *
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN  *
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.                        *
 *                                                                      *
 ************************************************************************/

//
// -- Built-in function parameter and return types
//
enum FunctionType {
	FN_TYPE_NONE = 0,
	FN_TYPE_NUMBER,
	FN_TYPE_STRING,
	FN_TYPE_DATASET
};
//
// -- Built-in function IDs
//
// Built-in function opcodes are encoded in expression pcode by adding
// FN_BUILTIN_OFFSET to the function ID. The offset separates built-in
// function opcodes from operators and other low-numbered pcode values.
//
// The resulting opcode must be less than LOCAL_START_INDEX, defined in
// mem_limits.h.
//
// Function IDs do not need to remain stable between builds because
// expression pcode is not persisted.
//
// Built-in function opcodes historically started at 61, following an offset
// of 60. The specific starting value is not significant; built-in function
// opcodes only need to be greater than the BIN_OP opcode range and remain
// below LOCAL_START_INDEX.
//

constexpr int FN_BUILTIN_OFFSET = 60;

enum BuiltinFunction {
	FN_PLUS = FN_BUILTIN_OFFSET + 1,
	FN_MINUS,
	FN_ABS,
	FN_ATAN,
	FN_COS,
	FN_DATE,
	FN_EXP,
	FN_FIX,
	FN_HEIGHT,
	FN_INT,
	FN_LEFT,
	FN_LEN,
	FN_LOG,
	FN_LOG10,
	FN_NOT,
	FN_NUM,
	FN_NUM1,
	FN_PAGEHEIGHT,
	FN_PAGEWIDTH,
	FN_POS,
	FN_RIGHT,
	FN_RND,
	FN_SEG,
	FN_SGN,
	FN_SIN,
	FN_SQR,
	FN_SQRT,
	FN_TAN,
	FN_TDEPTH,
	FN_THEIGHT,
	FN_TIME,
	FN_TWIDTH,
	FN_VAL,
	FN_WIDTH,
	FN_XEND,
	FN_XG,
	FN_XMAX,
	FN_XMIN,
	FN_XPOS,
	FN_YEND,
	FN_YG,
	FN_YMAX,
	FN_YMIN,
	FN_YPOS,
	FN_CVTGRAY,
	FN_CVTINT,
	FN_RGB,
	FN_CVTMARKER,
	FN_CVTCOLOR,
	FN_CVTFONT,
	FN_DEVICE,
	FN_CHR,
	FN_ACOS,
	FN_ASIN,
	FN_EOF,
	FN_ACOT,
	FN_ASEC,
	FN_ACSC,
	FN_COT,
	FN_SEC,
	FN_CSC,
	FN_COSH,
	FN_SINH,
	FN_TANH,
	FN_COTH,
	FN_SECH,
	FN_CSCH,
	FN_ACOSH,
	FN_ASINH,
	FN_ATANH,
	FN_ACOTH,
	FN_ASECH,
	FN_ACSCH,
	FN_TODEG,
	FN_TORAD,
	FN_EVAL,
	FN_POINTX,
	FN_POINTY,
	FN_FORMAT,
	FN_RGB255,
	FN_NARGS,
	FN_ARG,
	FN_ARGS,
	FN_MIN,
	FN_MAX,
	FN_SDIV,
	FN_XBAR,
	FN_XY2ANGLE,
	FN_DATAXVALUE,
	FN_DATAYVALUE,
	FN_NDATA,
	FN_ATAN2,
	FN_ISNAME,
	FN_FILE,
	FN_PATH,
	FN_FONT,
	FN_GETENV,
	FN_XG3D,
	FN_YG3D,
	FN_JUSTIFY,
	FN_RGBA,
	FN_RGBA255,
	FN_NDATASETS,
	FN_DI,
	FN_FACTORIAL,
	FN_DOUBLE_FACTORIAL,
	FN_HERMITE,
	FN_LAGUERRE,
	FN_ASSOCIATED_LAGUERRE,
	FN_LEGENDRE,
	FN_ASSOCIATED_LEGENDRE,
	FN_SPHERICAL_HARMONIC,
	FN_BESSEL_FIRST,
	FN_BESSEL_SECOND,
	FN_ERF,
	FN_AIRY_FIRST,
	FN_AIRY_SECOND,
	FN_CHEBYSHEV_FIRST,
	FN_CHEBYSHEV_SECOND,
	FN_CBRT,
	FN_CEIL,
	FN_ERFC,
	FN_EXPM1,
	FN_FLOOR,
	FN_GAMMA,
	FN_HYPOT,
	FN_LOG1P,
	FN_LOG_GAMMA,
	FN_ROUND,
	FN_SINC,
	FN_BESSEL_MODIFIED_FIRST,
	FN_BESSEL_MODIFIED_SECOND,
	FN_SPHERICAL_BESSEL_FIRST,
	FN_SPHERICAL_BESSEL_SECOND,
	FN_HSV,
	FN_HSL,
	FN_CMYK,
	FN_COLOR_SCALE,
	FN_IS_CAIRO,
	FN_IS_GHOSTSCRIPT,
	FN_RENDER_ENGINE,
	FN_CLAMP,
	FN_IS_CLOSE,
	FN_IS_CLOSE_ABS,
	FN_COLOR_INTENSITY,
	FN_LERP,
	FN_LINEAR_INTERPOLATE,
	FN_CODATA,
	FN_CODATA_UNITS,
	FN_CODATA_UNCERTAINTY,
	FN_COPY,
	FN_CLIP,
	FN_DERIVATIVE,
	FN_INTEGRAL,
	FN_INTEGRATE,
	FN_NORMALIZE,
	FN_SLICE,
	FN_SMOOTH,

#ifndef _NDEBUG
	FN_ZZDEBUG_TEST
#endif
};

struct keyw {
	const char *word;
	int index;
	int ret, np, p[5];
};

int binsearch(char *word, struct keyw tab[], int n);
const char* find_builtin_function_name(int opcode);

// needed for pcode assembly in polish.cpp
static bool isStackFunction(int idx)
{
    switch (idx) {
    case FN_PLUS:
    case FN_MINUS:
    case FN_ABS:
        return true;
    default:
        return false;
    }
}

/*
constexpr int builtin_opcode(int function_id) noexcept
{
    return FN_BUILTIN_OFFSET + function_id;
}
*/



/* old


//
// -- Built-in function parameter types and return types
//
#define FN_TYPE_NONE     0
#define FN_TYPE_NUMBER   1
#define FN_TYPE_STRING   2
#define FN_TYPE_DATASET  3

// -- Built-in function IDs.
//
// Built-in function opcodes are encoded in expression pcode by adding
// FN_BUILTIN_OFFSET to the function ID. The offset separates built-in
// function opcodes from operators and other low-numbered pcode values.
//
// The resulting opcode must be less than LOCAL_START_INDEX, defined in
// mem_limits.h. Built-in function IDs must therefore satisfy:
//
//     FN_BUILTIN_OFFSET + function ID < LOCAL_START_INDEX
//
// See fn.cpp, eval.cpp, and mem_limits.h.
//
// The oringinal builtin offset value is 60
//
#define FN_BUILTIN_OFFSET              60

#define FN_PLUS                         1
#define FN_MINUS                        2
#define FN_ABS                          3
#define FN_ATAN                         4
#define FN_COS                          5
#define FN_DATE                         6
#define FN_EXP                          7
#define FN_FIX                          8
#define FN_HEIGHT                       9
#define FN_INT                         10
#define FN_LEFT                        11
#define FN_LEN                         12
#define FN_LOG                         13
#define FN_LOG10                       14
#define FN_NOT                         15
#define FN_NUM                         16
#define FN_NUM1                        17
#define FN_PAGEHEIGHT                  18
#define FN_PAGEWIDTH                   19
#define FN_POS                         20
#define FN_RIGHT                       21
#define FN_RND                         22
#define FN_SEG                         23
#define FN_SGN                         24
#define FN_SIN                         25
#define FN_SQR                         26
#define FN_SQRT                        27
#define FN_TAN                         28
#define FN_TDEPTH                      29
#define FN_THEIGHT                     30
#define FN_TIME                        31
#define FN_TWIDTH                      32
#define FN_VAL                         33
#define FN_WIDTH                       34
#define FN_XEND                        35
#define FN_XG                          36
#define FN_XMAX                        37
#define FN_XMIN                        38
#define FN_XPOS                        39
#define FN_YEND                        40
#define FN_YG                          41
#define FN_YMAX                        42
#define FN_YMIN                        43
#define FN_YPOS                        44
#define FN_CVTGRAY                     45
#define FN_CVTINT                      46
#define FN_RGB                         47
#define FN_CVTMARKER                   48
#define FN_CVTCOLOR                    49
#define FN_CVTFONT                     50
#define FN_DEVICE                      51
#define FN_CHR                         52
#define FN_ACOS                        53
#define FN_ASIN                        54
#define FN_EOF                         55
#define FN_ACOT                        56
#define FN_ASEC                        57
#define FN_ACSC                        58
#define FN_COT                         59
#define FN_SEC                         60
#define FN_CSC                         61
#define FN_COSH                        62
#define FN_SINH                        63
#define FN_TANH                        64
#define FN_COTH                        65
#define FN_SECH                        66
#define FN_CSCH                        67
#define FN_ACOSH                       68
#define FN_ASINH                       69
#define FN_ATANH                       70
#define FN_ACOTH                       71
#define FN_ASECH                       72
#define FN_ACSCH                       73
#define FN_TODEG                       74
#define FN_TORAD                       75
#define FN_EVAL                        76
#define FN_POINTX                      77
#define FN_POINTY                      78
#define FN_FORMAT                      79
#define FN_RGB255                      80
#define FN_NARGS                       81
#define FN_ARG                         82
#define FN_ARGS                        83
#define FN_MIN                         84
#define FN_MAX                         85
#define FN_SDIV                        86
#define FN_XBAR                        87
#define FN_XY2ANGLE                    88
#define FN_DATAXVALUE                  89
#define FN_DATAYVALUE                  90
#define FN_NDATA                       91
#define FN_ATAN2                       92
#define FN_ISNAME                      93
#define FN_FILE                        94
#define FN_PATH                        95
#define FN_FONT                        96
#define FN_GETENV                      97
#define FN_XG3D                        98
#define FN_YG3D                        99
#define FN_JUSTIFY                     100
#define FN_RGBA                        101
#define FN_RGBA255                     102
#define FN_NDATASETS                   103
#define FN_DI                          104
#define FN_FACTORIAL  			       105
#define FN_DOUBLE_FACTORIAL  	       106
#define FN_HERMITE    			       107
#define FN_LAGUERRE   			       108
#define FN_ASSOCIATED_LAGUERRE         109
#define FN_LEGENDRE   			       110
#define FN_ASSOCIATED_LEGENDRE         111
#define FN_SPHERICAL_HARMONIC          112
#define FN_BESSEL_FIRST			       113
#define FN_BESSEL_SECOND		       114
#define FN_ERF                         115
#define FN_AIRY_FIRST                  116
#define FN_AIRY_SECOND                 117
#define FN_CHEBYSHEV_FIRST             118
#define FN_CHEBYSHEV_SECOND            119
#define FN_CBRT                        120
#define FN_CEIL                        121
#define FN_ERFC                        122
#define FN_EXPM1                       123
#define FN_FLOOR                       124
#define FN_GAMMA                       125
#define FN_HYPOT                       126
#define FN_LOG1P                       127
#define FN_LOG_GAMMA                   128
#define FN_ROUND                       129
#define FN_SINC                        130
#define FN_BESSEL_MODIFIED_FIRST       131
#define FN_BESSEL_MODIFIED_SECOND      132
#define FN_SPHERICAL_BESSEL_FIRST      133
#define FN_SPHERICAL_BESSEL_SECOND     134
#define FN_HSV                         135
#define FN_HSL                         136
#define FN_CMYK                        137
#define FN_COLOR_SCALE                 138
#define FN_IS_CAIRO                    139
#define FN_IS_GHOSTSCRIPT              140
#define FN_RENDER_ENGINE               141
#define FN_CLAMP                       142
#define FN_IS_CLOSE                    143
#define FN_IS_CLOSE_ABS                144
#define FN_COLOR_INTENSITY             145
#define FN_LERP                        146
#define FN_LINEAR_INTERPOLATE          147
#define FN_CODATA                      148
#define FN_CODATA_UNITS                149
#define FN_CODATA_UNCERTAINTY          150
#define FN_COPY						   151
#define FN_CLIP                        152
#define FN_DERIVATIVE                  153
#define FN_INTEGRAL                    154
#define FN_INTEGRATE                   155
#define FN_NORMALIZE                   156
#define FN_SLICE                       157
#define FN_SMOOTH                      158


#ifndef _NDEBUG
#define FN_ZZDEBUG_TEST                999
#endif



*/