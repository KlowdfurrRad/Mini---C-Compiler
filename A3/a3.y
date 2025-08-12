/*
Assumptions: My tac generation will have the comparison just before the IF statement
//-In tac The retval is used immediately after the call only (tac dependent)
//-In tac The condition checking is done immediately after the comparison only (tac dependent)
//-In tac the there is not direct assignment of characters to array element
//-All temporaries are FOURBYTETYPE only
//-	//Do note by my tac & given constraints, IDENTIFIER in the CONSTANT_STRING, CONST_CHAR assignments will be temporaries of TAC only
//-In id1[id2] = id3 rule, by the TAC format id2 and id3 can be confirmed to be temporaries in TAC 
//-In id1 = id2[id3] rule, by the TAC format id1 , id3 will be a temporary. (note this is used only when arr[0] = arr[1] type things are done)
//-In id1 = id2 OP id3 , all ids are temporaries based on the TAC gen
//-In id1 = id2 CMP id3, all ids are temporaries
*/

%{
	#include<bits/stdc++.h>
	using namespace std;
	void yyerror(const char *);
	int yylex(void);

//-------GLOBAL VARIABLES----------------
enum vartype{CHARACTER_ARRAY_TYPE, FOUR_BYTE_TYPE};

	extern char *yytext;
	extern int lineno;

	string bsscode = ".bss\n";
	string datacode = ".data\n";

	map<string, vartype> global_variables;
	map<string, pair<vartype, int>> local_variables;
	int current_local_stack_offset = 0;
	int current_const_str_int = 1;

	string latest_comparison_operator;

//----CLASSES----------------

struct code_node {
	string code;
	int val;
};


//-------FUNCTION DEFINITIONS------------

bool isparam(string str){
	if(str.length() < 6)return false;
	if(string(str.substr(0,5)) == "param"){
		string later = str.substr(5, str.length() - 5);
		for(int i = 0;i<later.length();i++){
			if(later[i] >= '9' || later[i] <= '0')return false;
		}
		return true;
	}
	return false;
}

int getparamnum(string str){
	return stoi(str.substr(5, str.length() - 5));
}

%}

%union{
	const char* str;
	struct code_node* code;
}

%token IF PRINTF RETURN GLOBAL CALL GOTO
%token<str> IDENTIFIER CONSTANT_CHAR CONSTANT CONSTANT_STRING
%token<str> COMPARATOR LABEL LABEL_DEF OPERATION
%token<str> FUNC_LABEL 
%type<code> function_codes function_code final_code_lines code_lines code_line 

%%

//---GLOBAL LEVEL PARSING---
program: final_global_lines final_code_lines {
	cout << datacode << endl << bsscode << endl; 
	cout << $2 -> code << endl;
}
;
final_global_lines: global_lines;
global_lines: global_lines global_line 
| {}
;
global_line: GLOBAL IDENTIFIER '[' CONSTANT ']' {
	bsscode.append(string($2) + ": " + ".space " + string($4) + "\n");
	global_variables.insert({string($2), CHARACTER_ARRAY_TYPE});
}
;
| GLOBAL IDENTIFIER {
	bsscode.append(string($2) + ": " + ".space 4\n");
	global_variables.insert({string($2), FOUR_BYTE_TYPE});
}
;

final_code_lines: function_codes {$$ = $1; $$ -> code = string(".text\n") + $$ -> code; };
function_codes: function_codes function_code {$$ = $1; ($$ -> code).append($2 -> code); delete $2; }
| {$$ = new struct code_node; }
;
function_code: FUNC_LABEL {current_local_stack_offset = 0; local_variables.clear(); } code_lines {
	// A new function begins
	$$ = new struct code_node;
	string func_name = string($1);
	func_name = func_name.substr(0, func_name.length() - 1);
	$$ -> code = string(".globl ") + func_name + "\n" + func_name + ":\n";
	($$ -> code).append("pushl   %ebp\nmovl    %esp, %ebp\n"); //Save the previous base pointer, set the current base pointer
	($$ -> code).append(string("subl	$") + to_string(abs(current_local_stack_offset)) + string(",	%esp\n"));
	($$ -> code).append($3 -> code);
	delete $3;
};
code_lines: code_lines code_line	{$$ = $1; ($$ -> code).append($2 -> code); delete $2; }
| 									{$$ = new struct code_node; }
;
code_line: LABEL_DEF {
	$$ = new struct code_node;
	$$ -> code = string($1) + "\n";
}
| GLOBAL IDENTIFIER '[' CONSTANT ']'
{
	//not really global.
	current_local_stack_offset = current_local_stack_offset - stoi($4);
	local_variables.insert({$2,{CHARACTER_ARRAY_TYPE, current_local_stack_offset}});
	$$ = new struct code_node;
	$$ -> code = string("subl	$") + to_string(stoi($4)) + string(", %esp\n");
}
| IDENTIFIER '[' IDENTIFIER ']' '=' IDENTIFIER {	
	//In this rule all things must be defined previously
	$$ = new struct code_node;
	string id1 = $1;
	string id2 = $3;
	string id3 = $6;
	
	int downoffset_2 = local_variables[id2].second;
	string ins1 = string("movl	") + to_string(downoffset_2) + string("(%ebp), %ecx\n");
	int downoffset_3 = local_variables[id3].second;
	string ins2 = string("movb	") + to_string(downoffset_3) + string("(%ebp), %bl\n");
	$$ -> code = ins1 + ins2;

	if (local_variables.find(id1) != local_variables.end()) {
		int downoffset = local_variables[id1].second;
		string ins3 = string("movl	") + to_string(downoffset) + string("(%ebp),	%eax\n");
		string ins4 = string("addl	%ecx,	%eax\n");
		string ins5 = string("movb	%bl,	0(%eax)\n"); 
		$$ -> code = $$ -> code + ins3 + ins4 + ins5;
	} else if (global_variables.find(id1) != global_variables.end()) {
		if (global_variables[id1] == CHARACTER_ARRAY_TYPE) {
			string ins3 = string("movl	$") + id1 + string(",	%eax\n");
			string ins4 = string("addl	%ecx,	%eax\n");
			string ins5 = string("movb	%bl,	0(%eax)\n"); 
			$$ -> code = $$ -> code + ins3 + ins4 + ins5;
		} else if (global_variables[id1] == FOUR_BYTE_TYPE) {
			string ins3 = string("movl	") + id1 + string(",	%eax\n");
			string ins4 = string("addl	%ecx,	%eax\n");
			string ins5 = string("movb	%bl,	0(%eax)\n"); 
			$$ -> code = $$ -> code + ins3 + ins4 + ins5;
		}
	}
}
| IDENTIFIER '=' IDENTIFIER '[' IDENTIFIER ']' {
	$$ = new struct code_node;
	string id1 = $1;
	string id2 = $3;
	string id3 = $5;

	int downoffset_3 = local_variables[id3].second;
	string ins1 = string("movl	") + to_string(downoffset_3) + string("(%ebp), %ecx\n");
	$$ -> code = ins1;
	if (local_variables.find(id2) != local_variables.end()) {
		int downoffset = local_variables[id2].second;
		string ins2 = string("movl	") + to_string(downoffset) + string("(%ebp),	%eax\n");
		string ins3 = string("addl	%ecx,	%eax\n");
		string ins4 = string("movb	0(%eax),	%bl\n"); 
		$$ -> code = $$ -> code + ins2 + ins3 + ins4;
	} else if (global_variables.find(id2) != global_variables.end()) {
		if (global_variables[id2] == CHARACTER_ARRAY_TYPE) {
			string ins2 = string("movl	$") + id1 + string(",	%eax\n");
			string ins3 = string("addl	%ecx,	%eax\n");
			string ins4 = string("movb	0(%eax),	%bl\n"); 
			$$ -> code = $$ -> code + ins2 + ins3 + ins4;
		} else if (global_variables[id1] == FOUR_BYTE_TYPE) {
			string ins2 = string("movl	") + id1 + string(",	%eax\n");
			string ins3 = string("addl	%ecx,	%eax\n");
			string ins4 = string("movb	0(%eax),	%bl\n"); 
			$$ -> code = $$ -> code + ins2 + ins3 + ins4;
		}
	}

	if (local_variables.find(id1) != local_variables.end()) {
		int downoffset = local_variables[id1].second;
		string ins1 = string("movl	%eax,") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins1);
	} else if (global_variables.find(id1) != global_variables.end()) {
		string ins = string("movl	%eax,") + id1 + string("\n");
		($$ -> code).append(ins);
	} else {
		current_local_stack_offset = current_local_stack_offset - 4;
		local_variables.insert({id1,{FOUR_BYTE_TYPE, current_local_stack_offset}});
		int downoffset = local_variables[id1].second;
		string ins = "subl	$4, %esp\n";
		string ins1 = string("movl	%eax, ") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins);
		($$ -> code).append(ins1);
	}

	int downoffset_1 = local_variables[id1].second;
	string ins5 = string("movb	%bl,") + to_string(downoffset_1) + string("(%ebp)\n");
	$$ -> code.append(ins5);
}
| IDENTIFIER '=' IDENTIFIER {
	//This can be of type ID = param"num" in which case we have to get data from previous stack frame and create local variable for LHS
	//It can otherwise be just data movement from one local variable to another -- If LHS is not made yet in this function create its local variable
	$$ = new struct code_node;
	string id1 = $1;
	string id2 = $3;
	if (isparam(id2)){
		int paramNum = getparamnum(id2);
		int upperoffset = 4 + paramNum * 4;
		$$ -> code = string("movl	") + to_string(upperoffset) + string("(%ebp), %eax\n");
	} else if (id2 == "retval") {
		//No need to do anything the retval is already in %eax register	
	} else if (local_variables.find(id2) != local_variables.end()) {
		int downoffset = local_variables[id2].second;
		$$ -> code = string("movl	") + to_string(downoffset) + string("(%ebp), %eax\n");
	} else if (global_variables.find(id2) != global_variables.end()){
		if (global_variables[id2] == CHARACTER_ARRAY_TYPE) {
			$$ -> code = string("movl	$") + id2 + string(", %eax\n");
		} else {
			$$ -> code = string("movl	") + id2 + string(", %eax\n");
		}
	}


	//modularise the below afaik?
	if (local_variables.find(id1) != local_variables.end()) {
		int downoffset = local_variables[id1].second;
		string ins1 = string("movl	%eax,") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins1);
	} else if (global_variables.find(id1) != global_variables.end()) {
		string ins = string("movl	%eax,") + id1 + string("\n");
		($$ -> code).append(ins);
	} else {
		current_local_stack_offset = current_local_stack_offset - 4;
		local_variables.insert({id1,{FOUR_BYTE_TYPE, current_local_stack_offset}});
		int downoffset = local_variables[id1].second;
		string ins = "subl	$4, %esp\n";
		string ins1 = string("movl	%eax, ") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins);
		($$ -> code).append(ins1);
	}

}
| IDENTIFIER '=' CONSTANT_STRING {
	// "movl " + $ $3 + " " + to_string( num ) + "(" + %ebp + ")"
	$$ = new struct code_node;
	string str_name = string("const_globl_str") + to_string(current_const_str_int++); //This is internal, cannot be used by user so no need to add in global variables
	datacode.append(str_name + ":	.asciz	" + string($3) + string("\n")); 
	$$ -> code = string("movl	$") + str_name + string(",	%eax\n");

	string id = $1;
	//Do note by my tac & given constraints, IDENTIFIER will be a new temporary only
	//This rule used only when passing const string to function
	if (local_variables.find(id) != local_variables.end()) {
		int downoffset = local_variables[id].second;
		string ins1 = string("movl	%eax,") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins1);
	} else {
		current_local_stack_offset = current_local_stack_offset - 4;
		local_variables.insert({id,{FOUR_BYTE_TYPE, current_local_stack_offset}});
		int downoffset = local_variables[id].second;
		string ins = "subl	$4, %esp\n";
		string ins1 = string("movl	%eax, ") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins);
		($$ -> code).append(ins1);
	}
}
| IDENTIFIER '=' CONSTANT_CHAR {
	$$ = new struct code_node;
	string id = $1;
	string charstr = $3;

	if (charstr == "\'\\0\'") {
		charstr = "0";
	} else if (charstr == "\'\\\\\'") {
		charstr = "92";
	} else if (charstr == "\'\\n\'") {
		charstr = "10";
	} else if (charstr == "\'\\\'\'") {
		charstr = "39";
	}
//First load this is %bl , then load it to the local variable
	$$ -> code = string("movb	$") + charstr + string(",	%bl\n");
	
	if (local_variables.find(id) != local_variables.end()) {
		int downoffset = local_variables[id].second;
		string ins1 = string("movb	%bl,") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins1);
	} else {
		current_local_stack_offset = current_local_stack_offset - 4;
		local_variables.insert({id,{FOUR_BYTE_TYPE, current_local_stack_offset}});
		int downoffset = local_variables[id].second;
		string ins = "subl	$4, %esp\n";
		string ins1 = string("movb	%bl, ") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins);
		($$ -> code).append(ins1);
	}
}
| IDENTIFIER '=' CONSTANT {
	$$ = new struct code_node;
	string id = $1;
	string conststr = $3;
	$$ -> code = string("movl	$") + conststr + string(",	%eax\n");

	if (local_variables.find(id) != local_variables.end()) {
		int downoffset = local_variables[id].second;
		string ins1 = string("movl	%eax,") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins1);
	} else if (global_variables.find(id) != global_variables.end()) {
		string ins = string("movl	%eax,") + id + string("\n");
		($$ -> code).append(ins);
	} else {
		current_local_stack_offset = current_local_stack_offset - 4;
		local_variables.insert({id,{FOUR_BYTE_TYPE, current_local_stack_offset}});
		int downoffset = local_variables[id].second;
		string ins = "subl	$4, %esp\n";
		string ins1 = string("movl	%eax, ") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins);
		($$ -> code).append(ins1);
	}
}
| IDENTIFIER '=' IDENTIFIER COMPARATOR IDENTIFIER {
	$$ = new struct code_node;
	latest_comparison_operator = string($4);

	string id2 = $3;
	string id3 = $5;

	int downoffset_2 = local_variables[id2].second;
	string ins1 = string("movl	") + to_string(downoffset_2) + string("(%ebp),	%eax\n");
	int downoffset_3 = local_variables[id3].second;
	string ins2 = string("movl	") + to_string(downoffset_3) + string("(%ebp),	%ebx\n");
	string ins3 = string("cmpl	%eax, %ebx \n");

	$$ -> code = ins1 + ins2 + ins3;
}
| IF '(' IDENTIFIER ')' GOTO LABEL {
	$$ = new struct code_node;
	if (latest_comparison_operator == "==") {
		$$ -> code = string("je	") + string($6) + string("\n");
	} else if (latest_comparison_operator == "!=" ) {
		$$ -> code = string("jne	") + string($6) + string("\n");
	} else if (latest_comparison_operator == "<") {
		$$ -> code = string("jl	") + string($6) + string("\n");
	} else if (latest_comparison_operator == ">") {
		$$ -> code = string("jg	") + string($6) + string("\n");
	} else if (latest_comparison_operator == ">=") {
		$$ -> code = string("jge	") + string($6) + string("\n");
	} else if (latest_comparison_operator == "<=") {
		$$ -> code = string("jle	") + string($6) + string("\n");
	}
}
| GOTO LABEL {
	$$ = new struct code_node;
	$$ -> code = string("jmp	") + string($2) + string("\n");
}
| CALL IDENTIFIER CONSTANT {
	$$ = new struct code_node;
	int paramsNum = stoi($3);
	for(int i = paramsNum; i >= 1; i--) {
		int downoffset = local_variables[string("param") + to_string(i)].second;
		($$ -> code).append(string("pushl	") + to_string(downoffset) + string("(%ebp)\n"));
	}	
	($$ -> code).append(string("call	") + string($2) + string("\n"));
	($$ -> code).append(string("addl	") + "$" + to_string(paramsNum * 4) + ", %esp\n");
}
| RETURN {
	$$ = new struct code_node;
	if (local_variables.find("retval") != local_variables.end()) {
		int downoffset = local_variables[string("retval")].second;
		$$ -> code = string("movl	") + to_string(downoffset) + string("(%ebp), %eax\n"); // return value to %eax register
	}
	string ins1 = "leave\n";
	string ins2 = "ret\n";

	($$ -> code).append(ins1);
	($$ -> code).append(ins2);
}
| IDENTIFIER '=' IDENTIFIER OPERATION IDENTIFIER {
	$$ = new struct code_node;
	string id1 = $1;
	string id2 = $3;
	string id3 = $5;
	string op = $4;

	int downoffset_3 = local_variables[id3].second;
	string ins1 = string("movl	") + to_string(downoffset_3) + string("(%ebp),	%ebx\n");
	int downoffset_2 = local_variables[id2].second;
	string ins2 = string("movl	") + to_string(downoffset_2) + string("(%ebp),	%eax\n");
	
	string ins3;
	if ( op == "+") {
		ins3 = string("addl	%ebx,	%eax\n");
	} else if ( op == "-" ) {
		ins3 = string("subl	%ebx,	%eax\n");
	} else if ( op == "*" ) {
		ins3 = string("imull	%ebx,	%eax\n");
	} else if ( op == "/" ) {
		ins3 = string("idiv	%ebx,	%eax\n");
	}

	if (local_variables.find(id1) != local_variables.end()) {
		int downoffset = local_variables[id1].second;
		string ins1 = string("movb	%bl,") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins1);
	} else {
		current_local_stack_offset = current_local_stack_offset - 4;
		local_variables.insert({id1,{FOUR_BYTE_TYPE, current_local_stack_offset}});
		int downoffset = local_variables[id1].second;
		string ins = "subl	$4, %esp\n";
		string ins1 = string("movb	%bl, ") + to_string(downoffset) + string("(%ebp)\n");
		($$ -> code).append(ins);
		($$ -> code).append(ins1);
	}

	int downoffset_1 = local_variables[id1].second;
	string ins4 = string("movl	%eax,	") + to_string(downoffset_1) + string("(%ebp)\n");
	$$ -> code = ins1 + ins2 + ins3 + ins4;
}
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
