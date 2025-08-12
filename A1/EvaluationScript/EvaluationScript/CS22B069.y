%token EQ IDENTIFIER CONSTANT DATATYPE EXP IF ELSE VOID COMPARATOR PRINTF STRING RETURN WHILE FOR
%token<strin1> IDENTIFIER
%type<val> expr
%type<val> lvalue
%{
	#include<bits/stdc++.h>
	using namespace std;
	void yyerror(const char *);
	int yylex(void);

//----CLASSES----------------

//-------FUNCTION DEFINITIONS------------


//-------GLOBAL VARIABLES----------------
	extern char *yytext;
	extern int lineno;
	map<string,int> num_indirection;
%}

%left '+' '-'
%left '*' '/'
%right EXP

%union{
	int val;
	char* strin1;
	void* ptr;
}

%%

program: lines
;

lines: lines statement
| statement
;

statement:funct_definition
| ifconstruct {
	//cout<<"if construct became a statement\n"<<endl;
}
| whileconstruct
| forconstruct
| semicolonawaitstatement ';'
;

semicolonawaitstatement: 
| assignment
| functioncall
| print_statement
| returnstatement
| multideclaration
| functiondeclaration
;

whileconstruct: WHILE '(' conditional ')' '{' lines '}' 
| WHILE '(' conditional ')' '{' '}'
| WHILE '(' conditional ')' statement
;

//Below in statements i put lots of excess statements , check it out
//also below for empty I have given like pain 
forconstruct: FOR '(' firstforconstruct ';' secondforconstruct ';' thirdforconstruct ')' '{' lines '}'
| FOR '(' firstforconstruct ';' secondforconstruct ';' thirdforconstruct ')' '{' '}'
| FOR '(' firstforconstruct ';' secondforconstruct ';' thirdforconstruct ')' statement
;
firstforconstruct: multideclaration
| assignment
| expr
| {}
;
secondforconstruct: conditional
| {}
;
thirdforconstruct: multideclaration
| assignment
| expr
| {}
;

returnstatement: RETURN expr
| RETURN
;

print_statement: PRINTF '(' STRING ',' arguments ')'
| PRINTF '(' STRING ')'
;

//maybe try to make the below code more modular
funct_definition: DATATYPE IDENTIFIER '(' functionargs ')' '{' lines '}'{
	//cout<<"function created\n";
}
| DATATYPE IDENTIFIER '(' functionargs ')' '{' '}'{
	//cout<<"function created\n";
}
| VOID IDENTIFIER '(' functionargs ')' '{' lines '}'
| VOID IDENTIFIER '(' functionargs ')' '{' '}' 
| DATATYPE IDENTIFIER '(' ')' '{' lines '}'{
	//cout<<"function created\n";
}
| DATATYPE IDENTIFIER '(' ')' '{' '}'{
	//cout<<"function created\n";
}
| VOID IDENTIFIER '(' ')' '{' lines '}'
| VOID IDENTIFIER '(' ')' '{' '}' 
;

//non sensically using declaration here. Only problem is that int arr[] also we need for function args
functionargs: functionargs ',' declaration
| declaration
;
declaration: DATATYPE IDENTIFIER '[' expr ']' '[' expr ']'{
	string varname = $2;
	num_indirection.insert({varname,2});
}
| DATATYPE IDENTIFIER '[' ']' '[' expr ']'{
	string varname = $2;
	num_indirection.insert({varname,2});
}
| DATATYPE IDENTIFIER '[' expr ']'{
	string varname = $2;
	num_indirection.insert({varname,1});
}
| DATATYPE IDENTIFIER{
	string varname = $2;
	num_indirection.insert({varname,0});
}
| DATATYPE IDENTIFIER '[' ']'{
	string varname = $2;
	num_indirection.insert({varname,1});
}
;
functiondeclaration: DATATYPE IDENTIFIER '(' functionargs ')'
| DATATYPE IDENTIFIER '(' ')'
| VOID IDENTIFIER '(' functionargs ')'
| VOID IDENTIFIER '(' ')'
;

functioncall: IDENTIFIER '(' ')'
| IDENTIFIER '(' arguments ')'
;
arguments: argument
| arguments ',' argument
;
argument: expr
| STRING
;

multideclaration: DATATYPE seriesvariables {
	//cout<<"multideclaration\n";
}
;
seriesvariables: seriesvariables ','  onevariable
| onevariable
;
onevariable: IDENTIFIER '[' expr ']' '[' expr ']'{
	string varname = $1;
	num_indirection.insert({varname,2});
}
| IDENTIFIER '[' expr ']' {
	string varname = $1;
	num_indirection[varname] = 1;
}
| IDENTIFIER{
	string varname = $1;
	//cout<<"creating the variable"<<varname<<"\n";
}
;

assignment: lvalue EQ expr
;

//maybe make it more modular
//ifconstruct: IF '(' conditional ')' '{'  '}' elseconstruct 
//| IF '(' conditional ')' '{' lines '}' elseconstruct
//| IF '(' conditional ')' statement elseconstruct
//| IF '(' conditional ')' statement 
//| IF '(' conditional ')' '{' '}'
//| IF '(' conditional ')' '{' lines '}'
//;

//made it modular, but problem is that we are getting a shift-reduce error
ifconstruct: initialif elseconstruct
| initialif
;

initialif: IF '(' conditional ')' statement 
| IF '(' conditional ')' '{' '}'
| IF '(' conditional ')' '{' lines '}'
;

elseconstruct: ELSE '{' lines '}'
| ELSE '{' '}'
| ELSE statement
;

//In this assignment
//We were asked to invalidate comparison of the form 
//  arr COMPARATOR expr , expr COMPARATOR arr 
//were arrr is any 1d , 2d array 
//I am doing this by storing whether or not an expression is an arr ! 
//If its an arr it will have value 1 (1d), 2 (2d)
//If its 0 that means its normal / is group of things !

conditional: expr COMPARATOR expr {
	if($1 != 0 || $3 != 0)yyerror("syntax error");
}
;

lvalue: IDENTIFIER { 
	string varname = $1;
	//cout<<varname<<"\n";
	if(num_indirection.find(varname) != num_indirection.end()) $$ = num_indirection[$1]; 
	else {
		$$ = 0;
	}
	//cout<<"lvalue thing:"<<$$<<"\n";
}
| IDENTIFIER '[' expr ']' { 
	string varname = $1;
	if(num_indirection.find(varname) != num_indirection.end()) $$ = num_indirection[$1] - 1; 
	else $$ = 0;
}
| IDENTIFIER '[' expr ']' '[' expr ']' {
	string varname = $1; 
	if(num_indirection.find(varname) != num_indirection.end()) $$ = num_indirection[$1] - 2; 
	else $$ = 0;
}
;

//rvalue was added only after function calls became a thing
//rvalue: expr
//| functioncall
//;

//check the below expr logic.
expr: CONSTANT { $$ = 0; }
| lvalue {$$ = $1; }
| '-' expr {$$ = 0; }
| '+' expr {$$ = 0; }
| functioncall {$$ = 0; }
| '(' expr ')' {$$ = 0; }
| expr '*' expr {$$ = 0; }
| expr '/' expr {$$ = 0; }
| expr '-' expr {$$ = 0; }
| expr '+' expr {$$ = 0; }
| expr EXP expr {$$ = 0; }
;

%%

void yyerror(const char *s) {
    //fprintf(stderr, "%s\n", s);
	cout << lineno ;
	exit(1);
}

int main(void) {
    yyparse();
	
    return 0;
}
