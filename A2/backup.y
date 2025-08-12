%token INT CHAR EXP IF ELSE PRINTF RETURN WHILE FOR NOT BOOL_OR BOOL_AND

%{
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

%}

%left '+' '-'
%left '*' '/'
%right EXP

%union{
	int val;
	const char* strin1;
	const char* registert;
	struct someString* string_ptr;
	struct code_node* code_ptr;
	struct rvalue* rvalue_ptr;
	struct conditional_node* node_ptr;
	struct rvalue_list* arguments_info;
}

%token<strin1> IDENTIFIER CONSTANT_CHAR CONSTANT CONSTANT_STRING
%token<strin1> COMPARATOR 
%type<string_ptr> ifconditional whileconditional
%type<code_ptr> declaration_arg functionargs
%type<code_ptr> assignment returnstatement declaration 
%type<rvalue_ptr> expr boolean functioncall argument
%type<registert> CONSTANT_EXPR
%type<node_ptr> conditional conditional1 conditional2 conditional3
%type<arguments_info> arguments;

%%

//---GLOBAL LEVEL PARSING---
program: global_lines
;

global_lines: global_lines function_declaration ';'
| global_lines function_definition
| global_lines global_declaration
| {}
;

function_declaration: INT IDENTIFIER '(' functionargs ')' //CHECK IF REQUIRED
| INT IDENTIFIER '(' ')'
;
function_definition: INT IDENTIFIER '(' functionargs ')' {cout << $2 << ":\n"; cout << $4 -> code ;} '{' codelines '}'						{local_variables.clear(); }
| INT IDENTIFIER '(' ')' {cout << $2 << ":\n"; } '{' codelines '}'																			{local_variables.clear(); }
;
functionargs: functionargs ',' declaration_arg {$$ = $1; $$ -> val = $$ -> val + 1; $$ -> code = $$ -> code + $3 -> code + " = param" + string(to_string($1 -> val)) + "\n"; }
| declaration_arg {$$ = $1; $$ -> val = 1;  $$ -> code = $$ -> code + " = param" + string(to_string($$ -> val)) + "\n"; }
;
declaration_arg: INT IDENTIFIER 																{local_variables.insert({$2, INTEGER_TYPE});		 $$ = new struct code_node; $$ -> code = $2;	}
| CHAR IDENTIFIER '[' ']'																		{local_variables.insert({$2, CHARACTER_ARRAY_TYPE}); $$ = new struct code_node; $$ -> code = $2;	}
| CHAR IDENTIFIER '[' CONSTANT_EXPR ']'															{local_variables.insert({$2, CHARACTER_ARRAY_TYPE}); $$ = new struct code_node; $$ -> code = $2;	}
;

global_declaration: INT IDENTIFIER {cout << "global " << $2 << "\n"; } '=' CONSTANT_EXPR ';'	{global_variables.insert({$2, INTEGER_TYPE}); cout << $2 << " = " << $5 << "\n";	}
| INT IDENTIFIER ';' 																			{global_variables.insert({$2, INTEGER_TYPE}); cout << "global " << $2 << "\n"; 		}
| CHAR IDENTIFIER '[' CONSTANT_EXPR ']' ';' 													{global_variables.insert({$2, CHARACTER_ARRAY_TYPE});cout << "global what ?\n"; 	}
;
CONSTANT_EXPR: CONSTANT 			{string& register_string = *(new string(current_register_string())); cout << register_string << " = " << $1 << "\n"; $$ = register_string.c_str();					}
| CONSTANT_EXPR '+' CONSTANT_EXPR	{string& register_string = *(new string(current_register_string())); cout << register_string << " = " << $1 << " + " << $3 << "\n"; $$ = register_string.c_str(); 	}
| CONSTANT_EXPR '-' CONSTANT_EXPR	{string& register_string = *(new string(current_register_string())); cout << register_string << " = " << $1 << " - " << $3 << "\n"; $$ = register_string.c_str(); 	}
| CONSTANT_EXPR '/' CONSTANT_EXPR	{string& register_string = *(new string(current_register_string())); cout << register_string << " = " << $1 << " / " << $3 << "\n"; $$ = register_string.c_str(); 	}
| CONSTANT_EXPR '*' CONSTANT_EXPR	{string& register_string = *(new string(current_register_string())); cout << register_string << " = " << $1 << " * " << $3 << "\n"; $$ = register_string.c_str(); 	}
| CONSTANT_EXPR EXP CONSTANT_EXPR	{string& register_string = *(new string(current_register_string())); cout << register_string << " = " << $1 << " ** " << $3 << "\n"; $$ = register_string.c_str(); 	}
| '-' CONSTANT_EXPR					{string& register_string = *(new string(current_register_string())); cout << register_string << " = -" << $2 << "\n"; $$ = register_string.c_str(); 				}
| '+' CONSTANT_EXPR					{string& register_string = *(new string(current_register_string())); cout << register_string << " = +" << $2 << "\n"; $$ = register_string.c_str(); 				}
| '(' CONSTANT_EXPR ')'				{$$ = $2; }
;

//---BOILERPLATE STRUCTURING---

codelines: codelines statement
| {}
;
statement: ifconstruct
| whileconstruct
| forconstruct
| semicolonawaitstatement ';'
;
semicolonawaitstatement: 
| assignment 		{cout << $1 -> code; }
| functioncall 		{cout << $1 -> code; } //Only this is done here as functioncall is treated as rvalue , but can also be a semicolon end statement
| print_statement	{/*Incoming*/		 }
| returnstatement	{cout << $1 -> code; }
| declaration		{cout << $1 -> code; }
;

//---CONSTRUCT HANDLING---

whileconstruct: whileconditional '{' codelines '}' {cout << "goto " << $1 -> str << "\n"; cout << $1 -> str1 << ":\n"; }
| whileconditional statement
;
whileconditional: WHILE '(' conditional ')' {
	string start_label = current_label_string();
	string true_jump = current_label_string();
	string false_jump = current_label_string(); //This is the same as end_label
	conditional_node* root = $3;
	root -> true_jump = true_jump;
	root -> false_jump = false_jump;

	traversalsettruefalse(root);
	cout << start_label << ":\n";
	codeoutput_conditionalstree(root);
	cout << true_jump << ":\n";

	$$ = new struct someString;
	$$ -> str = start_label;  
	$$ -> str1 = false_jump;
}

//Below in statements i put lots of excess statements , check it out
//also below for empty I have given like pain 
forconstruct: FOR '(' firstforconstruct ';' conditional ';' thirdforconstruct ')' '{' codelines '}'
| FOR '(' firstforconstruct ';' conditional ';' thirdforconstruct ')' statement
;
firstforconstruct: assignment
| {}
;
thirdforconstruct: assignment
| {}
;

returnstatement: RETURN boolean {$$ = new struct code_node; $$ -> code = $$ -> code = $2 -> code + "retval = " + string($2 -> registert) + "\n" + "return\n"; }
| RETURN expr					{$$ = new struct code_node; $$ -> code = $2 -> code + "retval = " + string($2 -> registert) + "\n" + "return\n"; } //NEED TO ADD conditional also ? Need to see about type conversions
| RETURN						{$$ = new struct code_node; $$ -> code = "return\n"; }
;

print_statement: PRINTF '(' CONSTANT_STRING ',' arguments ')'
| PRINTF '(' CONSTANT_STRING ')'
;

//Function calls have to be evaluated bottom up too.
functioncall: IDENTIFIER '(' ')' 			{string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = "call " + string($1) + "\n" + register_string + " = retval\n"; $$ -> registert = register_string; }
| IDENTIFIER '(' arguments ')' 				{
	string& register_string = *(new string(current_register_string())); 
	$$ = new struct rvalue; 
	$$ -> code = $3 -> code;	//Arguments initialising code, sets up register values to put into param<num>
	for (int i = 0; i < ($3 -> registerst).size(); i++) {
		$$ -> code = $$ -> code + "param" + string(to_string(i + 1)) + " = " + ($3 -> registerst)[i] + "\n";
	}
	$$ -> code = $$ -> code + "call " + string($1) + "\n" + register_string + " = retval\n"; 
	$$ -> registert = register_string; }
;
arguments: argument {$$ = new struct rvalue_list; $$ -> code = $1 -> code; ($$ -> registerst).push_back($1 -> registert); }
| arguments ',' argument {$$ = $1; $$ -> code = $$ -> code + $3 -> code; ($$ -> registerst).push_back($3 -> registert); }
;
argument: expr {$$ = $1; }
| CONSTANT_STRING {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = register_string + " = " + string($1) + "\n"; $$ -> registert = register_string; }
;

declaration: INT IDENTIFIER 	{local_variables.insert({$2, INTEGER_TYPE}); $$ = new struct code_node; $$ -> code = ""; }
| INT IDENTIFIER '=' expr		{local_variables.insert({$2, INTEGER_TYPE}); $$ = new struct code_node; $$ -> code = $4 -> code + $2 + " = " + $4 -> registert + "\n"; }
| INT IDENTIFIER '=' boolean 	{local_variables.insert({$2, INTEGER_TYPE}); $$ = new struct code_node; $$ -> code = $4 -> code + $2 + " = " + $4 -> registert + "\n"; }
| CHAR IDENTIFIER '[' expr ']' 	{local_variables.insert({$2, CHARACTER_ARRAY_TYPE}); } //May not be tested, not wrong to support tho
;

assignment: IDENTIFIER '=' expr 	{checkVariableDefined($1); $$ = new struct code_node; $$ -> code = $3 -> code + $1 + " = " + $3 -> registert + "\n"; }
| IDENTIFIER '=' boolean 			{checkVariableDefined($1); $$ = new struct code_node; $$ -> code = $3 -> code + $1 + " = " + $3 -> registert + "\n"; }
| IDENTIFIER '[' expr ']' '=' expr 	{checkVariableDefined($1); $$ = new struct code_node; $$ -> code = $3 -> code + $6 -> code + $1 + '[' + ($3 -> registert) + "] = " + $6 -> registert + "\n"; }
;

boolean: conditional {
	string true_jump = current_label_string();
	string false_jump = current_label_string();
	string end_jump = current_label_string();
	string outputrvalue_register = current_register_string();
	conditional_node* root = $1;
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

	$$ = new struct rvalue;
	$$ -> code = code;
	$$ -> registert = outputrvalue_register;
}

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

initialif: ifconditional statement  //Ignore this for now
| ifconditional '{' codelines '}' {
	//The code for the ifconditional printed before the endlabel
	cout << $1 -> str << ":\n"; //endlabel - after codelines code
}
;
ifconditional: IF '(' conditional ')' {
	string true_jump = current_label_string();	//Essentially the label to the code body of the if statement
	string false_jump = current_label_string(); //Essentially end label of if statement
	struct conditional_node* root = $3;			//The dfs node sets stuff below
	root -> true_jump = true_jump;
	root -> false_jump = false_jump;
	//First traversal to set true_jump , false_jump for all nodes
	traversalsettruefalse(root);
	//Second traversal to write the codes
	codeoutput_conditionalstree(root);
	//output the true_label (i.e the code body label of the if statement)
	cout << true_jump << ":\n";
	//Saving the false / end label to print after body
	$$ = new struct someString;
	$$ -> str = false_jump;
};
elseconstruct: ELSE '{' codelines '}'
| ELSE statement
;

//Have encoded precedence by using grammar hierachy
conditional: conditional3 {$$ = $1; };
conditional3: conditional3 BOOL_OR conditional2 {
	$$ = new struct conditional_node;
	$$ -> start_label = current_label_string();
	$$ -> conditional_node_type = OR_OPERATION;
	$$ -> left = $1;
	$$ -> right = $3;
}
| conditional2 {$$ = $1; };
conditional2: conditional2 BOOL_AND conditional1 {
	$$ = new struct conditional_node;
	$$ -> start_label = current_label_string();
	$$ -> conditional_node_type = AND_OPERATION;
	$$ -> left = $1;
	$$ -> right = $3;
}
| conditional1 {$$ = $1; };
conditional1: expr COMPARATOR expr {
	$$ = new struct conditional_node; 
	$$ -> start_label = current_label_string(); 
	$$ -> conditional_node_type = LEAF; 
	$$ -> registert = current_register_string();
	$$ -> precode = $$ -> start_label + ":\n" + $1 -> code + $3 -> code + $$ -> registert + " = " + $1 -> registert + " " + $2 + " " + $3 -> registert + "\n";
	$$ -> left = $$ -> right = nullptr;
}
| NOT conditional1 {
	$$ = new struct conditional_node;
	$$ -> start_label = current_label_string();
	$$ -> conditional_node_type = NOT_OPERATION;
	$$ -> left = $2;
	$$ -> right = nullptr;
}
| '(' conditional3 ')' {$$ = $2; }
;

//check the below expr logic.
// As parsing is done Bottom-Up we can produce code on the fly
//expr equal to rvalue of int
expr: CONSTANT {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = register_string + " = " + $1 + "\n"; $$ -> registert = register_string.c_str(); }
| IDENTIFIER {checkVariableDefined($1); string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = register_string + " = " + $1 + "\n"; $$ -> registert = register_string.c_str(); }
//| IDENTIFIER '[' expr ']' {string register_string = current_register_string (); cout << register_string << " = " << $1; $$ = register_string.c_str(); }
| '-' expr {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = ($2 -> code) + register_string + " = -" + ($2 -> registert) + "\n"; $$ -> registert = register_string.c_str(); }
| '+' expr {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = ($2 -> code) + register_string + " = +" + ($2 -> registert) + "\n"; $$ -> registert = register_string.c_str(); }
| functioncall {$$ = $1; }
| '(' expr ')' {$$ = $2; }
| expr '*' expr {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = ($1 -> code) + ($3 -> code) + register_string + " = " + ($1 -> registert) + " * " + ($3 -> registert) + "\n"; $$ -> registert = register_string.c_str(); }
| expr '/' expr {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = ($1 -> code) + ($3 -> code) + register_string + " = " + ($1 -> registert) + " / " + ($3 -> registert) + "\n"; $$ -> registert = register_string.c_str(); }
| expr '-' expr {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = ($1 -> code) + ($3 -> code) + register_string + " = " + ($1 -> registert) + " - " + ($3 -> registert) + "\n"; $$ -> registert = register_string.c_str(); }
| expr '+' expr {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = ($1 -> code) + ($3 -> code) + register_string + " = " + ($1 -> registert) + " + " + ($3 -> registert) + "\n"; $$ -> registert = register_string.c_str(); }
| expr EXP expr {string& register_string = *(new string(current_register_string())); $$ = new struct rvalue; $$ -> code = ($1 -> code) + ($3 -> code) + register_string + " = " + ($1 -> registert) + " ** " + ($3 -> registert) + "\n"; $$ -> registert = register_string.c_str(); }
;

%%

void yyerror(const char *s) {
    fprintf(stderr, "%s\n", s);
	exit(1);
}

int main(void) {
    yyparse();
	
    return 0;
}
