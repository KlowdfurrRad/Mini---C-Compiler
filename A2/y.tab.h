
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton interface for Bison's Yacc-like parsers in C
   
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

/* Line 1676 of yacc.c  */
#line 136 "a2.y"

	int val;
	const char* strin1;
	const char* registert;
	struct someString* string_ptr;
	struct code_node* code_ptr;
	struct rvalue* rvalue_ptr;
	struct conditional_node* node_ptr;
	struct rvalue_list* arguments_info;



/* Line 1676 of yacc.c  */
#line 103 "y.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


