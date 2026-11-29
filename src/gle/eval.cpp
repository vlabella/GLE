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

#define GRAPHDEF extern
#include <cmath>
#include "all.h"
#include "tokens/stokenizer.h"
#include "core.h"
#include "glearray.h"
#include "mem_limits.h"
#include "var.h"
#include "cutils.h"
#include "gprint.h"
#include "numberformat.h"
#include "keyword.h"
#include "run.h"
#include "fn.h"
#include "polish.h"
#include "file_io.h"
#include "cmdline.h"
#include "graph.h"
#include "sub.h"
#include "file_io.h"
#include "gle-constants.h"
#ifdef _WIN32
#include <time.h>
#endif
// use boost special functions
#include <boost/math/special_functions/factorials.hpp>
#include <boost/math/special_functions/legendre.hpp>
#include <boost/math/special_functions/laguerre.hpp>
#include <boost/math/special_functions/hermite.hpp>
#include <boost/math/special_functions/spherical_harmonic.hpp>
#include <boost/math/special_functions/erf.hpp>
#include <boost/math/special_functions/gamma.hpp>
#include <boost/math/special_functions/bessel.hpp>
#include <boost/math/special_functions/airy.hpp>
#include <boost/math/special_functions/chebyshev.hpp>
#include <boost/math/special_functions/sinc.hpp>

using namespace std;

colortyp colvar;

class GLEDataSet;
GLEDataSet* cloneDataSet(GLEDataSet* source);


#define true (!false)
#define false 0
char *eval_str();
void var_getstr(int varnum,char *s);
//int pass_marker(char *s);
int f_eof(int chn);
void gle_as_a_calculator(vector<string>* exprs);
void output_error_cerr(ParserError& err);
double xg3d(double x, double y, double z);
double yg3d(double x, double y, double z);

/*---------------------------------------------------------------------------*/
/* Expression pcode opcode ranges:                                           */
/*                                                                           */
/*   binary numeric operators : 10 ... 29                                    */
/*   binary string operators  : 30 ... 49                                    */
/*   built-in functions       : FN_BUILTIN_OFFSET ...                        */
/*   user-defined functions   : LOCAL_START_INDEX ...                        */
/*                                                                           */
/* Built-in function opcodes are formed by adding FN_BUILTIN_OFFSET to the   */
/* function ID defined in fn.h. The resulting opcode must be less than       */
/* LOCAL_START_INDEX, which is defined in mem_limits.h.                      */
/*                                                                           */
/* Pcode element types: 1=expression/length, 2=float, 3=numeric variable,    */
/*                      4=string variable, 5=string                          */
/*                                                                           */
/* Input is expression pcode; output is a number or string.                   */
/*---------------------------------------------------------------------------*/

// for debugging
const char *binop[] = { "", "+", "-", "*", "/", "^", "=", "<", "<=", ">", ">=", "<>", ".AND.", ".OR.", "%", "+=", "-=", "*=" , "/=", "++", "--"};

const char* pcodes[] = {
	"",
	"PCODE_EXPR",
	"PCODE_DOUBLE",
	"PCODE_VAR",
	"PCODE_STRVAR",
	"PCODE_STRING",
	"PCODE_OBJECT",
	"PCODE_NEXT_CMD",
	"",                 // value 8 is reserved
	"PCODE_DATASET"
};

string pcode_to_string(int p)
{
	if (p >= 0 && p <= PCODE_DATASET) {
		return pcodes[p];
	}
	return "";
}

/*
moved to fn.h
struct keyw
{
	const char *word;
	int index;
	int ret,np,p[5];
} ;
*/

extern struct keyw keywfn[];

int stk_var[100];
int stk_strlen[100];
char sbuf[512];
char sbuf2[112];
extern int gle_debug;
extern int ndata;
extern CmdLineObj g_CmdLine;

double string_to_number(const std::string& str) {
// FIXME support other numeric formats
	char* pend;
	return strtod(str.c_str(), &pend);
}

std::string format_number_to_string(const std::string& format, double value);
GLERC<GLEColor> memory_cell_to_color(GLEPolish* polish, GLEArrayImpl* stk, GLEMemoryCell* cell, IThrowsError* throwsError, int depth);

unsigned char float_to_color_comp(double value) {
	int color = (int)floor(value*255 + 0.5);
	if (color < 0) color = 0;
	if (color > 255) color = 255;
	return (unsigned char)color;
}

unsigned char float_to_color_comp_255(double value) {
	int color = (int)floor(value + 0.5);
	if (color < 0) color = 0;
	if (color > 255) color = 255;
	return (unsigned char)color;
}

void eval_get_extra_arg_test(int i, const char* type) {
	int max_arg = g_CmdLine.getNbExtraArgs();
	if (max_arg == 0) {
		stringstream s;
		s << "arg" << type << "(" << i << "): no command line arguments given";
		g_throw_parser_error(s.str());
	}
	if (i > max_arg || i <= 0) {
		stringstream s;
		s << "arg" << type << "(" << i << "): argument out of range (1.." << max_arg << ")";
		g_throw_parser_error(s.str());
	}
}

double eval_get_extra_arg_f(int i) {
	eval_get_extra_arg_test(i, "");
	const string& arg = g_CmdLine.getExtraArg(i-1);
	if (!is_float(arg)) {
		stringstream s;
		s << "arg(" << i << "): argument not a floating point number: " << arg;
		g_throw_parser_error(s.str());
	}
	return atof(arg.c_str());
}

const char* eval_get_extra_arg_s(int i) {
	eval_get_extra_arg_test(i, "$");
	return g_CmdLine.getExtraArg(i-1).c_str();
}

void setEvalStack(GLEArrayImpl* stk, int pos, double value) {
	stk->ensure(pos + 1);
	stk->setDouble(pos, value);
}

void setEvalStack(GLEArrayImpl* stk, int pos, const char* value) {
	stk->ensure(pos + 1);
	stk->setObject(pos, new GLEString(value));
}

void setEvalStack(GLEArrayImpl* stk, int pos, const std::string& value) {
	stk->ensure(pos + 1);
	stk->setObject(pos, new GLEString(value));
}

void setEvalStack(GLEArrayImpl* stk, int pos, int value) {
	stk->ensure(pos + 1);
	stk->setDouble(pos, (double)value);
}

void setEvalStack(GLEArrayImpl* stk, int pos, GLEDataObject* value) {
	stk->ensure(pos + 1);
	stk->setObject(pos, value);
}

void setEvalStackBool(GLEArrayImpl* stk, int pos, bool value) {
	stk->ensure(pos + 1);
	stk->setBool(pos, value);
}

double getEvalStackDouble(GLEArrayImpl* stk, int pos) {
	stk->checkType(pos, GLEObjectTypeDouble);
	return stk->getDouble(pos);
}

int getEvalStackInt(GLEArrayImpl* stk, int pos) {
	stk->checkType(pos, GLEObjectTypeDouble);
	return gle_round_int(stk->getDouble(pos));
}

unsigned int getEvalStackUnsignedInt(GLEArrayImpl* stk, int pos) {
	stk->checkType(pos, GLEObjectTypeDouble);
	return static_cast<unsigned int>(gle_round_int(stk->getDouble(pos)));
}

GLEString* getEvalStackGLEString(GLEArrayImpl* stk, int pos) {
	stk->checkType(pos, GLEObjectTypeString);
	return (GLEString*)stk->getObject(pos);
}

GLEColor* getEvalStackColor(GLEArrayImpl* stk, int pos) {
	stk->checkType(pos, GLEObjectTypeColor);
	return (GLEColor*)stk->getObject(pos);
}

std::string getEvalStackStringStd(GLEArrayImpl* stk, int pos) {
	stk->checkType(pos, GLEObjectTypeString);
	return ((GLEString*)stk->getObject(pos))->toUTF8();
}

GLEDataObject* getEvalStackObject(GLEArrayImpl* stk, int pos)
{
    GLEDataObject* object = stk->getObject(pos);
    if (object == NULL) {
        g_throw_parser_error("expected an object but found null");
    }
    return object;
}

GLEDataSet* getEvalStackDataSet(GLEArrayImpl* stk, int pos)
{
    GLEDataObject* object = getEvalStackObject(stk, pos);
    GLEDataSet* data = dynamic_cast<GLEDataSet*>(object);
    if (data == NULL) {
        g_throw_parser_error("expected a dataset");
    }
    return data;
}

void validateIntRange(int value, int from, int to) {
	if (value < from || value > to) {
		std::ostringstream msg;
		msg << "value " << value << " not in range " << from << ", ..., " << to;
		g_throw_parser_error(msg.str());
	}
}

void validateArrayIndexRange(int value, int from, int to) {
	if (value >= 0) {
		validateIntRange(value, from, to);
	} else {
		validateIntRange(value, -to, -from);
	}
}

void complain_operator_type(int op, int type) {
	std::ostringstream msg;
	msg << "operator " << gle_operator_to_string(op) << " does not apply to type '" << gle_object_type_to_string((GLEObjectType)type) << "'";
	g_throw_parser_error(msg.str());
}

void eval_binary_operator_string(GLEArrayImpl* stk, int op, GLEString* a, GLEString* b) {
	switch (op) {
		case BIN_OP_PLUS:
			setEvalStack(stk, stk->last() - 1, a->concat(b));
			break;
		case BIN_OP_EQUALS:
			setEvalStackBool(stk, stk->last() - 1, a->equalsI(b));
			break;
		case BIN_OP_LT:
			setEvalStackBool(stk, stk->last() - 1, a->strICmp(b) < 0);
			break;
		case BIN_OP_LE:
			setEvalStackBool(stk, stk->last() - 1, a->strICmp(b) <= 0);
			break;
		case BIN_OP_GT:
			setEvalStackBool(stk, stk->last() - 1, a->strICmp(b) > 0);
			break;
		case BIN_OP_GE:
			setEvalStackBool(stk, stk->last() - 1, a->strICmp(b) >= 0);
			break;
		case BIN_OP_NOT_EQUALS:
			setEvalStackBool(stk, stk->last() - 1, !a->equalsI(b));
			break;
		case BIN_OP_DOT:
			{
				GLERC<GLEString> dot(new GLEString("."));
				GLERC<GLEString> temp(a->concat(dot.get()));
				setEvalStack(stk, stk->last() - 1, temp->concat(b));
			}
			break;
		default:
			complain_operator_type(op, GLEObjectTypeString);
			break;
	}
}
// constants defined in polish.h
void eval_binary_operator_double(GLEArrayImpl* stk, int op, double a, double b) {
	//cout << "EVALDOUBLE " << binop[op]<<":"<<op<<" "<<a<<" "<<b<<endl;
	switch (op) {
		case BIN_OP_PLUS:
			setEvalStack(stk, stk->last() - 1, a + b);
			break;
		case BIN_OP_MINUS:
			setEvalStack(stk, stk->last() - 1, a - b);
			break;
		case BIN_OP_MULTIPLY:
			setEvalStack(stk, stk->last() - 1, a * b);
			break;
		case BIN_OP_DIVIDE:
			// do not test on divide by zero, otherwise "let"
			// cannot plot functions with divide by zero anymore
			setEvalStack(stk, stk->last() - 1, a / b);
			break;
		case BIN_OP_POW:
			setEvalStack(stk, stk->last() - 1, pow(a, b));
			break;
		case BIN_OP_EQUALS:
			setEvalStackBool(stk, stk->last() - 1, a == b);
			break;
		case BIN_OP_LT:
			setEvalStackBool(stk, stk->last() - 1, a < b);
			break;
		case BIN_OP_LE:
			setEvalStackBool(stk, stk->last() - 1, a <= b);
			break;
		case BIN_OP_GT:
			setEvalStackBool(stk, stk->last() - 1, a > b);
			break;
		case BIN_OP_GE:
			setEvalStackBool(stk, stk->last() - 1, a >= b);
			break;
		case BIN_OP_NOT_EQUALS:
			setEvalStackBool(stk, stk->last() - 1, a != b);
			break;
		case BIN_OP_MOD:
			setEvalStack(stk, stk->last() - 1, gle_round_int(a) % gle_round_int(b));
			break;
		case BIN_OP_PLUS_EQUALS:
			setEvalStack(stk, stk->last() - 1, a += b);
			break;
		case BIN_OP_MINUS_EQUALS:
			setEvalStack(stk, stk->last() - 1, a -= b);
			break;
		case BIN_OP_MULTIPLY_EQUALS:
			setEvalStack(stk, stk->last() - 1, a *= b);
			break;
		case BIN_OP_DIVIDE_EQUALS:
			setEvalStack(stk, stk->last() - 1, a /= b);
			break;
		case BIN_OP_PLUS_PLUS:
			setEvalStack(stk, stk->last() - 1, a++ );
			break;
		case BIN_OP_MINUS_MINUS:
			setEvalStack(stk, stk->last() - 1, a-- );
			break;
		default:
			complain_operator_type(op, GLEObjectTypeDouble);
			break;
	}
	//cout << "EVALDOUBLE " << binop[op]<<":"<<op<<" "<<a<<" "<<b<<endl;
}

void eval_binary_operator_bool(GLEArrayImpl* stk, int op, bool a, bool b) {
	switch (op) {
		case BIN_OP_AND:
			setEvalStackBool(stk, stk->last() - 1, a && b);
			break;
		case BIN_OP_OR:
			setEvalStackBool(stk, stk->last() - 1, a || b);
			break;
		default:
			complain_operator_type(op, GLEObjectTypeDouble);
			break;
	}
}

void eval_unary_operator_double(GLEArrayImpl* stk, int op, double a)
{
	switch (op) {
		case BIN_OP_PLUS_PLUS:
			setEvalStack(stk, stk->last(), ++a );
			break;
		case BIN_OP_MINUS_MINUS:
			setEvalStack(stk, stk->last(), --a );
			break;
		default:
			complain_operator_type(op, GLEObjectTypeDouble);
			break;
	}
}

void eval_unary_operator_bool(GLEArrayImpl* stk, int op, bool a)
{
	// C++17 defines ++ for bool types but not --  Not sure if this impacts GLE - but here for completeness
	// but gcc on linux does not support it so this is a noop
	switch (op) {
		//case BIN_OP_PLUS_PLUS:
			//a++;
		//	setEvalStack(stk, stk->last(), a );
		//	break;
		default:
			complain_operator_type(op, GLEObjectTypeDouble);
			break;
	}
}


void eval_unary_operator(GLEArrayImpl* stk, int op)
{
	// a OP
	GLEMemoryCell* a = stk->get(stk->last());
	int a_type = gle_memory_cell_type(a);
	switch (a_type) {
		case GLEObjectTypeDouble:
			eval_unary_operator_double(stk, op, a->Entry.DoubleVal);
			break;
		case GLEObjectTypeBool:
			eval_unary_operator_bool(stk, op, a->Entry.BoolVal);
			break;
		default:
			complain_operator_type(op, a_type);
			break;
	}
	//stk->decrementSize(1);
}

void eval_binary_operator(GLEArrayImpl* stk, int op) {
	// a OP b
	GLEMemoryCell* a = stk->get(stk->last() - 1);
	int a_type = gle_memory_cell_type(a);
	GLEMemoryCell* b = stk->get(stk->last());
	int b_type = gle_memory_cell_type(b);
	if (a_type == b_type) {
		switch (a_type) {
			case GLEObjectTypeDouble:
				eval_binary_operator_double(stk, op, a->Entry.DoubleVal, b->Entry.DoubleVal);
				break;
			case GLEObjectTypeString:
				eval_binary_operator_string(stk, op, (GLEString*)a->Entry.ObjectVal, (GLEString*)b->Entry.ObjectVal);
				break;
			case GLEObjectTypeBool:
				eval_binary_operator_bool(stk, op, a->Entry.BoolVal, b->Entry.BoolVal);
				break;
			default:
				complain_operator_type(op, a_type);
				break;
		}
	} else if (op == BIN_OP_PLUS && (a_type == GLEObjectTypeString || b_type == GLEObjectTypeString)) {
		GLERC<GLEString> a_str(stk->getString(stk->last() - 1));
		GLERC<GLEString> b_str(stk->getString(stk->last()));
		eval_binary_operator_string(stk, op, a_str.get(), b_str.get());
	} else {
		std::ostringstream msg;
		msg << "operator " << gle_operator_to_string(op)
			<< " does not apply to types '" << gle_object_type_to_string((GLEObjectType)a_type)
			<< "' and '" << gle_object_type_to_string((GLEObjectType)b_type) << "'";
		g_throw_parser_error(msg.str());
	}
	stk->decrementSize(1);
}

static unsigned int getEvalPositiveSeriesInt(GLEArrayImpl* stk, int pos, const char* error)
{
    const double value = getEvalStackDouble(stk, pos);
    if (!std::isfinite(value) || value < 1.0 ||
        value > static_cast<double>((std::numeric_limits<int>::max)()) ||
        std::trunc(value) != value) {
        g_throw_parser_error(error);
    }
    return static_cast<unsigned int>(value);
}

void eval_pcode_loop(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int plen) {
	if (plen > 1000) {
		gprint("Expression is suspiciously long %d \n",plen);
	}
	union {double d; int l[2];} both;
	double x1, y1, x2, y2;
	double xx, yy;
	int i, j;
	//cout << endl << "plen " << plen << endl;
	for (int c = 0; c < plen; c++) {
	  //cout << "pos: " << c << " pcode: " << pcode[c] <<" "<<pcode_to_string(pcode[c])<< endl;
	  switch (pcode[c]) {
		/*
		..
		Special commands 1..9  -------------------------------
		..
		*/
		case PCODE_EXPR:	/* Start of another expression (function param) */
			c++;	/* skip over exp length */
			break;
		case PCODE_DOUBLE: /* Floating point number follows */
			both.l[0] = *(pcode+(++c));
			both.l[1] = *(pcode+(++c));
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), both.d);
 			dbg gprint("Got float %f %d %f \n",getEvalStackDouble(stk, stk->last()),stk->last(),*(pcode+(c)));
			break;
		case PCODE_VAR: /* Floating_point variable number follows */
		case PCODE_STRVAR: /* string variable number follows */
			i = *(pcode + (++c));
			stk->incrementSize(1);
			stk->ensure(stk->size());
			getVarsInstance()->get(i, stk->get(stk->last()));
			//cout << i << ":"<<stk->get(stk->last())<<endl;
			//gprint("Got variable %f %d %f \n",getEvalStackDouble(stk, stk->last()),stk->last(),*(pcode+(c)));
			break;
		case PCODE_STRING: /* Null terminated string follows (int aligned) */
			c++;
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), eval_str(pcode, &c));
			break;
		case PCODE_OBJECT:
			i = *(pcode+(++c));
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), pclist->get(i));
			break;
		case PCODE_DATASET:
			{
		    const int datasetID = *(pcode+(++c));
		    if (datasetID <= 0 || datasetID >= MAX_NB_DATA || dp[datasetID] == NULL) {
				ostringstream msg;
				msg << "dataset d" << datasetID << " not defined";
				g_throw_parser_error(msg.str());
			}
			// -- original  - crashes with nested functons that return data series
		    // stk->incrementSize(1);
		    // setEvalStack(stk,stk->last(), dp[datasetID]);
		    //
			// -- mod for nested data series return functions such as copy(copy(d1))
			//
		    // dp[] holds raw pointers, not counted references. Pushing dp[id]
			// directly lets the evaluator delete it on the last release,
			// leaving a dangling registry entry. Push a snapshot instead.
			// TODO: Make dp[] hold counted references and replace direct deletes
			// with releases before removing this copy-on-load.
			GLERC<GLEDataSet> value(cloneDataSet(dp[datasetID]));
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), value.get());
			}
		    break;
		/*
			Binary operators 10..29 (now 31) -----------------------
		*/
		case BIN_OP_PLUS + BINARY_OPERATOR_OFFSET:
		case BIN_OP_MINUS + BINARY_OPERATOR_OFFSET:
		case BIN_OP_MULTIPLY + BINARY_OPERATOR_OFFSET:
		case BIN_OP_DIVIDE + BINARY_OPERATOR_OFFSET:
		case BIN_OP_POW + BINARY_OPERATOR_OFFSET:
		case BIN_OP_EQUALS + BINARY_OPERATOR_OFFSET:
		case BIN_OP_LT + BINARY_OPERATOR_OFFSET:
		case BIN_OP_LE + BINARY_OPERATOR_OFFSET:
		case BIN_OP_GT + BINARY_OPERATOR_OFFSET:
		case BIN_OP_GE + BINARY_OPERATOR_OFFSET:
		case BIN_OP_NOT_EQUALS + BINARY_OPERATOR_OFFSET:
		case BIN_OP_AND + BINARY_OPERATOR_OFFSET:
		case BIN_OP_OR + BINARY_OPERATOR_OFFSET:
		case BIN_OP_MOD + BINARY_OPERATOR_OFFSET:
		case BIN_OP_DOT + BINARY_OPERATOR_OFFSET:
		case BIN_OP_PLUS_EQUALS + BINARY_OPERATOR_OFFSET:
		case BIN_OP_MINUS_EQUALS + BINARY_OPERATOR_OFFSET:
		case BIN_OP_MULTIPLY_EQUALS + BINARY_OPERATOR_OFFSET:
		case BIN_OP_DIVIDE_EQUALS + BINARY_OPERATOR_OFFSET:  // 29
			eval_binary_operator(stk, pcode[c] - BINARY_OPERATOR_OFFSET);
			break;
		case BIN_OP_PLUS_PLUS + BINARY_OPERATOR_OFFSET: 	 // 30
		case BIN_OP_MINUS_MINUS + BINARY_OPERATOR_OFFSET:	 // 31
			eval_unary_operator(stk, pcode[c] - BINARY_OPERATOR_OFFSET);
			break;
		//
		// -- Built-in function evaluation
		//
		// Built-in function indices defined in fn.cpp and fn.h start at 1.
		// In expression pcode, FN_BUILTIN_OFFSET is added to each index
		// to distinguish built-in functions from other opcodes.
		// FN_BUILTIN_OFFSET is historically 60.
		//
		case FN_PLUS:                 /* unary plus */
			break;
		case FN_MINUS:                /* unary minus */
			setEvalStack(stk, stk->last(), -getEvalStackDouble(stk, stk->last()));
			break;
		case FN_ABS:                  /* ABS */
			setEvalStack(stk, stk->last(), fabs(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_NOT:                   /* NOT */
			setEvalStack(stk, stk->last(), !(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ATAN:                 /* ATAN / ATN */
			setEvalStack(stk, stk->last(), atan(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ACOS:                 /* ACOS */
			setEvalStack(stk, stk->last(), acos(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ASIN:                 /* ASIN */
			setEvalStack(stk, stk->last(), asin(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_COS:                  /* COS */
			setEvalStack(stk, stk->last(), cos(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ACOT:                 /* ACOT */
			setEvalStack(stk, stk->last(), 1.0/atan(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ASEC:                 /* ASEC */
			setEvalStack(stk, stk->last(), 1.0/acos(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ACSC:                 /* ACSC */
			setEvalStack(stk, stk->last(), 1.0/asin(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_COT:                  /* COT */
			setEvalStack(stk, stk->last(), 1.0/tan(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_SEC:                  /* SEC */
			setEvalStack(stk, stk->last(), 1.0/cos(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_CSC:                  /* CSC */
			setEvalStack(stk, stk->last(), 1.0/sin(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_COSH:                 /* COSH */
			setEvalStack(stk, stk->last(), cosh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_SINH:                 /* SINH */
			setEvalStack(stk, stk->last(), sinh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_TANH:                 /* TANH */
			setEvalStack(stk, stk->last(), tanh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_COTH:                 /* COTH */
			setEvalStack(stk, stk->last(), 1.0/tanh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_SECH:                 /* SECH */
			setEvalStack(stk, stk->last(), 1.0/cosh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_CSCH:                 /* CSCH */
			setEvalStack(stk, stk->last(), 1.0/sinh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ACOSH:                /* ACOSH */
			setEvalStack(stk, stk->last(), acosh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ASINH:                /* ASINH */
			setEvalStack(stk, stk->last(), asinh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ATANH:                /* ATANH */
			setEvalStack(stk, stk->last(), atanh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ACOTH:                /* ACOTH */
			setEvalStack(stk, stk->last(), 1.0/atanh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ASECH:                /* ASECH */
			setEvalStack(stk, stk->last(), 1.0/acosh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ACSCH:                /* ACSCH */
			setEvalStack(stk, stk->last(), 1.0/asinh(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_TODEG:                /* TODEG */
			setEvalStack(stk, stk->last(), getEvalStackDouble(stk, stk->last())*180.0/GLE_PI);
			break;
		case FN_TORAD:                /* TORAD */
			setEvalStack(stk, stk->last(), getEvalStackDouble(stk, stk->last())*GLE_PI/180.0);
			break;
		case FN_EVAL: /* eval */
			{
				std::string toEval(getEvalStackStringStd(stk, stk->last()));
				stk->set(stk->last(), get_global_polish()->evalGeneric(stk, toEval.c_str()));
			}
			break;
		case FN_ARG: /* arg */
			setEvalStack(stk, stk->last(), eval_get_extra_arg_f((int)getEvalStackDouble(stk, stk->last())));
			break;
		case FN_ARGS: /* arg$ */
			setEvalStack(stk, stk->last(), (char*)eval_get_extra_arg_s((int)getEvalStackDouble(stk, stk->last())));
			break;
		case FN_NARGS: /* narg */
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), g_CmdLine.getNbExtraArgs());
			break;
		case FN_MIN: /* min */
			stk->decrementSize(1);
			if (getEvalStackDouble(stk, stk->last()+1) < getEvalStackDouble(stk, stk->last())) setEvalStack(stk, stk->last(), getEvalStackDouble(stk, stk->last()+1));
			break;
		case FN_MAX: /* max */
			stk->decrementSize(1);
			if (getEvalStackDouble(stk, stk->last()+1) > getEvalStackDouble(stk, stk->last())) setEvalStack(stk, stk->last(), getEvalStackDouble(stk, stk->last()+1));
			break;
		case FN_CLAMP:
			{
			const double value   = getEvalStackDouble(stk, stk->last() - 2);
			const double minimum = getEvalStackDouble(stk, stk->last() - 1);
			const double maximum = getEvalStackDouble(stk, stk->last());
			if (minimum > maximum) {
				g_throw_parser_error(
					"clamp: minimum must not be greater than maximum"
				);
			}
			double result = value;
			if (result < minimum) {
				result = minimum;
			} else if (result > maximum) {
				result = maximum;
			}
			stk->decrementSize(2);
			setEvalStack(stk, stk->last(), result);
			}
			break;
		case FN_IS_CLOSE:
			{
                const double a         = getEvalStackDouble(stk, stk->last() - 2);
                const double b         = getEvalStackDouble(stk, stk->last() - 1);
                const double tolerance = getEvalStackDouble(stk, stk->last());
				if (tolerance < 0.0) {
					g_throw_parser_error(
						"is_close: relative tolerance must be non-negative"
					);
				}
				const double difference = std::fabs(a - b);
				const double scale = std::max(std::fabs(a), std::fabs(b));
				const bool result =	difference <= tolerance * scale;
				stk->decrementSize(2);
				setEvalStackBool(stk, stk->last(), result);
			}
			break;
		case FN_IS_CLOSE_ABS:
			{
                const double a         = getEvalStackDouble(stk, stk->last() - 2);
                const double b         = getEvalStackDouble(stk, stk->last() - 1);
                const double tolerance = getEvalStackDouble(stk, stk->last());
				if (tolerance < 0.0) {
					g_throw_parser_error(
						"is_close_abs: absolute tolerance must be non-negative"
					);
				}
				const bool result =	std::fabs(a - b) <= tolerance;
				stk->decrementSize(2);
				setEvalStackBool(stk, stk->last(), result);
			}
			break;
		case FN_LERP:
			{
                const double a      = getEvalStackDouble(stk, stk->last() - 2);
                const double b      = getEvalStackDouble(stk, stk->last() - 1);
                const double t      = getEvalStackDouble(stk, stk->last());
                const double result = a + t * (b - a);
				stk->decrementSize(2);
				setEvalStack(stk, stk->last(), result);
			}
			break;
		case FN_LINEAR_INTERPOLATE:
			{
                const double value = getEvalStackDouble(stk, stk->last() - 4);
                const double x1    = getEvalStackDouble(stk, stk->last() - 3);
                const double x2    = getEvalStackDouble(stk, stk->last() - 2);
                const double y1    = getEvalStackDouble(stk, stk->last() - 1);
                const double y2    = getEvalStackDouble(stk, stk->last());
				if (x1 == x2) {
					g_throw_parser_error(
						"interpolate: input range must not have zero length"
					);
				}
                const double t      = (value - x1) / (x2 - x1);
                const double result = y1 + t * (y2 - y1);
				stk->decrementSize(4);
				setEvalStack(stk, stk->last(), result);
			}
			break;
		case FN_SDIV: /* sdiv */
			if (getEvalStackDouble(stk, stk->last()) == 0.0) setEvalStack(stk, stk->last()-1, 0.0);
			else setEvalStack(stk, stk->last()-1, getEvalStackDouble(stk, stk->last()-1) / getEvalStackDouble(stk, stk->last()));
			stk->decrementSize(1);
			break;
		case FN_XBAR: /* bar x position */
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), graph_bar_pos(getEvalStackDouble(stk, stk->last()), getEvalStackInt(stk, stk->last() + 1), 1));
			break;
		case FN_XY2ANGLE:
			stk->decrementSize(1);
			xy_polar(getEvalStackDouble(stk, stk->last()), getEvalStackDouble(stk, stk->last()+1), &x1, &y1);
			setEvalStack(stk, stk->last(), y1);
			break;
		case FN_ATAN2:
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), myatan2(getEvalStackDouble(stk, stk->last()), getEvalStackDouble(stk, stk->last()+1)));
			break;
		case FN_ISNAME:
			setEvalStackBool(stk, stk->last(), getGLERunInstance()->is_name(getEvalStackGLEString(stk, stk->last())));
			break;
		case FN_FACTORIAL:
			setEvalStack(stk, stk->last(), boost::math::factorial<double>(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_DOUBLE_FACTORIAL:
			setEvalStack(stk, stk->last(), boost::math::double_factorial<double>(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_HERMITE:
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), boost::math::hermite(getEvalStackInt(stk, stk->last()), getEvalStackDouble(stk, stk->last()+1)));
			break;
		case FN_LAGUERRE:
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), boost::math::laguerre(getEvalStackInt(stk, stk->last()), getEvalStackDouble(stk, stk->last()+1)));
			break;
		case FN_ASSOCIATED_LAGUERRE:
			stk->decrementSize(2);
			setEvalStack(stk, stk->last(), boost::math::laguerre(getEvalStackInt(stk, stk->last()), getEvalStackInt(stk, stk->last()+1), getEvalStackDouble(stk, stk->last()+2)));
			break;
		case FN_LEGENDRE:
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), boost::math::legendre_p(getEvalStackInt(stk, stk->last()), getEvalStackDouble(stk, stk->last()+1)));
			break;
		case FN_ASSOCIATED_LEGENDRE:
			stk->decrementSize(2);
			setEvalStack(stk, stk->last(), boost::math::legendre_p(getEvalStackInt(stk, stk->last()), getEvalStackInt(stk, stk->last()+1), getEvalStackDouble(stk, stk->last()+2)));
			break;
		case FN_BESSEL_FIRST:
		    stk->decrementSize(1);
		    setEvalStack(
		        stk,
		        stk->last(),
		        boost::math::cyl_bessel_j(
		            getEvalStackDouble(stk, stk->last()),
		            getEvalStackDouble(stk, stk->last() + 1)
		        )
		    );
		    break;
		case FN_BESSEL_MODIFIED_FIRST:
		    stk->decrementSize(1);
		    setEvalStack(
		        stk,
		        stk->last(),
		        boost::math::cyl_bessel_i(
		            getEvalStackDouble(stk, stk->last()),
		            getEvalStackDouble(stk, stk->last() + 1)
		        )
		    );
		    break;
		case FN_BESSEL_MODIFIED_SECOND:
		    stk->decrementSize(1);
		    setEvalStack(
		        stk,
		        stk->last(),
		        boost::math::cyl_bessel_k(
		            getEvalStackDouble(stk, stk->last()),
		            getEvalStackDouble(stk, stk->last() + 1)
		        )
		    );
	    break;
		case FN_BESSEL_SECOND:
		    stk->decrementSize(1);
		    setEvalStack(
		        stk,
		        stk->last(),
		        boost::math::cyl_neumann(
		            getEvalStackDouble(stk, stk->last()),
		            getEvalStackDouble(stk, stk->last() + 1)
		        )
		    );
	    break;
		case FN_SPHERICAL_BESSEL_FIRST:
			{
			stk->decrementSize(1);
			int n = getEvalStackInt(stk, stk->last());
			if (n < 0) {
			    g_throw_parser_error("spherical Bessel order must be non-negative");
			}
			setEvalStack(
			    stk,
			    stk->last(),
			    boost::math::sph_bessel(
			        static_cast<unsigned int>(n),
			        getEvalStackDouble(stk, stk->last() + 1)
			    )
			);
			}
	    break;
		case FN_SPHERICAL_BESSEL_SECOND:
			{
			int n = getEvalStackInt(stk, stk->last());
			if (n < 0) {
			    g_throw_parser_error("spherical Bessel order must be non-negative");
			}
			setEvalStack(
			    stk,
			    stk->last(),
			    boost::math::sph_neumann(
			        static_cast<unsigned int>(n),
			        getEvalStackDouble(stk, stk->last() + 1)
			    )
			);
			}
	    break;
		case FN_SPHERICAL_HARMONIC:
			stk->decrementSize(3);
			setEvalStack(stk, stk->last(),
				boost::math::spherical_harmonic_r(
					getEvalStackInt(stk, stk->last()), getEvalStackInt(stk, stk->last()+1), getEvalStackDouble(stk, stk->last()+2), getEvalStackDouble(stk, stk->last()+3)
					)
				);
			break;
		case FN_ERF:
			setEvalStack(stk, stk->last(), erf(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_AIRY_FIRST:
			setEvalStack(stk, stk->last(), boost::math::airy_ai( getEvalStackDouble(stk, stk->last()) ) );
			break;
		case FN_AIRY_SECOND:
			setEvalStack(stk, stk->last(), boost::math::airy_bi( getEvalStackDouble(stk, stk->last()) ) );
			break;
		case FN_CHEBYSHEV_FIRST:
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), boost::math::chebyshev_t( getEvalStackUnsignedInt(stk, stk->last()), getEvalStackDouble(stk, stk->last()+1)));
			break;
		case FN_CHEBYSHEV_SECOND:
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), boost::math::chebyshev_u( getEvalStackUnsignedInt(stk, stk->last()), getEvalStackDouble(stk, stk->last()+1)));
			break;
		case FN_CBRT:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	std::cbrt(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_CEIL:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	std::ceil(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_ERFC:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	boost::math::erfc(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_EXPM1:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	std::expm1(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_FLOOR:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	std::floor(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_GAMMA:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	boost::math::tgamma(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_HYPOT:
	    	stk->decrementSize(1);
	    	setEvalStack(
		        stk,
		        stk->last(),
	    	    std::hypot(
	        	    getEvalStackDouble(stk, stk->last()),
	            getEvalStackDouble(stk, stk->last() + 1)
	        )
	    );
	    break;
		case FN_LOG1P:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	std::log1p(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_LOG_GAMMA:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	boost::math::lgamma(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_ROUND:
		    setEvalStack(
		        stk,
	    	    stk->last(),
	        	std::round(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
		case FN_SINC:
	    	setEvalStack(
	        stk,
	        stk->last(),
	        boost::math::sinc_pi(
	            getEvalStackDouble(stk, stk->last())
	        )
	    );
	    break;
   		case FN_CODATA:
			setEvalStack(
				stk,
				stk->last(),
				gle_codata(
					getEvalStackStringStd(stk, stk->last())
				)
			);
			break;
		case FN_CODATA_UNCERTAINTY:
			setEvalStack(
				stk,
				stk->last(),
				gle_codata_uncertainty(
					getEvalStackStringStd(stk, stk->last())
				)
			);
			break;
		case FN_CODATA_UNITS:
			setEvalStack(
				stk,
				stk->last(),
				gle_codata_units(
					getEvalStackStringStd(stk, stk->last())
				)
			);
			break;
		case FN_POINTX:                /* POINTX / PTX */
			{
				GLEPoint pt;
				getGLERunInstance()->name_to_point(getEvalStackGLEString(stk, stk->last()), &pt);
				setEvalStack(stk, stk->last(), pt.getX());
			}
			break;
		case FN_POINTY:                /* POINTY / PTY */
			{
				GLEPoint pt;
				getGLERunInstance()->name_to_point(getEvalStackGLEString(stk, stk->last()), &pt);
				setEvalStack(stk, stk->last(), pt.getY());
			}
			break;
		case FN_FORMAT:                /* FORMAT$ */
			stk->decrementSize(1);
			setEvalStack(stk, stk->last(), format_number_to_string(getEvalStackStringStd(stk, stk->last()+1), getEvalStackDouble(stk, stk->last())));
			break;
		case FN_GETENV:                /* GETENV */
			{
				string result;
				GLEGetEnv(getEvalStackStringStd(stk, stk->last()), result);
				setEvalStack(stk, stk->last(), result);
			}
			break;
		case FN_DATE:                  /* DATE$ */
			{
				time_t today;
				time(&today);
				strcpy(sbuf2,ctime(&today));
				strcpy(sbuf,sbuf2);
				strcpy(sbuf+11,sbuf2+20);
				sbuf[strlen(sbuf)-1] = 0;
				stk->incrementSize(1);
				setEvalStack(stk, stk->last(), sbuf);
			}
			break;
		case FN_DEVICE:                /* DEVICE$ */
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), g_get_type());
			break;
		case FN_EOF:                   /* EOF / FEOF */
			setEvalStack(stk, stk->last(), f_eof((int) getEvalStackDouble(stk, stk->last())));
			break;
		case FN_EXP:                   /* EXP */
			setEvalStack(stk, stk->last(), exp(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_FIX:                   /* FIX */
			setEvalStack(stk, stk->last(), floor(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_HEIGHT:                /* HEIGHT */
			getGLERunInstance()->name_to_size(getEvalStackGLEString(stk, stk->last()), &x1, &y1);
			setEvalStack(stk, stk->last(), y1);
			break;
		case FN_INT:                   /* INT */
			setEvalStack(stk, stk->last(), floor(fabs(getEvalStackDouble(stk, stk->last())))
				*( (getEvalStackDouble(stk, stk->last())>=0)?1:-1 ) );
			break;
		case FN_CHR:                   /* CHR$ */
			{
				GLERC<GLEString> str(new GLEString());
				str->setSize(1);
				str->set(0, getEvalStackInt(stk, stk->last()));
				setEvalStack(stk, stk->last(), str.get());
			}
			break;
		case FN_LEFT:                  /* LEFT$ */
			{
				int number = getEvalStackInt(stk, stk->last());
				GLEString* str = getEvalStackGLEString(stk, stk->last() - 1);
				validateIntRange(number, 0, str->length());
				stk->decrementSize(1);
				setEvalStack(stk, stk->last(), str->substringWithLength(0, number));
			}
			break;
		case FN_LEN:                   /* LEN */
			setEvalStack(stk, stk->last(), (int)getEvalStackGLEString(stk, stk->last())->length());
			break;
		case FN_LOG:                   /* LOG */
			setEvalStack(stk, stk->last(), log(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_LOG10:                 /* LOG10 */
			setEvalStack(stk, stk->last(), log10(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_NUM:                   /* NUM$ */
			sprintf(sbuf,"%g",getEvalStackDouble(stk, stk->last()));
			setEvalStack(stk, stk->last(), sbuf);
			break;
		case FN_NUM1:                  /* NUM1$ */
			sprintf(sbuf,"%g ",getEvalStackDouble(stk, stk->last()));
			setEvalStack(stk, stk->last(), sbuf);
			break;
		case FN_PAGEHEIGHT:            /* PAGEHEIGHT */
			g_get_usersize(&xx, &yy);
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), yy);
			break;
		case FN_PAGEWIDTH:             /* PAGEWIDTH */
			g_get_usersize(&xx, &yy);
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), xx);
			break;
		case FN_POS:                   /* POS */
			{
				int from = getEvalStackInt(stk, stk->last());
				GLERC<GLEString> needle(getEvalStackGLEString(stk, stk->last() - 1));
				GLEString* hayStack(getEvalStackGLEString(stk, stk->last() - 2));
				validateArrayIndexRange(from, 1, hayStack->length());
				stk->decrementSize(2);
				setEvalStack(stk, stk->last(), hayStack->find(needle.get(), hayStack->toStringIndex(from)) + 1);
			}
			break;
		case FN_RIGHT:                 /* RIGHT$ */
			{
				int number = getEvalStackInt(stk, stk->last());
				GLEString* str = getEvalStackGLEString(stk, stk->last() - 1);
				validateIntRange(number, 0, str->length());
				stk->decrementSize(1);
				setEvalStack(stk, stk->last(), str->substringWithLength(str->toStringIndex(-number), number));
			}
			break;
		case FN_RND:                   /* RND / RANDOM */
			setEvalStack(stk, stk->last(), ((double) rand()/(double)RAND_MAX)*getEvalStackDouble(stk, stk->last()));
			break;
		case FN_SEG:                   /* SEG$ */
			{
				int from = getEvalStackInt(stk, stk->last() - 1);
				int to = getEvalStackInt(stk, stk->last());
				GLEString* str = getEvalStackGLEString(stk, stk->last() - 2);
				validateArrayIndexRange(from, 1, str->length());
				validateArrayIndexRange(to, 1, str->length());
				stk->decrementSize(2);
				setEvalStack(stk, stk->last(), str->substring(str->toStringIndex(from), str->toStringIndex(to)));
			}
			break;
		case FN_SGN:                   /* SGN */
			if (getEvalStackDouble(stk, stk->last())>=0) setEvalStack(stk, stk->last(), 1);
			else setEvalStack(stk, stk->last(), -1);
			break;
		case FN_SIN:                   /* SIN */
			setEvalStack(stk, stk->last(), sin(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_SQR:                   /* SQR */
			setEvalStack(stk, stk->last(), getEvalStackDouble(stk, stk->last()) * getEvalStackDouble(stk, stk->last()));
			break;
		case FN_SQRT:                  /* SQRT */
			setEvalStack(stk, stk->last(), sqrt(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_TAN:                   /* TAN */
			setEvalStack(stk, stk->last(), tan(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_TDEPTH:                /* TDEPTH */
			g_get_xy(&xx,&yy);
			g_measure(getEvalStackStringStd(stk, stk->last()),&x1,&x2,&y2,&y1);
			setEvalStack(stk, stk->last(), y1);
			break;
		case FN_THEIGHT:               /* THEIGHT */
			g_get_xy(&xx,&yy);
			g_measure(getEvalStackStringStd(stk, stk->last()),&x1,&x2,&y2,&y1);
			setEvalStack(stk, stk->last(), y2);
			break;
		case FN_TIME:                  /* TIME$ */
			{
				time_t today;
				time(&today);
				ncpy(sbuf,ctime(&today)+11,9);
				stk->incrementSize(1);
				setEvalStack(stk, stk->last(), sbuf);
			}
			break;
		case FN_FILE:                  /* FILE$ */
			{
				string tmp_s = getGLERunInstance()->getScript()->getLocation()->getMainName();
				stk->incrementSize(1);
				setEvalStack(stk, stk->last(), tmp_s.c_str());
			}
			break;
		case FN_PATH: /* path$ */
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), getGLERunInstance()->getScript()->getLocation()->getDirectory().c_str());
			break;
		case FN_FONT:                  /* FONT */
			setEvalStackBool(stk, stk->last(), check_has_font(getEvalStackStringStd(stk, stk->last())) != 0);
			break;
		case FN_TWIDTH:                /* TWIDTH */
			g_measure(getEvalStackStringStd(stk, stk->last()),&x1,&x2,&y1,&y2);
			setEvalStack(stk, stk->last(), x2-x1);
			break;
		case FN_VAL:                   /* VAL */
			setEvalStack(stk, stk->last(), string_to_number(getEvalStackStringStd(stk, stk->last())));
			break;
		case FN_WIDTH:                 /* WIDTH */
			getGLERunInstance()->name_to_size(getEvalStackGLEString(stk, stk->last()), &x1, &y1);
			setEvalStack(stk, stk->last(), x1);
			break;
		case FN_XEND:                  /* XEND */
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), tex_xend());
			break;
		case FN_XG:                    /* XG / XGRAPH */
			setEvalStack(stk, stk->last(), graph_xgraph(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_XMAX:                  /* XMAX */
			break;
		case FN_XMIN:                  /* XMIN */
			break;
		case FN_XPOS:                  /* XPOS */
			g_get_xy(&xx,&yy);
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), xx);
			break;
		case FN_YEND:                  /* YEND */
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), tex_yend());
			break;
		case FN_YG:                    /* YG / YGRAPH */
			setEvalStack(stk, stk->last(), graph_ygraph(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_YMAX:                  /* YMAX */
			break;
		case FN_YMIN:                  /* YMIN */
			break;
		case FN_YPOS:                  /* YPOS */
			g_get_xy(&xx,&yy);
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), yy);
			break;
		case FN_CVTGRAY:               /* CVTGRAY */
			{
				const double value = getEvalStackDouble(stk, stk->last());
		        GLERC<GLEColor> color(new GLEColor());
        		color->setColorScale(value, "GRAY");
		        setEvalStack(stk, stk->last(), color.get());
			}
			break;
		case FN_CVTINT:                /* CVTINT */
			setEvalStack(stk, stk->last(), (int) floor(getEvalStackDouble(stk, stk->last())));
			break;
		case FN_CVTMARKER:             /* CVTMARKER */
			both.l[0] = get_marker_string(getEvalStackStringStd(stk, stk->last()), g_get_throws_error());
			both.l[1] = 0;
			setEvalStack(stk, stk->last(), both.d);
			break;
		case FN_CVTFONT:               /* CVTFONT */
			both.l[0] = pass_font(getEvalStackStringStd(stk, stk->last()));
			both.l[1] = 0;
			setEvalStack(stk, stk->last(), both.d);
			break;
		case FN_JUSTIFY: /* JUSTIFY(m$) */
			both.l[0] = pass_justify(getEvalStackStringStd(stk, stk->last()));
			both.l[1] = 0;
			setEvalStack(stk, stk->last(), both.d);
			break;
		case FN_CVTCOLOR:              /* CVTCOLOR */
			{
				GLERC<GLEColor> color(pass_color_var(getEvalStackStringStd(stk, stk->last())));
				setEvalStack(stk, stk->last(), color.get());
			}
			break;
		case FN_RGB:                   /* RGB / CVTRGB */
			{
				GLERC<GLEColor> color(new GLEColor(getEvalStackDouble(stk, stk->last()-2), getEvalStackDouble(stk, stk->last()-1), getEvalStackDouble(stk, stk->last())));
				stk->decrementSize(2);
				setEvalStack(stk, stk->last(), color.get());
			}
			break;
		case FN_RGB255:                /* RGB255 */
			{
				GLERC<GLEColor> color(new GLEColor());
				color->setRGB255(getEvalStackDouble(stk, stk->last()-2), getEvalStackDouble(stk, stk->last()-1), getEvalStackDouble(stk, stk->last()));
				stk->decrementSize(2);
				setEvalStack(stk, stk->last(), color.get());
			}
			break;
		case FN_RGBA:                  /* RGBA */
			{
				GLERC<GLEColor> color(new GLEColor(getEvalStackDouble(stk, stk->last()-3), getEvalStackDouble(stk, stk->last()-2), getEvalStackDouble(stk, stk->last()-1), getEvalStackDouble(stk, stk->last())));
				stk->decrementSize(3);
				setEvalStack(stk, stk->last(), color.get());
			}
			break;
		case FN_RGBA255:              /* RGBA255 */
			{
				GLERC<GLEColor> color(new GLEColor());
				color->setRGBA255(getEvalStackDouble(stk, stk->last()-3), getEvalStackDouble(stk, stk->last()-2), getEvalStackDouble(stk, stk->last()-1), getEvalStackDouble(stk, stk->last()));
				stk->decrementSize(3);
				setEvalStack(stk, stk->last(), color.get());
			}
			break;
		case FN_COLOR_SCALE:          /* COLORSCALE */
		    {
		        const double value = getEvalStackDouble(stk, stk->last() - 1);
		        const std::string scale = getEvalStackStringStd(stk, stk->last());
		        GLERC<GLEColor> color(new GLEColor());
		        if (!color->setColorScale(value, scale)) {
		            std::ostringstream message;
		            message
		                << "colorscale: unknown color scale '"
		                << scale
		                << "'";
		            g_throw_parser_error(message.str());
		        }
		        stk->decrementSize(1);
		        setEvalStack(stk, stk->last(), color.get());
		    }
	    break;
		case FN_NDATA: /* Number of datapoints in a dateset */
	    	{
	    	// original method - dtasereis is a string
			i = get_dataset_identifier(getEvalStackStringStd(stk, stk->last()), false);
			setEvalStack(stk, stk->last(), dp[i] == 0 ? 0 : (int)dp[i]->np);
	    	// -- new formulation to see if new machinery works
	    	//GLEDataSet* data = getEvalStackDataSet(stk, stk->last());
    		//setEvalStack(stk, stk->last(), static_cast<int>(data->np));
			}
			break;
		case FN_DATAXVALUE: /* X value in a dateset */
			stk->decrementSize(1);
			i = get_dataset_identifier(getEvalStackStringStd(stk, stk->last()), true);
			j = (int) getEvalStackDouble(stk, stk->last()+1);
			if (j <= 0 || j > (int)dp[i]->np) {
				throw g_format_parser_error("index out of range: %d (1 ... %d)", j, dp[i]->np);
			} else {
				GLEArrayImpl* array = dp[i]->getDimData(0);
				if (array != 0) {
					setEvalStack(stk, stk->last(), array->getDouble(j-1));
				}
			}
			break;
		case FN_DATAYVALUE: /* Y value in a dateset */
			stk->decrementSize(1);
			i = get_dataset_identifier(getEvalStackStringStd(stk, stk->last()), true);
			j = (int) getEvalStackDouble(stk, stk->last()+1);
			if (j <= 0 || j > (int)dp[i]->np) {
				throw g_format_parser_error("index out of range: %d (1 ... %d)", j, dp[i]->np);
			} else {
				GLEArrayImpl* array = dp[i]->getDimData(1);
				if (array != 0) {
					setEvalStack(stk, stk->last(), array->getDouble(j-1));
				}
			}
			break;
		case FN_COPY:
			{
			const int argPos = stk->last();
			GLERC<GLEDataSet> source(getEvalStackDataSet(stk, argPos));
    		//GLEDataSet* source = getEvalStackDataSet(stk, argPos);
    		//i = get_dataset_identifier(getEvalStackStringStd(stk, argPos), true);
		    //GLEDataSet* source = dp[i];
		    //GLEDataSet* result = cloneDataSet(source);
		    GLERC<GLEDataSet> result(cloneDataSet(source.get()));
    		setEvalStack(stk, argPos, result.get());
			}
		    break;
	    case FN_CLIP: {
		    const int top = stk->last();
		    const auto* series = getEvalStackDataSet(stk, top - 2);
		    const double lo = getEvalStackDouble(stk, top - 1);
		    const double hi = getEvalStackDouble(stk, top);
		    auto result = series->clampY(lo, hi);
		    stk->decrementSize(2);
		    setEvalStack(stk, stk->last(), result.get());
			}
		    break;
		case FN_DERIVATIVE: {
		    const auto* series = getEvalStackDataSet(stk, stk->last());
		    auto result = series->differentiateY();
		    setEvalStack(stk, stk->last(), result.get());
			}
		    break;
		case FN_INTEGRAL: {
		    const int top = stk->last();
		    const auto* series = getEvalStackDataSet(stk, top - 2);
		    const double xFrom = getEvalStackDouble(stk, top - 1);
		    const double xTo = getEvalStackDouble(stk, top);
		    const double result = series->definiteIntegral(xFrom, xTo);
		    stk->decrementSize(2);
		    setEvalStack(stk, stk->last(), result);
			}
		    break;
		case FN_INTEGRATE: {
		    const auto* series = getEvalStackDataSet(stk, stk->last());
		    auto result = series->cumulativeIntegral();
		    setEvalStack(stk, stk->last(), result.get());
			}
		    break;
		case FN_NORMALIZE: {
		    const auto* series = getEvalStackDataSet(stk, stk->last());
		    auto result = series->normalizeY();
		    setEvalStack(stk, stk->last(), result.get());
			}
		    break;
		case FN_SLICE: {
		    const int top = stk->last();
		    const auto* series = getEvalStackDataSet(stk, top - 2);
		    const unsigned int first = getEvalPositiveSeriesInt(
		        stk, top - 1, "slice: first must be a positive integer");
		    const unsigned int last = getEvalPositiveSeriesInt(
		        stk, top, "slice: last must be a positive integer");

		    if (first > last || last > series->np) {
		        g_throw_parser_error(
		            "slice: require 1 <= first <= last <= dataset size");
		    }
		    // GLE: 1-based inclusive. C++: zero-based half-open.
		    auto result = series->slice(first - 1, last);
		    stk->decrementSize(2);
		    setEvalStack(stk, stk->last(), result.get());
			}
		    break;
		case FN_SMOOTH: {
		    const int top = stk->last();
		    const auto* series = getEvalStackDataSet(stk, top - 1);
		    const unsigned int window = getEvalPositiveSeriesInt(
		        stk, top, "smooth: window must be a positive integer");

		    auto result = series->smoothY(window);
		    stk->decrementSize(1);
		    setEvalStack(stk, stk->last(), result.get());
		    break;
		}
		case FN_NDATASETS:
			stk->incrementSize(1);
			setEvalStack(stk, stk->last(), ndata);
			break;
		case FN_DI:
			{
				sprintf(sbuf, "D%d", getEvalStackInt(stk, stk->last()));
				GLEVars* vars = getVarsInstance();
				if (vars->getNameMode() == nameMode::DETECT || vars->getNameMode() == nameMode::RETRIEVE) {
					if (vars->getNameMode() == nameMode::DETECT) {
						vars->findAdd(sbuf, &i, &j);
						vars->setDouble(i, 0.0);
					} else {
						vars->find(sbuf, &i, &j);
					}
					if (i == -1) {
						g_throw_parser_error("no value found for data set ", sbuf, "");
					}
					vars->get(i, stk->get(stk->last()));
				} else {
					CUtilsAssert(vars->getNameMode() == nameMode::NAME);
					setEvalStack(stk, stk->last(), sbuf);
				}
			}
			break;
		case FN_XG3D:
			setEvalStack(stk, stk->last() - 2, xg3d(getEvalStackDouble(stk, stk->last() - 2), getEvalStackDouble(stk, stk->last() - 1), getEvalStackDouble(stk, stk->last())));
			stk->decrementSize(2);
			break;
		case FN_YG3D:
			setEvalStack(stk, stk->last() - 2, yg3d(getEvalStackDouble(stk, stk->last() - 2), getEvalStackDouble(stk, stk->last() - 1), getEvalStackDouble(stk, stk->last())));
			stk->decrementSize(2);
			break;
		case FN_HSV:
		    {
		        GLERC<GLEColor> color(new GLEColor());

		        color->setHSV(
		            getEvalStackDouble(stk, stk->last()-2),
		            getEvalStackDouble(stk, stk->last()-1),
		            getEvalStackDouble(stk, stk->last())
		        );
		        stk->decrementSize(2);
		        setEvalStack(stk, stk->last(), color.get());
		    }
	    break;
	    case FN_HSL:
		    {
		        GLERC<GLEColor> color(new GLEColor());
		        color->setHSL(
		            getEvalStackDouble(stk, stk->last()-2),
		            getEvalStackDouble(stk, stk->last()-1),
		            getEvalStackDouble(stk, stk->last())
		        );
		        stk->decrementSize(2);
		        setEvalStack(stk, stk->last(), color.get());
		    }
	    break;
	    case FN_CMYK:
		    {
		        GLERC<GLEColor> color(new GLEColor());
		        color->setCMYK(
		            getEvalStackDouble(stk, stk->last()-3),
		            getEvalStackDouble(stk, stk->last()-2),
		            getEvalStackDouble(stk, stk->last()-1),
		            getEvalStackDouble(stk, stk->last())
		        );
		        stk->decrementSize(3);
		        setEvalStack(stk, stk->last(), color.get());
		    }
	    break;
	    case FN_IS_CAIRO:
		    stk->incrementSize(1);
		    setEvalStackBool(stk,stk->last(),g_is_render_engine_cairo());
	    break;
		case FN_IS_GHOSTSCRIPT:
		    stk->incrementSize(1);
		    setEvalStackBool(stk,stk->last(),g_is_render_engine_ghostscript());
		    break;
		case FN_RENDER_ENGINE:
		    stk->incrementSize(1);
		    setEvalStack(
		        stk,
		        stk->last(),
		        g_get_render_engine_name()
		    );
		    break;
		case FN_COLOR_INTENSITY:
			{
				GLEColor* color = getEvalStackColor(stk, stk->last());
				const double red   = color->getRed();
				const double green = color->getGreen();
				const double blue  = color->getBlue();
				const double intensity =
					255.0 * (
						0.299 * red +
						0.587 * green +
						0.114 * blue
					);
				setEvalStack(stk, stk->last(), intensity);
			}
			break;
#ifndef _NDEBUG
		case FN_ZZDEBUG_TEST: // zzdebug_test
			// simple for loop that evaluates a function that is passed to it
			//{
			//	std::string toEval(getEvalStackStringStd(stk, stk->last()));
			//	stk->set(stk->last(), get_global_polish()->evalGeneric(stk, toEval.c_str()));
			//}
			cout << endl;
			stk->decrementSize(2);
			{
			std::string toEval(getEvalStackStringStd(stk, stk->last()));
			cout << toEval << endl;
			stringstream ss;
			ss << "x="<<getEvalStackDouble(stk, stk->last()+1);
			cout << ss.str().c_str()<<endl;
			cout << getEvalStackDouble(stk, stk->last()+2)<<endl;
			double x;
			//get_global_polish()->eval(stk, ss.str().c_str(),&x);
			stk->set(stk->last(), get_global_polish()->evalGeneric(stk, ss.str().c_str() ));
			//setEvalStack(stk, stk->last(),ss.str().c_str());
			//setEvalStack(stk, stk->last(),"print x");
			//get_global_polish()->evalString(stk, ss.str().c_str());
			stk->set(stk->last(), get_global_polish()->evalGeneric(stk, toEval.c_str()));
			}
			break;
#endif
		default:  /* User function, LOCAL_START_INDEX..nnn , or error */
			/* Is it a user defined function */
			if (*(pcode+c) >= LOCAL_START_INDEX) {
				/*
				pass the address of some numbers
				pass address of variables if possible
				*/
				int sub_index = *(pcode + c) - LOCAL_START_INDEX;
				GLESub* sub = sub_get(sub_index);
				getGLERunInstance()->sub_call_stack(sub, stk);
			} else {
				stringstream ss;
				ss <<"unrecognized byte code expression " <<pcode[c];
				g_throw_parser_error(ss.str());
			}
		break;
	  }
	}
}

GLESub* eval_subroutine_call(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int *cp) {
	if (*(pcode+(*cp)++) != 1) {
		(*cp)--;
		gprint("PCODE, Expecting expression, v=%ld cp=%d \n", *(pcode + (*cp)), *cp);
		return NULL;
	}
	int plen = pcode[(*cp)++];
	eval_pcode_loop(stk, pclist, pcode + (*cp), plen-1);
	int sub_code = pcode[(*cp) + plen - 1];
	GLESub* result = NULL;
	if (sub_code >= LOCAL_START_INDEX) {
		result = sub_get(sub_code - LOCAL_START_INDEX);
	}
	*cp = *cp + plen;
	return result;
}

void eval_do_object_block_call(GLEArrayImpl* stk, GLESub* sub, GLEObjectDO* obj) {
	GLEObjectDOConstructor* cons = obj->getConstructor();
	obj->makePropertyStore();
	GLEArrayImpl* arr = obj->getProperties()->getArray();
	int first = 0;
	int offset = stk->last() - sub->getNbParam() + 1;
	if (cons->isSupportScale()) {
		// First two arguments are width and height
		arr->setDouble(0, getEvalStackDouble(stk, offset+0));
		arr->setDouble(1, getEvalStackDouble(stk, offset+1));
		first += 2;
	}
	for (int i = first; i < sub->getNbParam(); i++) {
		if (sub->getParamType(i) == 1) {
			ostringstream dstr;
			dstr << getEvalStackDouble(stk, offset+i);
			arr->setObject(i, new GLEString(dstr.str()));
		} else {
			GLEString* str_i = getEvalStackGLEString(stk, offset+i);
			str_i->addQuotes();
			arr->setObject(i, str_i);
		}
	}
	getGLERunInstance()->sub_call_stack(sub, stk);
}

void evalDoConstant(GLEArrayImpl* stk, int *pcode, int *cp)
{
	union {double d; int l[2];} both;
	both.l[0] = *(pcode+ ++(*cp));
	both.l[1] = 0;
	stk->incrementSize(1);
	stk->ensure(stk->last());
	stk->setDouble(stk->last(), both.d);
}

GLEMemoryCell* evalGeneric(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int *cp) {
	int fixed_cp;
	if (cp == 0) {
		fixed_cp = 0;
		cp = &fixed_cp;
	}
	//cout << pcode[(*cp)] << endl;
	if (pcode[(*cp)] == 8) {
		evalDoConstant(stk, pcode, cp);
		*cp = *cp + 1;
	} else {
		if (pcode[(*cp)++] != PCODE_EXPR) {
			g_throw_parser_error("pcode error: expected expression");
		}
		int plen = pcode[(*cp)++];
		//cout << plen << endl;
		eval_pcode_loop(stk, pclist, pcode + (*cp), plen);
		*cp = *cp + plen;
	}
	if (stk->size() < 1) {
		g_throw_parser_error("pcode error: stack underflow in eval");
	}
	stk->decrementSize(1);
	return stk->get(stk->last() + 1);
}

double evalDouble(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int *cp) {
	GLEMemoryCell* mc = evalGeneric(stk, pclist, pcode, cp);
	gle_memory_cell_check(mc, GLEObjectTypeDouble);
	return mc->Entry.DoubleVal;
}

bool evalBool(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int *cp) {
	GLEMemoryCell* mc = evalGeneric(stk, pclist, pcode, cp);
	gle_memory_cell_check(mc, GLEObjectTypeBool);
	return mc->Entry.BoolVal;
}

GLEString* evalStringPtr(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int *cp) {
	GLEMemoryCell* mc = evalGeneric(stk, pclist, pcode, cp);
	gle_memory_cell_check(mc, GLEObjectTypeString);
	return (GLEString*)mc->Entry.ObjectVal;
}

GLERC<GLEColor> evalColor(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int *cp) {
	GLEMemoryCell* mc = evalGeneric(stk, pclist, pcode, cp);
	return memory_cell_to_color(get_global_polish(), stk, mc, g_get_throws_error(), 0);
}

GLERC<GLEString> evalString(GLEArrayImpl* stk, GLEPcodeList* pclist, int *pcode, int *cp, bool allowOther) {
	GLERC<GLEString> result;
	GLEMemoryCell* mc = evalGeneric(stk, pclist, pcode, cp);
	int type = gle_memory_cell_type(mc);
	if (type == GLEObjectTypeString) {
		result = (GLEString*)mc->Entry.ObjectVal;
	} else {
		if (allowOther) {
			result = stk->getString(stk->last() + 1);
		} else {
			std::ostringstream msg;
			msg << "found type '" << gle_object_type_to_string((GLEObjectType)type) << "' but expected 'string'";
			g_throw_parser_error(msg.str());
		}
	}
	return result;
}

void debug_polish(int *pcode,int *zcp)
{
	int *cp,cpval;
	int plen,c,cde;
	cpval = *zcp;
	cp = &cpval;
	if (*(pcode+(*cp)++)!=1) {
		gprint("Expecting expression, v=%d \n",(int) *(pcode+--(*cp)) );
		return;
	}
	plen = *(pcode+*(cp));
	gprint("Expression length %d current point %d \n",plen,(int) *cp);
	if (plen>1000) gprint("Expression is suspiciously int %d \n",plen);
	for (c=(*cp)+1;(c-*cp)<=plen;c++) {
	  cde = *(pcode+c);
	  gprint("Code=%d ",cde);
		if (cde==0) {
			gprint("# ZERO \n");
		} else if (cde==1) {
			gprint("# Expression, length ??? \n");
			c++;
		} else if (cde==2) {
			gprint("# Floating point number %8x \n",*(pcode+(++c)));
			c++;	/* because it's a DOUBLE which is a quad word */
		} else if (cde==3) {
			gprint("# Variable \n");  c++;
		} else if (cde==4) {
			gprint("# String Variable \n"); c++;
		} else if (cde==5) {
			c++;
			gprint("# String constant {%s} \n",eval_str(pcode,&c));
		} else if (cde<31) {
			gprint("# Binary operator {%s} \n",binop[cde-10]);
		} else if (cde<49) {
			gprint("# Binary string op {%s} \n",binop[cde-30]);
		} else if (cde<LOCAL_START_INDEX) {
			gprint("# Built in function (with salt) {%s} \n",find_builtin_function_name(cde));
		} else {
			gprint("# User defined function %d \n",cde);
		}

	}
}

char *eval_str(int *pcode,int *plen)
{
	char *s;
	int sl;
	s = (char *) (pcode+*plen);
	sl = strlen(s)+1;
	sl = ((sl + 3) & 0xfffc);
	*plen = *plen + sl/4 - 1;
	return s;
}

void gle_as_a_calculator_eval(GLEPolish& polish, const string& line) {
	GLERC<GLEArrayImpl> stk(new GLEArrayImpl());
	try {
		string value;
		polish.evalString(stk.get(), line.c_str(), &value, true);
		cout << "  " << value << endl;
	} catch (ParserError& err) {
		// do not use the gprint version as no GLE file is "active"
		output_error_cerr(err);
	}
}

void gle_as_a_calculator(vector<string>* exprs) {
	g_select_device(GLE_DEVICE_DUMMY);
	g_clear();
	sub_clear(false);
	clear_run();
	f_init();
	gle_set_constants();
	GLEPolish polish;
	polish.initTokenizer();
	string line;
	if (exprs != NULL) {
		for (vector<string>::size_type i = 0; i < exprs->size(); i++) {
			cout << "> " << (*exprs)[i] << endl;
			gle_as_a_calculator_eval(polish, (*exprs)[i]);
		}
	} else {
		while (true) {
			cout << "> "; fflush(stdout);
			ReadFileLineAllowEmpty(cin, line);
			str_trim_both(line);
			if (line == "") break;
			gle_as_a_calculator_eval(polish, line);
		}
	}
}
