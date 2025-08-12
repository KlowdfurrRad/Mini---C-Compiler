
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.
   
   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 3 "a2.y"

	#include<bits/stdc++.h>
	using namespace std;
	void yyerror(const char *);
	int yylex(void);

//-------GLOBAL VARIABLES----------------
	extern char *yytext;
	extern int lineno;

	int current_register_index = 1;
	int current_label_index = 1;

	enum type{INTEGER_TYPE, CHARACTER_ARRAY_TYPE};
	map<string, type> global_variables;
	map<string, type> local_variables; //clear everytime we exit a function

//----CLASSES----------------

struct rvalue {
	string code;
	string registert;
};

enum cond_type{AND_OPERATION, OR_OPERATION, NOT_OPERATION, LEAF};
struct conditional_node {
	cond_type conditional_node_type;
	string true_jump;					//Label to jump to on condition being true	
	string false_jump;					//Label to jump to on condition being false
	string start_label;
	string precode; 					//code for leaves : has expr1 , expr2 code, but not if statement
	string registert;					//only useful for leaves. Would have been useful for non leaves also if shortcircuiting not present.
	struct conditional_node* left;		//By default, left is used for NOT OPERATION
	struct conditional_node* right;
};

struct code_node {
	string code;
	int val;
};

struct someString {
	string str;
	string str1;
	string str2;
};

struct rvalue_list {
	string code;
	vector<string> registerst;
};

//-------FUNCTION DEFINITIONS------------
	
	bool checkVariableDefined(string varname){
		if	(!(local_variables.find(varname) != local_variables.end() || global_variables.find(varname) != global_variables.end())) {
			yyerror(("undefined variable " + varname).c_str());
		}
	}
	string current_register_string () {
		return "t" + to_string(current_register_index++);
	}
	string current_label_string () {
		return "L" + to_string(current_label_index++);
	}
	void traversalsettruefalse	(struct conditional_node* cur) {
		if (cur -> conditional_node_type == LEAF) {
			return;
		} else if (cur -> conditional_node_type == AND_OPERATION) {
			(cur -> left) -> true_jump = (cur -> right) -> start_label;
			(cur -> left) -> false_jump = cur -> false_jump;
			(cur -> right) -> true_jump = cur -> true_jump;
			(cur -> right) -> false_jump = cur -> false_jump; 
			traversalsettruefalse(cur -> right);
			traversalsettruefalse(cur -> left);
		} else if (cur -> conditional_node_type == OR_OPERATION) {
			(cur -> left) -> true_jump = cur -> true_jump;
			(cur -> left) -> false_jump = (cur -> right) -> start_label;
			(cur -> right) -> true_jump = cur -> true_jump;
			(cur -> right) -> false_jump = cur -> false_jump; 
			traversalsettruefalse(cur -> right);
			traversalsettruefalse(cur -> left);
		} else if (cur -> conditional_node_type == NOT_OPERATION) { //has no right node
			(cur -> left) -> true_jump = cur -> false_jump;
			(cur -> left) -> false_jump = cur -> true_jump;
			traversalsettruefalse(cur -> left);
		}
	}
	void codeoutput_conditionalstree (struct conditional_node* cur) {
		if (cur -> conditional_node_type == LEAF) {
			cout << cur -> precode ;
			cout << "if (" << cur -> registert << ") goto " << cur -> true_jump << "\n";
			cout << "goto " << cur -> false_jump << "\n";
		} else if (cur -> conditional_node_type == AND_OPERATION) {
			cout << cur -> start_label << ":\n";
			codeoutput_conditionalstree(cur -> left);
			codeoutput_conditionalstree(cur -> right);
		} else if (cur -> conditional_node_type == OR_OPERATION) { 
			cout << cur -> start_label << ":\n";
			codeoutput_conditionalstree(cur -> left);
			codeoutput_conditionalstree(cur -> right);
		} else if (cur -> conditional_node_type == NOT_OPERATION) {
			cout << cur -> start_label << ":\n";
			codeoutput_conditionalstree(cur -> left);
		}
	}
	void codestring_conditionalstree (struct conditional_node* cur, string& code) {
		if (cur -> conditional_node_type == LEAF) {
			code = code + cur -> precode
			+ "if (" + string(cur -> registert) + ") goto " + cur -> true_jump + "\n"
			+ "goto " + cur -> false_jump + "\n";
		} else if (cur -> conditional_node_type == AND_OPERATION) {
			code = code + cur -> start_label + ":\n";
			codestring_conditionalstree(cur -> left, code);
			codestring_conditionalstree(cur -> right, code);
		} else if (cur -> conditional_node_type == OR_OPERATION) { 
			code = code + cur -> start_label + ":\n";
			codestring_conditionalstree(cur -> left, code);
			codestring_conditionalstree(cur -> right, code);
		} else if (cur -> conditional_node_type == NOT_OPERATION) {
			code = code + cur -> start_label + ":\n";
			codestring_conditionalstree(cur -> left, code);
		}
	}



/* Line 189 of yacc.c  */
#line 201 "y.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     INT = 258,
     CHAR = 259,
     EXP = 260,
     IF = 261,
     ELSE = 262,
     PRINTF = 263,
     RETURN = 264,
     WHILE = 265,
     FOR = 266,
     NOT = 267,
     BOOL_OR = 268,
     BOOL_AND = 269,
     IDENTIFIER = 271,
     CONSTANT_CHAR = 272,
     CONSTANT = 273,
     CONSTANT_STRING = 274,
     COMPARATOR = 275
   };
#endif
/* Tokens.  */
#define INT 258
#define CHAR 259
#define EXP 260
#define IF 261
#define ELSE 262
#define PRINTF 263
#define RETURN 264
#define WHILE 265
#define FOR 266
#define NOT 267
#define BOOL_OR 268
#define BOOL_AND 269
#define IDENTIFIER 271
#define CONSTANT_CHAR 272
#define CONSTANT 273
#define CONSTANT_STRING 274
#define COMPARATOR 275




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 136 "a2.y"

	int val;
	const char* strin1;
	const char* registert;
	struct someString* string_ptr;
	struct code_node* code_ptr;
	struct rvalue* rvalue_ptr;
	struct conditional_node* node_ptr;
	struct rvalue_list* arguments_info;



/* Line 214 of yacc.c  */
#line 288 "y.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 300 "y.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   371

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  34
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  40
/* YYNRULES -- Number of rules.  */
#define YYNRULES  104
/* YYNRULES -- Number of states.  */
#define YYNSTATES  199

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   275

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      26,    27,    17,    15,    30,    16,     2,    18,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    25,
       2,    33,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    31,     2,    32,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    28,     2,    29,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      19,    20,    21,    22,    23,    24
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     9,    12,    15,    16,    22,    27,
      28,    38,    39,    48,    52,    54,    57,    62,    68,    69,
      76,    80,    87,    89,    93,    97,   101,   105,   109,   112,
     115,   119,   122,   123,   125,   127,   129,   131,   134,   135,
     137,   139,   141,   143,   145,   150,   153,   158,   163,   166,
     175,   177,   178,   180,   181,   184,   187,   189,   196,   201,
     205,   210,   212,   216,   218,   220,   223,   228,   233,   239,
     243,   247,   254,   261,   265,   275,   277,   279,   281,   285,
     289,   295,   297,   300,   303,   308,   313,   315,   319,   321,
     325,   327,   331,   334,   338,   340,   342,   345,   348,   350,
     354,   358,   362,   366,   370
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      35,     0,    -1,    36,    -1,    36,    37,    25,    -1,    36,
      38,    -1,    36,    43,    -1,    -1,     3,    20,    26,    41,
      27,    -1,     3,    20,    26,    27,    -1,    -1,     3,    20,
      26,    41,    27,    39,    28,    46,    29,    -1,    -1,     3,
      20,    26,    27,    40,    28,    46,    29,    -1,    41,    30,
      42,    -1,    42,    -1,     3,    20,    -1,     4,    20,    31,
      32,    -1,     4,    20,    31,    45,    32,    -1,    -1,     3,
      20,    44,    33,    73,    25,    -1,     3,    20,    25,    -1,
       4,    20,    31,    45,    32,    25,    -1,    22,    -1,    45,
      15,    45,    -1,    45,    16,    45,    -1,    45,    18,    45,
      -1,    45,    17,    45,    -1,    45,     5,    45,    -1,    16,
      45,    -1,    15,    45,    -1,    26,    45,    27,    -1,    46,
      47,    -1,    -1,    64,    -1,    65,    -1,    50,    -1,    52,
      -1,    49,    25,    -1,    -1,    62,    -1,    58,    -1,    57,
      -1,    56,    -1,    61,    -1,    51,    28,    46,    29,    -1,
      51,    47,    -1,    10,    26,    69,    27,    -1,    53,    28,
      46,    29,    -1,    53,    47,    -1,    11,    26,    54,    25,
      69,    25,    55,    27,    -1,    62,    -1,    -1,    62,    -1,
      -1,     9,    63,    -1,     9,    73,    -1,     9,    -1,     8,
      26,    23,    30,    59,    27,    -1,     8,    26,    23,    27,
      -1,    20,    26,    27,    -1,    20,    26,    59,    27,    -1,
      60,    -1,    59,    30,    60,    -1,    73,    -1,    23,    -1,
       3,    20,    -1,     3,    20,    33,    73,    -1,     3,    20,
      33,    63,    -1,     4,    20,    31,    73,    32,    -1,    20,
      33,    73,    -1,    20,    33,    63,    -1,    20,    31,    73,
      32,    33,    73,    -1,    20,    31,    73,    32,    33,    21,
      -1,    20,    33,    23,    -1,    20,    31,    73,    32,    33,
      20,    31,    73,    32,    -1,    69,    -1,    66,    -1,    67,
      -1,    67,     7,    64,    -1,    67,     7,    65,    -1,    67,
       7,    28,    46,    29,    -1,    48,    -1,    68,    64,    -1,
      68,    65,    -1,    68,    28,    46,    29,    -1,     6,    26,
      69,    27,    -1,    70,    -1,    70,    13,    71,    -1,    71,
      -1,    71,    14,    72,    -1,    72,    -1,    73,    24,    73,
      -1,    12,    72,    -1,    26,    70,    27,    -1,    22,    -1,
      20,    -1,    16,    73,    -1,    15,    73,    -1,    58,    -1,
      26,    73,    27,    -1,    73,    17,    73,    -1,    73,    18,
      73,    -1,    73,    16,    73,    -1,    73,    15,    73,    -1,
      73,     5,    73,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   160,   160,   163,   164,   165,   166,   169,   170,   172,
     172,   173,   173,   175,   176,   178,   179,   180,   183,   183,
     184,   185,   187,   189,   191,   193,   195,   197,   199,   201,
     203,   208,   209,   211,   211,   213,   214,   215,   217,   218,
     219,   220,   221,   222,   227,   228,   230,   256,   261,   267,
     288,   289,   291,   292,   295,   296,   297,   300,   301,   305,
     306,   316,   317,   319,   320,   323,   324,   325,   326,   329,
     330,   331,   332,   333,   334,   341,   366,   367,   368,   370,
     371,   372,   374,   375,   376,   378,   396,   397,   404,   405,
     412,   413,   421,   428,   434,   435,   437,   438,   439,   440,
     441,   442,   443,   444,   445
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "INT", "CHAR", "EXP", "IF", "ELSE",
  "PRINTF", "RETURN", "WHILE", "FOR", "NOT", "BOOL_OR", "BOOL_AND", "'+'",
  "'-'", "'*'", "'/'", "\"open_if_statement\"", "IDENTIFIER",
  "CONSTANT_CHAR", "CONSTANT", "CONSTANT_STRING", "COMPARATOR", "';'",
  "'('", "')'", "'{'", "'}'", "','", "'['", "']'", "'='", "$accept",
  "program", "global_lines", "function_declaration", "function_definition",
  "$@1", "$@2", "functionargs", "declaration_arg", "global_declaration",
  "$@3", "CONSTANT_EXPR", "codelines", "statement", "other_stmt",
  "semicolonawaitstatement", "whileconstruct", "whileconditional",
  "forconstruct", "forwithcondition", "firstforconstruct",
  "thirdforconstruct", "returnstatement", "print_statement",
  "functioncall", "arguments", "argument", "declaration", "assignment",
  "boolean", "open_stmt", "matched_stmt", "ifwithopenstmt",
  "ifwithmatchedstmt", "ifconditional", "conditional", "conditional3",
  "conditional2", "conditional1", "expr", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,    43,    45,    42,    47,   270,
     271,   272,   273,   274,   275,    59,    40,    41,   123,   125,
      44,    91,    93,    61
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    34,    35,    36,    36,    36,    36,    37,    37,    39,
      38,    40,    38,    41,    41,    42,    42,    42,    44,    43,
      43,    43,    45,    45,    45,    45,    45,    45,    45,    45,
      45,    46,    46,    47,    47,    48,    48,    48,    49,    49,
      49,    49,    49,    49,    50,    50,    51,    52,    52,    53,
      54,    54,    55,    55,    56,    56,    56,    57,    57,    58,
      58,    59,    59,    60,    60,    61,    61,    61,    61,    62,
      62,    62,    62,    62,    62,    63,    64,    64,    64,    65,
      65,    65,    66,    67,    67,    68,    69,    70,    70,    71,
      71,    72,    72,    72,    73,    73,    73,    73,    73,    73,
      73,    73,    73,    73,    73
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     3,     2,     2,     0,     5,     4,     0,
       9,     0,     8,     3,     1,     2,     4,     5,     0,     6,
       3,     6,     1,     3,     3,     3,     3,     3,     2,     2,
       3,     2,     0,     1,     1,     1,     1,     2,     0,     1,
       1,     1,     1,     1,     4,     2,     4,     4,     2,     8,
       1,     0,     1,     0,     2,     2,     1,     6,     4,     3,
       4,     1,     3,     1,     1,     2,     4,     4,     5,     3,
       3,     6,     6,     3,     9,     1,     1,     1,     3,     3,
       5,     1,     2,     2,     4,     4,     1,     3,     1,     3,
       1,     3,     2,     3,     1,     1,     2,     2,     1,     3,
       3,     3,     3,     3,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       6,     0,     2,     1,     0,     0,     0,     4,     5,    18,
       0,     3,    20,     0,     0,     0,     0,     0,     8,     0,
      14,     0,     0,     0,    22,     0,     0,    15,     0,     0,
       7,     0,     0,     0,    95,    94,     0,    98,     0,    29,
      28,     0,     0,     0,     0,     0,     0,     0,     0,    32,
       0,    13,    97,    96,     0,     0,     0,     0,     0,     0,
       0,    19,    30,    27,    23,    24,    26,    25,    21,    16,
       0,    38,    32,    64,    59,     0,    61,    63,    99,   104,
     103,   102,   100,   101,    17,     0,     0,     0,     0,    56,
       0,     0,     0,    12,    31,    81,     0,    35,    38,    36,
      38,    42,    41,    40,    43,    39,    33,    34,    76,    77,
      38,    38,    60,     0,    65,     0,     0,     0,     0,     0,
      54,    75,    86,    88,    90,    55,     0,    51,     0,     0,
      37,    32,    45,    32,    48,    38,    32,    82,    83,    10,
      62,     0,     0,     0,     0,     0,    92,     0,     0,     0,
       0,     0,     0,     0,     0,    50,     0,    73,    70,    69,
      38,    38,    32,    78,    79,    38,    67,    66,     0,    85,
      58,     0,    93,    87,    89,    91,    46,     0,     0,    44,
      47,    38,    84,    68,     0,     0,     0,    80,    57,    53,
      95,    72,    71,     0,    52,     0,    49,     0,    74
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     2,     6,     7,    50,    29,    19,    20,     8,
      14,    26,    71,    94,    95,    96,    97,    98,    99,   100,
     154,   193,   101,   102,    37,    75,    76,   104,   105,   120,
     106,   107,   108,   109,   110,   121,   122,   123,   124,   144
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -124
static const yytype_int16 yypact[] =
{
    -124,     7,    21,  -124,    -7,    -3,    32,  -124,  -124,    28,
      43,  -124,  -124,    52,    48,   323,    76,    93,    87,    31,
    -124,   345,   323,   323,  -124,   323,    27,  -124,   114,   120,
     129,   152,   345,   345,   133,  -124,   345,  -124,   183,    92,
      92,   276,   323,   323,   323,   323,   323,   135,   298,  -124,
     142,  -124,   100,   100,   328,   280,   345,   345,   345,   345,
     345,  -124,  -124,   166,    92,    92,   166,   166,  -124,  -124,
      55,    74,  -124,  -124,  -124,    99,  -124,     5,  -124,   168,
     100,   100,   168,   168,  -124,   155,   160,   159,   165,   320,
     177,   187,   -17,  -124,  -124,  -124,   161,  -124,   214,  -124,
     229,  -124,  -124,  -124,  -124,  -124,  -124,  -124,  -124,   207,
     242,   143,  -124,   112,   193,   185,   320,   196,   320,   320,
    -124,  -124,   215,   213,  -124,   294,   320,   209,   345,   311,
    -124,  -124,  -124,  -124,  -124,   255,  -124,  -124,  -124,  -124,
    -124,   320,   345,   204,   294,   106,  -124,    -8,   262,   320,
     320,   345,   216,    73,   211,  -124,    84,  -124,  -124,   294,
     158,   173,  -124,  -124,  -124,   186,  -124,   294,   107,  -124,
    -124,   112,  -124,   213,  -124,     5,  -124,   320,   208,  -124,
    -124,   201,  -124,  -124,   110,   219,   337,  -124,  -124,   209,
      88,  -124,     5,   220,  -124,   345,  -124,   126,  -124
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -124,  -124,  -124,  -124,  -124,  -124,  -124,  -124,   223,  -124,
    -124,     4,   -69,   -12,  -124,  -124,  -124,  -124,  -124,  -124,
    -124,  -124,  -124,  -124,   -70,    85,   147,  -124,  -123,   -66,
    -104,   -59,  -124,  -124,  -124,  -108,   136,   119,  -116,   -21
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -12
static const yytype_int16 yytable[] =
{
      38,   103,   146,   111,   155,   149,   137,     3,   143,    54,
      56,    52,    53,     9,   128,    55,   129,    10,   152,   172,
      57,    58,    59,    60,     4,     5,    39,    40,   103,    41,
     103,   163,    42,    77,   174,    79,    80,    81,    82,    83,
     103,   103,    43,    44,    45,    46,    63,    64,    65,    66,
      67,   138,    70,    12,    13,    16,    17,    11,    30,    47,
      42,    31,   160,   158,   161,   103,   194,   165,   125,   185,
      43,    44,    45,    46,    15,   166,   164,    85,    86,    18,
      87,    21,    88,    89,    90,    91,   132,    84,   134,    56,
     103,   103,    77,   181,    92,   103,    27,    42,   148,    57,
      58,    59,    60,    93,   128,    56,   129,   156,   159,    45,
      46,   103,    56,    28,    54,   -11,   178,    59,    60,   195,
     167,   168,    57,    58,    59,    60,   112,    32,    33,   113,
     175,    56,    34,   170,    35,    73,   171,   188,    36,   183,
     113,    57,    58,    59,    60,    48,    85,    86,    49,    87,
      77,    88,    89,    90,    91,    16,    17,    -9,   198,    54,
      68,    85,    86,    92,    87,   192,    88,    89,    90,    91,
      72,    42,   139,    56,   197,   114,    85,    86,    92,    87,
     115,    88,    89,    90,    91,   116,   130,   179,    56,    85,
      86,   117,    87,    92,    88,    89,    90,    91,    57,    58,
      59,    60,   180,   126,    85,    86,    92,    87,    61,    88,
      89,    90,    91,   127,   135,   182,   142,    85,    86,   145,
      87,    92,    88,    89,    90,    91,   141,   150,   149,   153,
     187,   169,    85,    86,    92,    87,   177,    88,    89,    90,
      91,   186,   131,   176,   189,    85,    86,   196,    87,    92,
      88,    89,    90,    91,    51,   147,   184,   133,    85,    86,
     140,    87,    92,    88,    89,    90,    91,    56,   173,     0,
     136,     0,     0,     0,     0,    92,     0,    57,    58,    59,
      60,    42,     0,   162,     0,    56,   151,     0,     0,    78,
       0,    43,    44,    45,    46,    57,    58,    59,    60,    56,
       0,     0,     0,    62,     0,     0,     0,    78,     0,    57,
      58,    59,    60,    22,    23,     0,     0,     0,   151,     0,
      24,     0,     0,   118,    25,     0,    32,    33,     0,     0,
      69,    34,   118,    35,   157,    32,    33,   119,    22,    23,
      34,     0,    35,    32,    33,    24,   119,     0,    34,    25,
      35,    73,    32,    33,    36,    74,     0,   190,   191,    35,
      32,    33,     0,    36,     0,    34,     0,    35,     0,     0,
       0,    36
};

static const yytype_int16 yycheck[] =
{
      21,    71,   118,    72,   127,    13,   110,     0,   116,    26,
       5,    32,    33,    20,    31,    36,    33,    20,   126,    27,
      15,    16,    17,    18,     3,     4,    22,    23,    98,    25,
     100,   135,     5,    54,   150,    56,    57,    58,    59,    60,
     110,   111,    15,    16,    17,    18,    42,    43,    44,    45,
      46,   110,    48,    25,    26,     3,     4,    25,    27,    32,
       5,    30,   131,   129,   133,   135,   189,   136,    89,   177,
      15,    16,    17,    18,    31,   141,   135,     3,     4,    27,
       6,    33,     8,     9,    10,    11,    98,    32,   100,     5,
     160,   161,   113,   162,    20,   165,    20,     5,   119,    15,
      16,    17,    18,    29,    31,     5,    33,   128,   129,    17,
      18,   181,     5,    20,    26,    28,    32,    17,    18,    31,
     141,   142,    15,    16,    17,    18,    27,    15,    16,    30,
     151,     5,    20,    27,    22,    23,    30,    27,    26,    32,
      30,    15,    16,    17,    18,    31,     3,     4,    28,     6,
     171,     8,     9,    10,    11,     3,     4,    28,    32,    26,
      25,     3,     4,    20,     6,   186,     8,     9,    10,    11,
      28,     5,    29,     5,   195,    20,     3,     4,    20,     6,
      20,     8,     9,    10,    11,    26,    25,    29,     5,     3,
       4,    26,     6,    20,     8,     9,    10,    11,    15,    16,
      17,    18,    29,    26,     3,     4,    20,     6,    25,     8,
       9,    10,    11,    26,     7,    29,    31,     3,     4,    23,
       6,    20,     8,     9,    10,    11,    33,    14,    13,    20,
      29,    27,     3,     4,    20,     6,    25,     8,     9,    10,
      11,    33,    28,    27,    25,     3,     4,    27,     6,    20,
       8,     9,    10,    11,    31,   119,   171,    28,     3,     4,
     113,     6,    20,     8,     9,    10,    11,     5,   149,    -1,
      28,    -1,    -1,    -1,    -1,    20,    -1,    15,    16,    17,
      18,     5,    -1,    28,    -1,     5,    24,    -1,    -1,    27,
      -1,    15,    16,    17,    18,    15,    16,    17,    18,     5,
      -1,    -1,    -1,    27,    -1,    -1,    -1,    27,    -1,    15,
      16,    17,    18,    15,    16,    -1,    -1,    -1,    24,    -1,
      22,    -1,    -1,    12,    26,    -1,    15,    16,    -1,    -1,
      32,    20,    12,    22,    23,    15,    16,    26,    15,    16,
      20,    -1,    22,    15,    16,    22,    26,    -1,    20,    26,
      22,    23,    15,    16,    26,    27,    -1,    20,    21,    22,
      15,    16,    -1,    26,    -1,    20,    -1,    22,    -1,    -1,
      -1,    26
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    35,    36,     0,     3,     4,    37,    38,    43,    20,
      20,    25,    25,    26,    44,    31,     3,     4,    27,    41,
      42,    33,    15,    16,    22,    26,    45,    20,    20,    40,
      27,    30,    15,    16,    20,    22,    26,    58,    73,    45,
      45,    45,     5,    15,    16,    17,    18,    32,    31,    28,
      39,    42,    73,    73,    26,    73,     5,    15,    16,    17,
      18,    25,    27,    45,    45,    45,    45,    45,    25,    32,
      45,    46,    28,    23,    27,    59,    60,    73,    27,    73,
      73,    73,    73,    73,    32,     3,     4,     6,     8,     9,
      10,    11,    20,    29,    47,    48,    49,    50,    51,    52,
      53,    56,    57,    58,    61,    62,    64,    65,    66,    67,
      68,    46,    27,    30,    20,    20,    26,    26,    12,    26,
      63,    69,    70,    71,    72,    73,    26,    26,    31,    33,
      25,    28,    47,    28,    47,     7,    28,    64,    65,    29,
      60,    33,    31,    69,    73,    23,    72,    70,    73,    13,
      14,    24,    69,    20,    54,    62,    73,    23,    63,    73,
      46,    46,    28,    64,    65,    46,    63,    73,    73,    27,
      27,    30,    27,    71,    72,    73,    27,    25,    32,    29,
      29,    46,    29,    32,    59,    69,    33,    29,    27,    25,
      20,    21,    73,    55,    62,    31,    27,    73,    32
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 6:

/* Line 1455 of yacc.c  */
#line 166 "a2.y"
    {}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 172 "a2.y"
    {cout << (yyvsp[(2) - (5)].strin1) << ":\n"; cout << (yyvsp[(4) - (5)].code_ptr) -> code ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 172 "a2.y"
    {local_variables.clear(); }
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 173 "a2.y"
    {cout << (yyvsp[(2) - (4)].strin1) << ":\n"; }
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 173 "a2.y"
    {local_variables.clear(); }
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 175 "a2.y"
    {(yyval.code_ptr) = (yyvsp[(1) - (3)].code_ptr); (yyval.code_ptr) -> val = (yyval.code_ptr) -> val + 1; (yyval.code_ptr) -> code = (yyval.code_ptr) -> code + (yyvsp[(3) - (3)].code_ptr) -> code + " = param" + string(to_string((yyvsp[(1) - (3)].code_ptr) -> val)) + "\n"; }
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 176 "a2.y"
    {(yyval.code_ptr) = (yyvsp[(1) - (1)].code_ptr); (yyval.code_ptr) -> val = 1;  (yyval.code_ptr) -> code = (yyval.code_ptr) -> code + " = param" + string(to_string((yyval.code_ptr) -> val)) + "\n"; }
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 178 "a2.y"
    {local_variables.insert({(yyvsp[(2) - (2)].strin1), INTEGER_TYPE});		 (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(2) - (2)].strin1);	}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 179 "a2.y"
    {local_variables.insert({(yyvsp[(2) - (4)].strin1), CHARACTER_ARRAY_TYPE}); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(2) - (4)].strin1);	}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 180 "a2.y"
    {local_variables.insert({(yyvsp[(2) - (5)].strin1), CHARACTER_ARRAY_TYPE}); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(2) - (5)].strin1);	}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 183 "a2.y"
    {cout << "global " << (yyvsp[(2) - (2)].strin1) << "\n"; }
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 183 "a2.y"
    {global_variables.insert({(yyvsp[(2) - (6)].strin1), INTEGER_TYPE}); cout << (yyvsp[(5) - (6)].rvalue_ptr) -> code ; cout << (yyvsp[(2) - (6)].strin1) << " = " << (yyvsp[(5) - (6)].rvalue_ptr) -> registert << "\n";	}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 184 "a2.y"
    {global_variables.insert({(yyvsp[(2) - (3)].strin1), INTEGER_TYPE}); cout << "global " << (yyvsp[(2) - (3)].strin1) << "\n"; 		}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 185 "a2.y"
    {global_variables.insert({(yyvsp[(2) - (6)].strin1), CHARACTER_ARRAY_TYPE}); /*cout << "global what ?\n";*/}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 187 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = " << $1 << "\n";
 (yyval.registert) = register_string.c_str();					}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 189 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = " << $1 << " + " << $3 << "\n";
 (yyval.registert) = register_string.c_str(); 	}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 191 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = " << $1 << " - " << $3 << "\n"; 
(yyval.registert) = register_string.c_str(); 	}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 193 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = " << $1 << " / " << $3 << "\n"; 
(yyval.registert) = register_string.c_str(); 	}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 195 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = " << $1 << " * " << $3 << "\n"; 
(yyval.registert) = register_string.c_str(); 	}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 197 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = " << $1 << " ** " << $3 << "\n";
 (yyval.registert) = register_string.c_str(); 	}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 199 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = -" << $2 << "\n";
 (yyval.registert) = register_string.c_str(); 				}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 201 "a2.y"
    {string& register_string = *(new string(current_register_string())); //cout << register_string << " = +" << $2 << "\n";
 (yyval.registert) = register_string.c_str(); 				}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 203 "a2.y"
    {(yyval.registert) = (yyvsp[(2) - (3)].registert); }
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 209 "a2.y"
    {}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 218 "a2.y"
    {cout << (yyvsp[(1) - (1)].code_ptr) -> code; }
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 219 "a2.y"
    {cout << (yyvsp[(1) - (1)].rvalue_ptr) -> code; }
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 220 "a2.y"
    {/*Incoming*/		 }
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 221 "a2.y"
    {cout << (yyvsp[(1) - (1)].code_ptr) -> code; }
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 222 "a2.y"
    {cout << (yyvsp[(1) - (1)].code_ptr) -> code; }
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 227 "a2.y"
    {cout << "goto " << (yyvsp[(1) - (4)].string_ptr) -> str << "\n"; cout << (yyvsp[(1) - (4)].string_ptr) -> str1 << ":\n"; }
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 228 "a2.y"
    {cout << "goto " << (yyvsp[(1) - (2)].string_ptr) -> str << "\n"; cout << (yyvsp[(1) - (2)].string_ptr) -> str1 << ":\n"; }
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 230 "a2.y"
    {
	string start_label = current_label_string();
	string true_jump = current_label_string();
	string false_jump = current_label_string(); //This is the same as end_label
	conditional_node* root = (yyvsp[(3) - (4)].node_ptr);
	root -> true_jump = true_jump;
	root -> false_jump = false_jump;

	traversalsettruefalse(root);
	cout << start_label << ":\n";
	codeoutput_conditionalstree(root);
	cout << true_jump << ":\n";

	(yyval.string_ptr) = new struct someString;
	(yyval.string_ptr) -> str = start_label;  
	(yyval.string_ptr) -> str1 = false_jump;
}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 256 "a2.y"
    {
	cout << (yyvsp[(1) - (4)].string_ptr) -> str2 ;
	cout << "goto " << (yyvsp[(1) - (4)].string_ptr) -> str << "\n";
	cout << (yyvsp[(1) - (4)].string_ptr) -> str1 << ":\n";
}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 261 "a2.y"
    {
	cout << (yyvsp[(1) - (2)].string_ptr) -> str2 ;
	cout << "goto " << (yyvsp[(1) - (2)].string_ptr) -> str << "\n";
	cout << (yyvsp[(1) - (2)].string_ptr) -> str1 << ":\n";
}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 267 "a2.y"
    {
	string start_label = current_label_string();
	string true_jump = current_label_string();
	string false_jump = current_label_string();
	conditional_node* root = (yyvsp[(5) - (8)].node_ptr);
	string Initialisationcode = (yyvsp[(3) - (8)].code_ptr) -> code;
	string PerloopAssignmentCode = (yyvsp[(7) - (8)].code_ptr) -> code;
	root -> true_jump = true_jump;
	root -> false_jump = false_jump;

	cout << Initialisationcode ; 
	traversalsettruefalse(root);
	cout << start_label << ":\n";
	codeoutput_conditionalstree(root);
	cout << true_jump << ":\n";
	
	(yyval.string_ptr) = new struct someString;
	(yyval.string_ptr) -> str = start_label;  
	(yyval.string_ptr) -> str1 = false_jump;
	(yyval.string_ptr) -> str2 = PerloopAssignmentCode;
}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 288 "a2.y"
    {(yyval.code_ptr) = (yyvsp[(1) - (1)].code_ptr); 					}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 289 "a2.y"
    {(yyval.code_ptr) = new struct code_node; }
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 291 "a2.y"
    {(yyval.code_ptr) = (yyvsp[(1) - (1)].code_ptr); 					}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 292 "a2.y"
    {(yyval.code_ptr) = new struct code_node; }
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 295 "a2.y"
    {(yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyval.code_ptr) -> code = (yyvsp[(2) - (2)].rvalue_ptr) -> code + "retval = " + string((yyvsp[(2) - (2)].rvalue_ptr) -> registert) + "\n" + "return\n"; }
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 296 "a2.y"
    {(yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(2) - (2)].rvalue_ptr) -> code + "retval = " + string((yyvsp[(2) - (2)].rvalue_ptr) -> registert) + "\n" + "return\n"; }
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 297 "a2.y"
    {(yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = "return\n"; }
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 305 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = "call " + string((yyvsp[(1) - (3)].strin1)) + "\n" + register_string + " = retval\n"; (yyval.rvalue_ptr) -> registert = register_string; }
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 306 "a2.y"
    {
	string& register_string = *(new string(current_register_string())); 
	(yyval.rvalue_ptr) = new struct rvalue; 
	(yyval.rvalue_ptr) -> code = (yyvsp[(3) - (4)].arguments_info) -> code;	//Arguments initialising code, sets up register values to put into param<num>
	for (int i = 0; i < ((yyvsp[(3) - (4)].arguments_info) -> registerst).size(); i++) {
		(yyval.rvalue_ptr) -> code = (yyval.rvalue_ptr) -> code + "param" + string(to_string(i + 1)) + " = " + ((yyvsp[(3) - (4)].arguments_info) -> registerst)[i] + "\n";
	}
	(yyval.rvalue_ptr) -> code = (yyval.rvalue_ptr) -> code + "call " + string((yyvsp[(1) - (4)].strin1)) + "\n" + register_string + " = retval\n"; 
	(yyval.rvalue_ptr) -> registert = register_string; }
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 316 "a2.y"
    {(yyval.arguments_info) = new struct rvalue_list; (yyval.arguments_info) -> code = (yyvsp[(1) - (1)].rvalue_ptr) -> code; ((yyval.arguments_info) -> registerst).push_back((yyvsp[(1) - (1)].rvalue_ptr) -> registert); }
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 317 "a2.y"
    {(yyval.arguments_info) = (yyvsp[(1) - (3)].arguments_info); (yyval.arguments_info) -> code = (yyval.arguments_info) -> code + (yyvsp[(3) - (3)].rvalue_ptr) -> code; ((yyval.arguments_info) -> registerst).push_back((yyvsp[(3) - (3)].rvalue_ptr) -> registert); }
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 319 "a2.y"
    {(yyval.rvalue_ptr) = (yyvsp[(1) - (1)].rvalue_ptr); }
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 320 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = register_string + " = " + string((yyvsp[(1) - (1)].strin1)) + "\n"; (yyval.rvalue_ptr) -> registert = register_string; }
    break;

  case 65:

/* Line 1455 of yacc.c  */
#line 323 "a2.y"
    {local_variables.insert({(yyvsp[(2) - (2)].strin1), INTEGER_TYPE}); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = ""; }
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 324 "a2.y"
    {local_variables.insert({(yyvsp[(2) - (4)].strin1), INTEGER_TYPE}); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(4) - (4)].rvalue_ptr) -> code + (yyvsp[(2) - (4)].strin1) + " = " + (yyvsp[(4) - (4)].rvalue_ptr) -> registert + "\n"; }
    break;

  case 67:

/* Line 1455 of yacc.c  */
#line 325 "a2.y"
    {local_variables.insert({(yyvsp[(2) - (4)].strin1), INTEGER_TYPE}); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(4) - (4)].rvalue_ptr) -> code + (yyvsp[(2) - (4)].strin1) + " = " + (yyvsp[(4) - (4)].rvalue_ptr) -> registert + "\n"; }
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 326 "a2.y"
    {local_variables.insert({(yyvsp[(2) - (5)].strin1), CHARACTER_ARRAY_TYPE}); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = ""; }
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 329 "a2.y"
    {checkVariableDefined((yyvsp[(1) - (3)].strin1)); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(3) - (3)].rvalue_ptr) -> code + (yyvsp[(1) - (3)].strin1) + " = " + (yyvsp[(3) - (3)].rvalue_ptr) -> registert + "\n"; }
    break;

  case 70:

/* Line 1455 of yacc.c  */
#line 330 "a2.y"
    {checkVariableDefined((yyvsp[(1) - (3)].strin1)); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(3) - (3)].rvalue_ptr) -> code + (yyvsp[(1) - (3)].strin1) + " = " + (yyvsp[(3) - (3)].rvalue_ptr) -> registert + "\n"; }
    break;

  case 71:

/* Line 1455 of yacc.c  */
#line 331 "a2.y"
    {checkVariableDefined((yyvsp[(1) - (6)].strin1)); (yyval.code_ptr) = new struct code_node; (yyval.code_ptr) -> code = (yyvsp[(3) - (6)].rvalue_ptr) -> code + (yyvsp[(6) - (6)].rvalue_ptr) -> code + (yyvsp[(1) - (6)].strin1) + "[" + ((yyvsp[(3) - (6)].rvalue_ptr) -> registert) + "] = " + (yyvsp[(6) - (6)].rvalue_ptr) -> registert + "\n"; }
    break;

  case 72:

/* Line 1455 of yacc.c  */
#line 332 "a2.y"
    {checkVariableDefined((yyvsp[(1) - (6)].strin1)); (yyval.code_ptr) = new struct code_node; string register_string = current_register_string(); (yyval.code_ptr) -> code = (yyvsp[(3) - (6)].rvalue_ptr) -> code + register_string + " = " + string((yyvsp[(6) - (6)].strin1)) + "\n" + string((yyvsp[(1) - (6)].strin1)) + "[" + ((yyvsp[(3) - (6)].rvalue_ptr) -> registert) + "] = " + register_string + "\n"; }
    break;

  case 73:

/* Line 1455 of yacc.c  */
#line 333 "a2.y"
    {checkVariableDefined((yyvsp[(1) - (3)].strin1)); (yyval.code_ptr) = new struct code_node; string register_string = current_register_string(); (yyval.code_ptr) -> code = register_string + " = " + string((yyvsp[(3) - (3)].strin1)) + "\n" + string((yyvsp[(1) - (3)].strin1)) + " = " + register_string + "\n"; }
    break;

  case 74:

/* Line 1455 of yacc.c  */
#line 334 "a2.y"
    {
		checkVariableDefined((yyvsp[(1) - (9)].strin1)); checkVariableDefined((yyvsp[(6) - (9)].strin1)); (yyval.code_ptr) = new struct code_node; 
		string current_register = current_register_string();
		(yyval.code_ptr) -> code = (yyvsp[(3) - (9)].rvalue_ptr) -> code + (yyvsp[(8) - (9)].rvalue_ptr) -> code + current_register + " = " + (yyvsp[(6) - (9)].strin1) + "[" + (yyvsp[(8) - (9)].rvalue_ptr) -> registert + "]" + "\n" + (yyvsp[(1) - (9)].strin1) + "[" + ((yyvsp[(3) - (9)].rvalue_ptr) -> registert) + "] = " + current_register + "\n"; }
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 341 "a2.y"
    {
	string true_jump = current_label_string();
	string false_jump = current_label_string();
	string end_jump = current_label_string();
	string outputrvalue_register = current_register_string();
	conditional_node* root = (yyvsp[(1) - (1)].node_ptr);
	root -> true_jump = true_jump;
	root -> false_jump = false_jump;
	
	traversalsettruefalse(root);
	string code;
	codestring_conditionalstree(root, code);
	code = code + true_jump + ":\n";
	code = code + outputrvalue_register + " = 1\n";
	code = code + "goto " + end_jump + "\n";
	code = code + false_jump + ":\n"; 
	code = code + outputrvalue_register + " = 0\n";
	code = code + end_jump + ":\n";

	(yyval.rvalue_ptr) = new struct rvalue;
	(yyval.rvalue_ptr) -> code = code;
	(yyval.rvalue_ptr) -> registert = outputrvalue_register;
}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 367 "a2.y"
    {cout << (yyvsp[(1) - (1)].string_ptr) -> str1 << ":\n"; }
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 368 "a2.y"
    {cout << (yyvsp[(1) - (3)].string_ptr) -> str1 << ":\n"; }
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 370 "a2.y"
    {cout << (yyvsp[(1) - (3)].string_ptr) -> str1 << ":\n"; }
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 371 "a2.y"
    {cout << (yyvsp[(1) - (5)].string_ptr) -> str1 << ":\n"; }
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 374 "a2.y"
    {(yyval.string_ptr) = (yyvsp[(1) - (2)].string_ptr); cout << (yyvsp[(1) - (2)].string_ptr) -> str << ":\n"; }
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 375 "a2.y"
    {(yyval.string_ptr) = (yyvsp[(1) - (2)].string_ptr); (yyval.string_ptr) -> str1 = current_label_string(); cout << "goto " << (yyval.string_ptr) -> str1 << "\n"; cout << (yyvsp[(1) - (2)].string_ptr) -> str << ":\n"; }
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 376 "a2.y"
    {(yyval.string_ptr) = (yyvsp[(1) - (4)].string_ptr); (yyval.string_ptr) -> str1 = current_label_string(); cout << "goto " << (yyval.string_ptr) -> str1 << "\n"; cout << (yyvsp[(1) - (4)].string_ptr) -> str << ":\n"; }
    break;

  case 85:

/* Line 1455 of yacc.c  */
#line 378 "a2.y"
    {
	string true_jump = current_label_string();	//Essentially the label to the code body of the if statement
	string false_jump = current_label_string(); //Essentially end label of if statement, (means goes to else)
	struct conditional_node* root = (yyvsp[(3) - (4)].node_ptr);			//The dfs node sets stuff below
	root -> true_jump = true_jump;
	root -> false_jump = false_jump;
	//First traversal to set true_jump , false_jump for all nodes
	traversalsettruefalse(root);
	//Second traversal to write the codes
	codeoutput_conditionalstree(root);
	//output the true_label (i.e the code body label of the if statement)
	cout << true_jump << ":\n";
	//Saving the false / end label to print after body
	(yyval.string_ptr) = new struct someString;
	(yyval.string_ptr) -> str = false_jump;
}
    break;

  case 86:

/* Line 1455 of yacc.c  */
#line 396 "a2.y"
    {(yyval.node_ptr) = (yyvsp[(1) - (1)].node_ptr); }
    break;

  case 87:

/* Line 1455 of yacc.c  */
#line 397 "a2.y"
    {
	(yyval.node_ptr) = new struct conditional_node;
	(yyval.node_ptr) -> start_label = current_label_string();
	(yyval.node_ptr) -> conditional_node_type = OR_OPERATION;
	(yyval.node_ptr) -> left = (yyvsp[(1) - (3)].node_ptr);
	(yyval.node_ptr) -> right = (yyvsp[(3) - (3)].node_ptr);
}
    break;

  case 88:

/* Line 1455 of yacc.c  */
#line 404 "a2.y"
    {(yyval.node_ptr) = (yyvsp[(1) - (1)].node_ptr); }
    break;

  case 89:

/* Line 1455 of yacc.c  */
#line 405 "a2.y"
    {
	(yyval.node_ptr) = new struct conditional_node;
	(yyval.node_ptr) -> start_label = current_label_string();
	(yyval.node_ptr) -> conditional_node_type = AND_OPERATION;
	(yyval.node_ptr) -> left = (yyvsp[(1) - (3)].node_ptr);
	(yyval.node_ptr) -> right = (yyvsp[(3) - (3)].node_ptr);
}
    break;

  case 90:

/* Line 1455 of yacc.c  */
#line 412 "a2.y"
    {(yyval.node_ptr) = (yyvsp[(1) - (1)].node_ptr); }
    break;

  case 91:

/* Line 1455 of yacc.c  */
#line 413 "a2.y"
    {
	(yyval.node_ptr) = new struct conditional_node; 
	(yyval.node_ptr) -> start_label = current_label_string(); 
	(yyval.node_ptr) -> conditional_node_type = LEAF; 
	(yyval.node_ptr) -> registert = current_register_string();
	(yyval.node_ptr) -> precode = (yyval.node_ptr) -> start_label + ":\n" + (yyvsp[(1) - (3)].rvalue_ptr) -> code + (yyvsp[(3) - (3)].rvalue_ptr) -> code + (yyval.node_ptr) -> registert + " = " + (yyvsp[(1) - (3)].rvalue_ptr) -> registert + " " + (yyvsp[(2) - (3)].strin1) + " " + (yyvsp[(3) - (3)].rvalue_ptr) -> registert + "\n";
	(yyval.node_ptr) -> left = (yyval.node_ptr) -> right = nullptr;
}
    break;

  case 92:

/* Line 1455 of yacc.c  */
#line 421 "a2.y"
    {
	(yyval.node_ptr) = new struct conditional_node;
	(yyval.node_ptr) -> start_label = current_label_string();
	(yyval.node_ptr) -> conditional_node_type = NOT_OPERATION;
	(yyval.node_ptr) -> left = (yyvsp[(2) - (2)].node_ptr);
	(yyval.node_ptr) -> right = nullptr;
}
    break;

  case 93:

/* Line 1455 of yacc.c  */
#line 428 "a2.y"
    {(yyval.node_ptr) = (yyvsp[(2) - (3)].node_ptr); }
    break;

  case 94:

/* Line 1455 of yacc.c  */
#line 434 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = register_string + " = " + (yyvsp[(1) - (1)].strin1) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 95:

/* Line 1455 of yacc.c  */
#line 435 "a2.y"
    {checkVariableDefined((yyvsp[(1) - (1)].strin1)); string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = register_string + " = " + (yyvsp[(1) - (1)].strin1) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 96:

/* Line 1455 of yacc.c  */
#line 437 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = ((yyvsp[(2) - (2)].rvalue_ptr) -> code) + register_string + " = -" + ((yyvsp[(2) - (2)].rvalue_ptr) -> registert) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 97:

/* Line 1455 of yacc.c  */
#line 438 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = ((yyvsp[(2) - (2)].rvalue_ptr) -> code) + register_string + " = +" + ((yyvsp[(2) - (2)].rvalue_ptr) -> registert) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 98:

/* Line 1455 of yacc.c  */
#line 439 "a2.y"
    {(yyval.rvalue_ptr) = (yyvsp[(1) - (1)].rvalue_ptr); }
    break;

  case 99:

/* Line 1455 of yacc.c  */
#line 440 "a2.y"
    {(yyval.rvalue_ptr) = (yyvsp[(2) - (3)].rvalue_ptr); }
    break;

  case 100:

/* Line 1455 of yacc.c  */
#line 441 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = ((yyvsp[(1) - (3)].rvalue_ptr) -> code) + ((yyvsp[(3) - (3)].rvalue_ptr) -> code) + register_string + " = " + ((yyvsp[(1) - (3)].rvalue_ptr) -> registert) + " * " + ((yyvsp[(3) - (3)].rvalue_ptr) -> registert) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 101:

/* Line 1455 of yacc.c  */
#line 442 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = ((yyvsp[(1) - (3)].rvalue_ptr) -> code) + ((yyvsp[(3) - (3)].rvalue_ptr) -> code) + register_string + " = " + ((yyvsp[(1) - (3)].rvalue_ptr) -> registert) + " / " + ((yyvsp[(3) - (3)].rvalue_ptr) -> registert) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 102:

/* Line 1455 of yacc.c  */
#line 443 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = ((yyvsp[(1) - (3)].rvalue_ptr) -> code) + ((yyvsp[(3) - (3)].rvalue_ptr) -> code) + register_string + " = " + ((yyvsp[(1) - (3)].rvalue_ptr) -> registert) + " - " + ((yyvsp[(3) - (3)].rvalue_ptr) -> registert) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 103:

/* Line 1455 of yacc.c  */
#line 444 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = ((yyvsp[(1) - (3)].rvalue_ptr) -> code) + ((yyvsp[(3) - (3)].rvalue_ptr) -> code) + register_string + " = " + ((yyvsp[(1) - (3)].rvalue_ptr) -> registert) + " + " + ((yyvsp[(3) - (3)].rvalue_ptr) -> registert) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;

  case 104:

/* Line 1455 of yacc.c  */
#line 445 "a2.y"
    {string& register_string = *(new string(current_register_string())); (yyval.rvalue_ptr) = new struct rvalue; (yyval.rvalue_ptr) -> code = ((yyvsp[(1) - (3)].rvalue_ptr) -> code) + ((yyvsp[(3) - (3)].rvalue_ptr) -> code) + register_string + " = " + ((yyvsp[(1) - (3)].rvalue_ptr) -> registert) + " ** " + ((yyvsp[(3) - (3)].rvalue_ptr) -> registert) + "\n"; (yyval.rvalue_ptr) -> registert = register_string.c_str(); }
    break;



/* Line 1455 of yacc.c  */
#line 2436 "y.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1675 of yacc.c  */
#line 448 "a2.y"


void yyerror(const char *s) {
    fprintf(stderr, "%s\n", s);
	exit(1);
}

int main(void) {
    yyparse();
	
    return 0;
}

