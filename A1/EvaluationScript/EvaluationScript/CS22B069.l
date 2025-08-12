%{
	#include<bits/stdc++.h>
	using namespace std;
	#include "y.tab.h"
	void yyerror(const char *);
	int lineno = 1;
%}

%%

"if" {return IF;}

"else" {return ELSE;}

"return" {return RETURN;}

"while" {return WHILE;}

"for" {return FOR;}

("<=")|(">=")|("==")|("!=")|("<")|(">") {
	//printf("is comp: %s\n",yytext);
	return COMPARATOR; }

("void") {return VOID;}

("int")|("float")|("char") {return DATATYPE;}

\'[^"'""]\' {return CONSTANT;}

\"[^\"]*\" {return STRING;}

[a-zA-Z\_][^"\{\}\[\]<>\n\t\f /=();,+\-*\.\"\'"]* {yylval.strin1 = strdup(yytext); return IDENTIFIER;}

"**" {return EXP; }

"=" { //printf("equal");
	return EQ;}

[0-9]+ {return CONSTANT;}

[0-9]+[.][0-9]+ {return CONSTANT;}

[\[\]()\{\};,+\-*/] {return *yytext;}

[\n] {lineno++; }

[ \t]	{ }

.	{yyerror("unknown character");}
%%

int yywrap(void) {
    return 1;
}