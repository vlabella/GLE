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

#include "all.h"
#include "cutils.h"
#include "gle-interface/gle-interface.h"
#include "polish.h"
#include "fn.h"

using namespace std;

/*-------------------------------------------------------------------*/
/* Find the function called by *cp and return its function ID.       */
/*-------------------------------------------------------------------*/

/* To add a new function, place it in alphabetical order and assign  */
/* it the next unused function ID.                                   */

/* ret = return type:          1 = number, 2 = string                */
/* np  = number of parameters expected                               */
/* p0...p4 = parameter types:  0 = none, 1 = number, 2 = string      */
/* For functions with no parameters (e.g. height()), set np to 0.    */

/* Function IDs are defined in fn.h.                                 */
/* See eval.cpp for the implementation of the built-in functions.    */

/* ret = return type: FN_TYPE_NUMBER, FN_TYPE_STRING, or FN_TYPE_DATASET */
/* np  = number of parameters expected                                 */
/* p0...p4 = parameter types; unused slots are FN_TYPE_NONE             */
/* Function IDs and type constants are defined in fn.h.                 */

#define NKEYS (sizeof keywfn / sizeof(struct keyw))

struct keyw keywfn[] = {
	{ " ",           0,                         FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "+",           FN_PLUS,                   FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "-",           FN_MINUS,                  FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ABS",         FN_ABS,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ACOS",        FN_ACOS,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ACOSH",       FN_ACOSH,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ACOT",        FN_ACOT,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ACOTH",       FN_ACOTH,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ACSC",        FN_ACSC,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ACSCH",       FN_ACSCH,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "AIRY_FIRST",  FN_AIRY_FIRST,             FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "AIRY_SECOND", FN_AIRY_SECOND,            FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ARG",         FN_ARG,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ARG$",        FN_ARGS,                   FN_TYPE_STRING, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ASEC",        FN_ASEC,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ASECH",       FN_ASECH,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ASIN",        FN_ASIN,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ASINH",       FN_ASINH,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ASSOCIATED_LAGUERRE", FN_ASSOCIATED_LAGUERRE, FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ASSOCIATED_LEGENDRE", FN_ASSOCIATED_LEGENDRE, FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ATAN",        FN_ATAN,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ATAN2",       FN_ATAN2,                  FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ATANH",       FN_ATANH,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ATN",         FN_ATAN,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "BESSEL_FIRST", FN_BESSEL_FIRST,          FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "BESSEL_MODIFIED_FIRST", FN_BESSEL_MODIFIED_FIRST, FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "BESSEL_MODIFIED_SECOND", FN_BESSEL_MODIFIED_SECOND, FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "BESSEL_SECOND", FN_BESSEL_SECOND,        FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CBRT",        FN_CBRT,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CEIL",        FN_CEIL,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CHEBYSHEV_FIRST", FN_CHEBYSHEV_FIRST,    FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CHEBYSHEV_SECOND", FN_CHEBYSHEV_SECOND,  FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CHR$",        FN_CHR,                    FN_TYPE_STRING, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CLAMP",       FN_CLAMP,                  FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CLIP",        FN_CLIP,                   FN_TYPE_DATASET, 3, { FN_TYPE_DATASET, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CMYK",        FN_CMYK,                   FN_TYPE_NUMBER, 4, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE } },
	{ "CODATA",      FN_CODATA,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CODATA_UNCERTAINTY", FN_CODATA_UNCERTAINTY, FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CODATA_UNITS", FN_CODATA_UNITS,          FN_TYPE_STRING, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CODATA_VERSION", FN_CODATA_VERSION,      FN_TYPE_STRING, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "COLOR_INTENSITY", FN_COLOR_INTENSITY,    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "COLORSCALE",  FN_COLOR_SCALE,            FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "COPY",        FN_COPY,                   FN_TYPE_DATASET, 1, { FN_TYPE_DATASET, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "COS",         FN_COS,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "COSH",        FN_COSH,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "COT",         FN_COT,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "COTH",        FN_COTH,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CSC",         FN_CSC,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CSCH",        FN_CSCH,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CVTCOLOR",    FN_CVTCOLOR,               FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CVTFONT",     FN_CVTFONT,                FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CVTGRAY",     FN_CVTGRAY,                FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CVTINT",      FN_CVTINT,                 FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CVTMARKER",   FN_CVTMARKER,              FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "CVTRGB",      FN_RGB,                    FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "DATAXVALUE",  FN_DATAXVALUE,             FN_TYPE_NUMBER, 2, { FN_TYPE_STRING, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "DATAYVALUE",  FN_DATAYVALUE,             FN_TYPE_NUMBER, 2, { FN_TYPE_STRING, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "DATE$",       FN_DATE,                   FN_TYPE_STRING, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "DERIVATIVE",  FN_DERIVATIVE,             FN_TYPE_DATASET, 1, { FN_TYPE_DATASET, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "DEVICE$",     FN_DEVICE,                 FN_TYPE_STRING, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "DOUBLE_FACTORIAL", FN_DOUBLE_FACTORIAL,  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "EOF",         FN_EOF,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ERF",         FN_ERF,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ERFC",        FN_ERFC,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "EVAL",        FN_EVAL,                   FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "EXP",         FN_EXP,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "EXPM1",       FN_EXPM1,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "FACTORIAL",   FN_FACTORIAL,              FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "FEOF",        FN_EOF,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "FILE$",       FN_FILE,                   FN_TYPE_STRING, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "FIX",         FN_FIX,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "FLOOR",       FN_FLOOR,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "FONT",        FN_FONT,                   FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "FORMAT$",     FN_FORMAT,                 FN_TYPE_STRING, 2, { FN_TYPE_NUMBER, FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "GAMMA",       FN_GAMMA,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "GETENV",      FN_GETENV,                 FN_TYPE_STRING, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "HEIGHT",      FN_HEIGHT,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "HERMITE",     FN_HERMITE,                FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "HSL",         FN_HSL,                    FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "HSV",         FN_HSV,                    FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "HYPOT",       FN_HYPOT,                  FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "INT",         FN_INT,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "INTEGRAL",    FN_INTEGRAL,               FN_TYPE_NUMBER, 3, { FN_TYPE_DATASET, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "INTEGRATE",   FN_INTEGRATE,              FN_TYPE_DATASET, 1, { FN_TYPE_DATASET, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "IS_CAIRO",    FN_IS_CAIRO,               FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "IS_CLOSE",    FN_IS_CLOSE,               FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "IS_CLOSE_ABS", FN_IS_CLOSE_ABS,          FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "IS_GHOSTSCRIPT", FN_IS_GHOSTSCRIPT,      FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ISNAME",      FN_ISNAME,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "JUSTIFY",     FN_JUSTIFY,                FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LAGUERRE",    FN_LAGUERRE,               FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LEFT$",       FN_LEFT,                   FN_TYPE_STRING, 2, { FN_TYPE_STRING, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LEGENDRE",    FN_LEGENDRE,               FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LEN",         FN_LEN,                    FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LERP",        FN_LERP,                   FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LINEAR_INTERPOLATE", FN_LINEAR_INTERPOLATE, FN_TYPE_NUMBER, 5, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER } },
	{ "LOG",         FN_LOG,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LOG10",       FN_LOG10,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LOG1P",       FN_LOG1P,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "LOG_GAMMA",   FN_LOG_GAMMA,              FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "MAX",         FN_MAX,                    FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "MIN",         FN_MIN,                    FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "NARGS",       FN_NARGS,                  FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "NDATA",       FN_NDATA,                  FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "NDATASETS",   FN_NDATASETS,              FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "NORMALIZE",   FN_NORMALIZE,              FN_TYPE_DATASET, 1, { FN_TYPE_DATASET, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "NOT",         FN_NOT,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "NUM$",        FN_NUM,                    FN_TYPE_STRING, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "NUM1$",       FN_NUM1,                   FN_TYPE_STRING, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "PAGEHEIGHT",  FN_PAGEHEIGHT,             FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "PAGEWIDTH",   FN_PAGEWIDTH,              FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "PATH$",       FN_PATH,                   FN_TYPE_STRING, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "POINTX",      FN_POINTX,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "POINTY",      FN_POINTY,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "POS",         FN_POS,                    FN_TYPE_NUMBER, 3, { FN_TYPE_STRING, FN_TYPE_STRING, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "PTX",         FN_POINTX,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "PTY",         FN_POINTY,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "RANDOM",      FN_RND,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "RENDER_ENGINE", FN_RENDER_ENGINE,        FN_TYPE_STRING, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "RGB",         FN_RGB,                    FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "RGB255",      FN_RGB255,                 FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "RGBA",        FN_RGBA,                   FN_TYPE_NUMBER, 4, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE } },
	{ "RGBA255",     FN_RGBA255,                FN_TYPE_NUMBER, 4, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE } },
	{ "RIGHT$",      FN_RIGHT,                  FN_TYPE_STRING, 2, { FN_TYPE_STRING, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "RND",         FN_RND,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "ROUND",       FN_ROUND,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SDIV",        FN_SDIV,                   FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SEC",         FN_SEC,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SECH",        FN_SECH,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SEG$",        FN_SEG,                    FN_TYPE_STRING, 3, { FN_TYPE_STRING, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SGN",         FN_SGN,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SIN",         FN_SIN,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SINC",        FN_SINC,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SINH",        FN_SINH,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SLICE",       FN_SLICE,                  FN_TYPE_DATASET, 3, { FN_TYPE_DATASET, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SMOOTH",      FN_SMOOTH,                 FN_TYPE_DATASET, 2, { FN_TYPE_DATASET, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SPHERICAL_BESSEL_FIRST", FN_SPHERICAL_BESSEL_FIRST, FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SPHERICAL_BESSEL_SECOND", FN_SPHERICAL_BESSEL_SECOND, FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SPHERICAL_HARMONIC", FN_SPHERICAL_HARMONIC, FN_TYPE_NUMBER, 4, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE } },
	{ "SPHERICAL_NEUMANN", FN_SPHERICAL_BESSEL_SECOND, FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SQR",         FN_SQR,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "SQRT",        FN_SQRT,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "TAN",         FN_TAN,                    FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "TANH",        FN_TANH,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "TDEPTH",      FN_TDEPTH,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "THEIGHT",     FN_THEIGHT,                FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "TIME$",       FN_TIME,                   FN_TYPE_STRING, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "TODEG",       FN_TODEG,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "TORAD",       FN_TORAD,                  FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "TWIDTH",      FN_TWIDTH,                 FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "VAL",         FN_VAL,                    FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "WIDTH",       FN_WIDTH,                  FN_TYPE_NUMBER, 1, { FN_TYPE_STRING, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XBAR",        FN_XBAR,                   FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XEND",        FN_XEND,                   FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XG",          FN_XG,                     FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XG3D",        FN_XG3D,                   FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XGRAPH",      FN_XG,                     FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XMAX",        FN_XMAX,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XMIN",        FN_XMIN,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XPOS",        FN_XPOS,                   FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "XY2ANGLE",    FN_XY2ANGLE,               FN_TYPE_NUMBER, 2, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "YEND",        FN_YEND,                   FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "YG",          FN_YG,                     FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "YG3D",        FN_YG3D,                   FN_TYPE_NUMBER, 3, { FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "YGRAPH",      FN_YG,                     FN_TYPE_NUMBER, 1, { FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "YMAX",        FN_YMAX,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "YMIN",        FN_YMIN,                   FN_TYPE_NUMBER, 1, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } },
	{ "YPOS",        FN_YPOS,                   FN_TYPE_NUMBER, 0, { FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE, FN_TYPE_NONE } }
#ifndef _NDEBUG
	,{ "ZZDEBUG_TEST", FN_ZZDEBUG_TEST, FN_TYPE_NUMBER, 3, { FN_TYPE_STRING, FN_TYPE_NUMBER, FN_TYPE_NUMBER, FN_TYPE_NONE, FN_TYPE_NONE } }
#endif
};


//
// -- simple binary serarch
//
int binsearch(char *word, struct keyw tab[], int n)
{
	int cond,low,high,mid;
	low = 0;
	high = n-1;
	while (low <= high) {
		mid = (low+high) / 2;
		if ((cond = str_i_cmp(word,tab[mid].word)) < 0)
			high = mid - 1;
		else if (cond > 0)
			low = mid + 1;
		else
			return mid;
	}
	return 0;
}

// name base lookup
void find_un(char *cp, int *idx,int *ret,int *np,int **plist)
{
	int i;
	i = binsearch(cp,keywfn,NKEYS);
	*idx = keywfn[i].index;
	*ret = keywfn[i].ret;
	*np =  keywfn[i].np;
	*plist = &keywfn[i].p[0];
}

// for debugging - return name for index
const char* find_builtin_function_name(int opcode)
{
    for (int i = 0; i < NKEYS; ++i) {
        if (keywfn[i].index == opcode) {
            return keywfn[i].word;
        }
    }
    return "<unknown>";
}



/* old original
struct keyw keywfn[] = {
	{ " ",           0,             1,0, { 0,0,0,0,0 } },
	{ "+",           1,             1,0, { 0,0,0,0,0 } },
	{ "-",           2,             1,0, { 0,0,0,0,0 } },
	{ "ABS",         3,             1,1, { 1,0,0,0,0 } },
	{ "ACOS",        53,            1,1, { 1,0,0,0,0 } },
	{ "ACOSH",       68,            1,1, { 1,0,0,0,0 } },
	{ "ACOT",        56,            1,1, { 1,0,0,0,0 } },
	{ "ACOTH",       71,            1,1, { 1,0,0,0,0 } },
	{ "ACSC",        58,            1,1, { 1,0,0,0,0 } },
	{ "ACSCH",       73,            1,1, { 1,0,0,0,0 } },
	{ "AIRY_FIRST",  FN_AIRY_FIRST,   		1,1, { 1,0,0,0,0 } },
	{ "AIRY_SECOND", FN_AIRY_SECOND,			1,1, { 1,0,0,0,0 } },
	{ "ARG",         FN_ARG,        1,1, { 1,0,0,0,0 } },
	{ "ARG$",        FN_ARGS,       2,1, { 1,0,0,0,0 } },
	{ "ASEC",        57,            1,1, { 1,0,0,0,0 } },
	{ "ASECH",       72,            1,1, { 1,0,0,0,0 } },
	{ "ASIN",        54,            1,1, { 1,0,0,0,0 } },
	{ "ASINH",       69,            1,1, { 1,0,0,0,0 } },
	{ "ASSOCIATED_LAGUERRE",    FN_ASSOCIATED_LAGUERRE,	1,3, { 1,1,1,0,0 } },
	{ "ASSOCIATED_LEGENDRE",    FN_ASSOCIATED_LEGENDRE,	1,3, { 1,1,1,0,0 } },
	{ "ATAN",        4,             1,1, { 1,0,0,0,0 } },
	{ "ATAN2",       FN_ATAN2,      1,2, { 1,1,0,0,0 } },
	{ "ATANH",       70,            1,1, { 1,0,0,0,0 } },
	{ "ATN",         4,             1,1, { 1,0,0,0,0 } }, // for backward coompatability same as ATAN
	{ "BESSEL_FIRST",    		FN_BESSEL_FIRST,   		1,2, { 1,1,0,0,0 } },
	{ "BESSEL_MODIFIED_FIRST",    FN_BESSEL_MODIFIED_FIRST,    1,2, { 1,1,0,0,0 } },
	{ "BESSEL_MODIFIED_SECOND",    FN_BESSEL_MODIFIED_SECOND,    1,2, { 1,1,0,0,0 } },
	{ "BESSEL_SECOND",   		FN_BESSEL_SECOND,  		1,2, { 1,1,0,0,0 } },
	{ "CBRT",        FN_CBRT,        1,1, { 1,0,0,0,0 } },
	{ "CEIL",        FN_CEIL,        1,1, { 1,0,0,0,0 } },
	{ "CHEBYSHEV_FIRST",   		FN_CHEBYSHEV_FIRST,  	1,2, { 1,1,0,0,0 } },
	{ "CHEBYSHEV_SECOND",   	FN_CHEBYSHEV_SECOND,  	1,2, { 1,1,0,0,0 } },
	{ "CHR$",        52,            2,1, { 1,0,0,0,0 } },
	{ "CLAMP",       FN_CLAMP,       1,3, { 1,1,1,0,0 } },
	{ "CLIP", FN_CLIP, FN_TYPE_DATASET, 3, { FN_TYPE_DATASET, FN_TYPE_NUMBER, FN_TYPE_NUMBER, 0, 0 } },
	{ "CMYK",        FN_CMYK,        1,4, { 1,1,1,1,0 } },
	{ "CODATA",             FN_CODATA,             1,1, { 2,0,0,0,0 } },
	{ "CODATA_UNCERTAINTY", FN_CODATA_UNCERTAINTY, 1,1, { 2,0,0,0,0 } },
	{ "CODATA_UNITS",       FN_CODATA_UNITS,       2,1, { 2,0,0,0,0 } },
	{ "COLOR_INTENSITY", FN_COLOR_INTENSITY, 1,1, { 1,0,0,0,0 } },
	{ "COLORSCALE",   FN_COLOR_SCALE,   1,2, { 1,2,0,0,0 } },
	{ "COPY",       FN_COPY,       FN_TYPE_DATASET,1, { FN_TYPE_DATASET,0,0,0,0 } },
	{ "COS",         5,             1,1, { 1,0,0,0,0 } },
	{ "COSH",        62,            1,1, { 1,0,0,0,0 } },
	{ "COT",         59,            1,1, { 1,0,0,0,0 } },
	{ "COTH",        65,            1,1, { 1,0,0,0,0 } },
	{ "CSC",         61,            1,1, { 1,0,0,0,0 } },
	{ "CSCH",        67,            1,1, { 1,0,0,0,0 } },
	{ "CVTCOLOR",    49,            1,1, { 2,0,0,0,0 } },
	{ "CVTFONT",     50,            1,1, { 2,0,0,0,0 } },
	{ "CVTGRAY",     45,            1,1, { 1,0,0,0,0 } },
	{ "CVTINT",      46,            1,1, { 1,0,0,0,0 } },
	{ "CVTMARKER",   48,            1,1, { 2,0,0,0,0 } },
	{ "CVTRGB",      47,            1,3, { 1,1,1,0,0 } },
	{ "DATAXVALUE",  FN_DATAXVALUE, 1,2, { 2,1,0,0,0 } },
	{ "DATAYVALUE",  FN_DATAYVALUE, 1,2, { 2,1,0,0,0 } },
	{ "DATE$",       6,             2,0, { 0,0,0,0,0 } },
	{ "DERIVATIVE", FN_DERIVATIVE, FN_TYPE_DATASET, 1,{ FN_TYPE_DATASET, 0, 0, 0, 0 } },
	{ "DEVICE$",     51,            2,0, { 0,0,0,0,0 } },
	{ "DOUBLE_FACTORIAL",   	FN_DOUBLE_FACTORIAL,  	1,1, { 1,0,0,0,0 } },
	{ "EOF",         55,            1,1, { 1,0,0,0,0 } },
	{ "ERF",   		 FN_ERF,        			1,1, { 1,0,0,0,0 } },
	{ "ERFC",        FN_ERFC,        1,1, { 1,0,0,0,0 } },
	{ "EVAL",        FN_EVAL,       1,1, { 2,0,0,0,0 } },
	{ "EXP",         7,             1,1, { 1,0,0,0,0 } },
	{ "EXPM1",       FN_EXPM1,       1,1, { 1,0,0,0,0 } },
	{ "FACTORIAL",   FN_FACTORIAL,  			1,1, { 1,0,0,0,0 } },
	{ "FEOF",        55,            1,1, { 1,0,0,0,0 } },
	{ "FILE$",       FN_FILE,       2,0, { 0,0,0,0,0 } },
	{ "FIX",         8,             1,1, { 1,0,0,0,0 } },
	{ "FLOOR",       FN_FLOOR,       1,1, { 1,0,0,0,0 } },
	{ "FONT",        FN_FONT,       1,1, { 2,0,0,0,0 } },
	{ "FORMAT$",     79,            2,2, { 1,2,0,0,0 } },
	{ "GAMMA",       FN_GAMMA,       1,1, { 1,0,0,0,0 } },
	{ "GETENV",      FN_GETENV,     2,1, { 2,0,0,0,0 } },
	{ "HEIGHT",      9,             1,1, { 0,0,0,0,0 } },
	{ "HERMITE",     FN_HERMITE,    			1,2, { 1,1,0,0,0 } },
	{ "HSL",         FN_HSL,         1,3, { 1,1,1,0,0 } },
	{ "HSV",         FN_HSV,         1,3, { 1,1,1,0,0 } },
	{ "HYPOT",       FN_HYPOT,       1,2, { 1,1,0,0,0 } },
	{ "INT",         10,            1,1, { 1,0,0,0,0 } },
	{ "INTEGRAL", FN_INTEGRAL, FN_TYPE_NUMBER, 3,{ FN_TYPE_DATASET, FN_TYPE_NUMBER, FN_TYPE_NUMBER, 0, 0 } },
	{ "INTEGRATE", FN_INTEGRATE, FN_TYPE_DATASET, 1,{ FN_TYPE_DATASET, 0, 0, 0, 0 } },
	{ "IS_CAIRO",     FN_IS_CAIRO,       1,0, { 0,0,0,0,0 } },
	{ "IS_CLOSE",     FN_IS_CLOSE,     1,3, { 1,1,1,0,0 } },
    { "IS_CLOSE_ABS", FN_IS_CLOSE_ABS, 1,3, { 1,1,1,0,0 } },
	{ "IS_GHOSTSCRIPT", FN_IS_GHOSTSCRIPT, 1,0, { 0,0,0,0,0 } },
	{ "ISNAME",      FN_ISNAME,     1,1, { 2,0,0,0,0 } },
    { "JUSTIFY",     FN_JUSTIFY,    1,1, { 2,0,0,0,0 } },
    { "LAGUERRE",    FN_LAGUERRE,   			1,2, { 1,1,0,0,0 } },
	{ "LEFT$",       11,            2,2, { 2,1,0,0,0 } },
	{ "LEGENDRE",    FN_LEGENDRE,   			1,2, { 1,1,0,0,0 } },
	{ "LEN",         12,            1,1, { 2,0,0,0,0 } },
	{ "LERP",        FN_LERP,        1,3, { 1,1,1,0,0 } },
	{ "LINEAR_INTERPOLATE",         FN_LINEAR_INTERPOLATE,         1,5, { 1,1,1,1,1 } },
	{ "LOG",         13,            1,1, { 1,0,0,0,0 } },
	{ "LOG10",       14,            1,1, { 1,0,0,0,0 } },
	{ "LOG1P",       FN_LOG1P,       1,1, { 1,0,0,0,0 } },
	{ "LOG_GAMMA",   FN_LOG_GAMMA,   1,1, { 1,0,0,0,0 } },
	{ "MAX",         FN_MAX,        1,2, { 1,1,0,0,0 } },
	{ "MIN",         FN_MIN,        1,2, { 1,1,0,0,0 } },
	{ "NARGS",       FN_NARGS,      1,0, { 0,0,0,0,0 } },
	{ "NDATA",       FN_NDATA,      FN_TYPE_NUMBER,1, { FN_TYPE_STRING,0,0,0,0 } },
	{ "NDATASETS",   FN_NDATASETS,  1,0, { 0,0,0,0,0 } },
	{ "NORMALIZE", FN_NORMALIZE, FN_TYPE_DATASET, 1,{ FN_TYPE_DATASET, 0, 0, 0, 0 } },
	{ "NOT",         15,            1,1, { 1,0,0,0,0 } },
	{ "NUM$",        16,            2,1, { 1,0,0,0,0 } },
	{ "NUM1$",       17,            2,1, { 1,0,0,0,0 } },
	{ "PAGEHEIGHT",  18,            1,0, { 0,0,0,0,0 } },
	{ "PAGEWIDTH",   19,            1,0, { 0,0,0,0,0 } },
	{ "PATH$",       FN_PATH,       2,0, { 0,0,0,0,0 } },
	{ "POINTX",      77,            1,1, { 2,0,0,0,0 } },
	{ "POINTY",      78,            1,1, { 2,0,0,0,0 } },
	{ "POS",         20,            1,3, { 2,2,1,0,0 } },
	{ "PTX",         77,            1,1, { 2,0,0,0,0 } },
	{ "PTY",         78,            1,1, { 2,0,0,0,0 } },
	{ "RANDOM",      22,             1,1, { 1,0,0,0,0 } },
	{ "RENDER_ENGINE", FN_RENDER_ENGINE, 2,0, { 0,0,0,0,0 } },
	{ "RGB",         47,            1,3, { 1,1,1,0,0 } },
	{ "RGB255",      80,            1,3, { 1,1,1,0,0 } },
	{ "RGBA",        FN_RGBA,       1,4, { 1,1,1,1,0 } },
	{ "RGBA255",     FN_RGBA255,    1,4, { 1,1,1,1,0 } },
	{ "RIGHT$",      21,            2,2, { 2,1,0,0,0 } },
	{ "RND",         22,            1,1, { 1,0,0,0,0 } },
	{ "ROUND",       FN_ROUND,       1,1, { 1,0,0,0,0 } },
	{ "SDIV",        FN_SDIV,       1,2, { 1,1,0,0,0 } },
	{ "SEC",         60,            1,1, { 1,0,0,0,0 } },
	{ "SECH",        66,            1,1, { 1,0,0,0,0 } },
	{ "SEG$",        23,            2,3, { 2,1,1,0,0 } },
	{ "SGN",         24,            1,1, { 1,0,0,0,0 } },
	{ "SIN",         25,            1,1, { 1,0,0,0,0 } },
	{ "SINC",        FN_SINC,        1,1, { 1,0,0,0,0 } },
	{ "SINH",        63,             1,1, { 1,0,0,0,0 } },
	{ "SLICE", FN_SLICE, FN_TYPE_DATASET, 3,{ FN_TYPE_DATASET, FN_TYPE_NUMBER, FN_TYPE_NUMBER, 0, 0 } },
	{ "SMOOTH", FN_SMOOTH, FN_TYPE_DATASET, 2,{ FN_TYPE_DATASET, FN_TYPE_NUMBER, 0, 0, 0 } },
	{ "SPHERICAL_BESSEL_FIRST", FN_SPHERICAL_BESSEL_FIRST, 1,2, { 1,1,0,0,0 } },
	{ "SPHERICAL_BESSEL_SECOND", FN_SPHERICAL_BESSEL_SECOND, 1,2, { 1,1,0,0,0 } },
	{ "SPHERICAL_HARMONIC",    FN_SPHERICAL_HARMONIC,   1,4, { 1,1,1,1,0 } },
	{ "SPHERICAL_NEUMANN", FN_SPHERICAL_BESSEL_SECOND, 1,2, { 1,1,0,0,0 } },
	{ "SQR",         26,            1,1, { 1,0,0,0,0 } },
	{ "SQRT",        27,            1,1, { 1,0,0,0,0 } },
	{ "TAN",         28,            1,1, { 1,0,0,0,0 } },
	{ "TANH",        64,            1,1, { 1,0,0,0,0 } },
	{ "TDEPTH",      29,            1,1, { 2,0,0,0,0 } },
	{ "THEIGHT",     30,            1,1, { 2,0,0,0,0 } },
	{ "TIME$",       31,            2,0, { 0,0,0,0,0 } },
	{ "TODEG",       74,            1,1, { 1,0,0,0,0 } },
	{ "TORAD",       75,            1,1, { 1,0,0,0,0 } },
	{ "TWIDTH",      32,            1,1, { 2,0,0,0,0 } },
	{ "VAL",         33,            1,1, { 2,0,0,0,0 } },
	{ "WIDTH",       34,            1,1, { 0,0,0,0,0 } },
	{ "XBAR",        FN_XBAR,       1,2, { 1,1,0,0,0 } },
	{ "XEND",        35,            1,0, { 0,0,0,0,0 } },
	{ "XG",          36,            1,1, { 1,0,0,0,0 } },
	{ "XG3D",        FN_XG3D,       1,3, { 1,1,1,0,0 } },
	{ "XGRAPH",      36,            1,1, { 1,0,0,0,0 } },
	{ "XMAX",        37,            1,1, { 0,0,0,0,0 } },
	{ "XMIN",        38,            1,1, { 0,0,0,0,0 } },
	{ "XPOS",        39,            1,0, { 0,0,0,0,0 } },
	{ "XY2ANGLE",    FN_XY2ANGLE,   1,2, { 1,1,0,0,0 } },
	{ "YEND",        40,            1,0, { 0,0,0,0,0 } },
	{ "YG",          41,            1,1, { 1,0,0,0,0 } },
	{ "YG3D",        FN_YG3D,       1,3, { 1,1,1,0,0 } },
	{ "YGRAPH",      41,            1,1, { 1,0,0,0,0 } },
	{ "YMAX",        42,            1,1, { 0,0,0,0,0 } },
	{ "YMIN",        43,            1,1, { 0,0,0,0,0 } },
	{ "YPOS",        44,            1,0, { 0,0,0,0,0 } }
	#ifndef _NDEBUG
	,{ "ZZDEBUG_TEST",  FN_ZZDEBUG_TEST, 1,3, { 2,1,1,0,0 } }
	#endif
};

*/
