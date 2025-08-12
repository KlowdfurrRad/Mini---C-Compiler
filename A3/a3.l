%{
	#include<bits/stdc++.h>
	using namespace std;
	#include "a3.tab.h"
	void yyerror(const char *);
	int lineno = 1;
%}

%%

"if"					{return IF;}
"goto" 					{return GOTO;}
"return"				{return RETURN;}
"global"				{return GLOBAL;}
"call"					{return CALL;}

[L][0-9]+				{yylval.str = strdup(yytext); return LABEL; }	
[L][0-9]+[:] 			{yylval.str = strdup(yytext); return LABEL_DEF;}
[\*\+\-\/]				{yylval.str = strdup(yytext); return OPERATION;}
[\[\]()\{\}\;\=,+\-*/\:] {return *yytext;}
[0-9]+ 					{yylval.str = strdup(yytext); return CONSTANT;}
\"([^\"]|\\\")*\" 				{yylval.str = strdup(yytext); return CONSTANT_STRING;}
\'([^\']|\\\'|\\0|\\\\|\\n)\'			{yylval.str = strdup(yytext); return CONSTANT_CHAR;}
[a-zA-Z\_][a-zA-Z_0-9]*[:] {yylval.str = strdup(yytext); return FUNC_LABEL;}
[a-zA-Z\_][a-zA-Z_0-9]* {yylval.str = strdup(yytext); return IDENTIFIER;}

("<=")|(">=")|("==")|("!=")|("<")|(">") {
	yylval.str = strdup(yytext);
	return COMPARATOR; }

[\n] {lineno++; }

[ \t]	{ }

.	{yyerror("unknown character");}
%%

int yywrap(void) {
    return 1;
}