%{
	#include<bits/stdc++.h>
	using namespace std;
	#include "a4.tab.h"
	void yyerror(const char *);
	int lineno = 1;
%}

%%

"if"					{return IF;											}
"goto"					{return GOTO;										}
"print"					{return PRINT;										}
("<=")|(">=")|("==")|("!=")|("<")|(">") {return COMPARATOR;					}
[0-9]+[:]				{yylval.str = strdup(yytext); return LINENUMBER;	}
[0-9]+ 					{yylval.str = strdup(yytext); return INT;										}
[a-zA-Z_][a-zA-Z_0-9]* 	{yylval.str = strdup(yytext); return IDENTIFIER;	}
[\-\+\*\/\:\!\=]			{return *yytext;									}

[\n] {lineno++; }
[ \t]	{ }

.	{yyerror("unknown character");}
%%

int yywrap(void) {
    return 1;
}