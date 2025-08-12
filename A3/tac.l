%{
	#include<bits/stdc++.h>
	using namespace std;
	#include "tac.tab.h"
	void yyerror(const char *);
	int lineno = 1;
%}
%x C_COMMENT

%%

"//".*						{/*COMMENT*/	}
"/*"([^*]|\*+[^*/])*\*+"/"  ;
\#include[ ]*\<stdio.h\>	{/*Just header*/}
"if"			{return IF;}
"else" 			{return ELSE;}
"return"		{return RETURN;}
"while" 		{return WHILE;}
"for" 			{return FOR;}
"int"			{return INT;}
"char"			{return CHAR;}
"||"			{return BOOL_OR;}
"&&"			{return BOOL_AND;}
"!"				{return NOT;}

[\[\]()\{\}\;\=,+\-*/] {return *yytext;}
[0-9]+ 				{yylval.strin1 = strdup(yytext); return CONSTANT;}
\"([^\"]|\\\")*\" 		{yylval.strin1 = strdup(yytext); return CONSTANT_STRING;}
\'([^\']|\\\'|\\0|\\\\|\\n)\'		{yylval.strin1 = strdup(yytext); return CONSTANT_CHAR;}
[a-zA-Z\_][a-zA-Z_0-9]* {yylval.strin1 = strdup(yytext); return IDENTIFIER;}

("<=")|(">=")|("==")|("!=")|("<")|(">") {
	yylval.strin1 = strdup(yytext);
	return COMPARATOR; }

[\n] {lineno++; }

[ \t]	{ }

.	{yyerror("unknown character");}
%%

int yywrap(void) {
    return 1;
}