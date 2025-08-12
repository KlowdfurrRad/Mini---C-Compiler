%{
	#include<bits/stdc++.h>
	using namespace std;
	void yyerror(const char *);
	int yylex(void);

//----CLASSES----------------
enum linetype{ASSIGNMENT, REDUNDANT, PRINTSTATEMENT, UNCONDITIONALJUMP, CONDITIONALJUMP, LABEL};

struct classline{
	int lineno;
	string label;
	linetype ltype;		//Can be set to redundant, otherwise not changed
	set<string> DEF;	//Only created at start
	set<string> USE;	//Only created at start
	set<string> IN;		//Reset in every loop
	set<string> OUT;	//Reset in every loop - at end this is the live variables of a line

	set<struct classline*> predecessors; //Set just after predecessors are set
	set<struct classline*> successors;	 //Set just after all lines are created
};

//-------GLOBAL VARIABLES----------------
extern FILE *yyin;
map<int, struct classline*> num_to_line;
map<string, struct classline*> label_line;
int totallines = 0;

//-------FUNCTION DEFINITIONS------------

//---helpers---
set<string> unionsets(set<string> one, set<string> two){
	for(auto x : two)one.insert(x);
	return one;
}

set<string> diffsets(set<string> one, set<string> two){
	for(auto x : two){
		if(one.find(x) != one.end()){
			one.erase(one.find(x));
		}
	}
	return one;
}
//---end helpers---

void setLabelToLine(){
	for(auto pare : num_to_line){
		if(pare.second -> ltype == LABEL){
			label_line.insert(make_pair(pare.second -> label, pare.second));
		}
	}
}

void setSuccessors(){
	for(auto pare : num_to_line){
		if(pare.second -> ltype != UNCONDITIONALJUMP && pare.first != totallines){
			(pare.second -> successors).insert(num_to_line[pare.first + 1]);
		}
		if(pare.second -> ltype == CONDITIONALJUMP || pare.second -> ltype == UNCONDITIONALJUMP){
			(pare.second -> successors).insert(label_line[pare.second -> label]);
		}
	}
}

void setPredessors(){
	for(auto pare : num_to_line){
		for(auto succptr : pare.second -> successors){
			(succptr -> predecessors).insert(pare.second);
		}
	}
}

void setInOut(){
	int changed = 1;
	while(changed > 0){
		changed = 0;
		for(auto pare : num_to_line){
			if(pare.second -> ltype == REDUNDANT)continue;
			struct classline* lineptr = pare.second;
			set<string> newout;
			for(auto succptr : lineptr -> successors){
				newout = unionsets(newout, succptr -> IN);
			}
			if(newout != lineptr -> OUT) {
				changed++;
				lineptr -> OUT = newout;
			}

			set<string> newin;
			newin = diffsets(lineptr -> OUT, lineptr -> DEF);
			newin = unionsets(newin, lineptr -> USE);
			if(newin != lineptr -> IN) {
				changed++;
				lineptr -> IN = newin;
			}
		}
	}
}

void removeOneLine(struct classline* lineptr){ //Note that this can only be an assigment
	lineptr -> ltype = REDUNDANT;
	for(auto predptr : lineptr -> predecessors){
		for(auto succptr : lineptr -> successors){
			(predptr -> successors).insert(succptr);
		}
	}
}

bool removeRedundantAndResetOnce(){
	bool removed = false;
	for(auto pare : num_to_line){
		if(pare.second -> ltype == ASSIGNMENT){
			struct classline* lineptr = pare.second;
			string definedvar = *((lineptr-> DEF).begin());
			if((lineptr -> OUT).find(definedvar) == (lineptr -> OUT).end()){
				removeOneLine(lineptr);
				removed = true;
			}
		}
	}
	for(auto pare : num_to_line){
		struct classline* lineptr = pare.second;
		(lineptr -> IN).clear();
		(lineptr -> OUT).clear();
	}
	return removed;
}

void removeRedundant(){
	bool changed = true;
	while(changed){
		setInOut();
		changed = removeRedundantAndResetOnce();
	}
	setInOut();
}

//---printing helpers---
void printAdj(){
	cout << "Successors:" << endl;
	for(auto pare : num_to_line){
		cout << pare.first << "->" ;
		for(auto succptr : pare.second -> successors){
			cout << succptr -> lineno << ", ";
		}
		cout << endl;
	}
	cout << "Predecessors:" << endl;
	for(auto pare : num_to_line){
		cout << pare.first << "->" ;
		for(auto predptr : pare.second -> predecessors){
			cout << predptr -> lineno << ", ";
		}
		cout << endl;
	}
}

void printInOut(){
	for(auto pare : num_to_line){
		cout << pare.first << " IN: ";
		for(auto str : pare.second -> IN)cout << str << ", ";
		cout << endl;
		cout << pare.first << " OUT: ";
		for(auto str : pare.second -> OUT)cout << str << ", ";
		cout << endl;
	}
}
//---end printing helpers---

%}

%union{
	const char* str;
	struct classline* ptr;
}

%token COMPARATOR IF GOTO PRINT
%token<str> IDENTIFIER LINENUMBER INT
%type<ptr> statement assignment conditionaljump unconditionaljump label printstatement

%%
//------Program Parsing------

program: lines { /*Do the computation here*/
	setLabelToLine();
	setSuccessors();
	setPredessors();
	//removeRedundant();
	setInOut();
	//printInOut();
}
queries;

lines: lines line {}| {};
line: statement															{totallines++; int lineno = totallines; $1 -> lineno = lineno; num_to_line.insert(make_pair(lineno, $1)); };
statement: assignment													{$$ = $1; }
| conditionaljump 														{$$ = $1; }		
| unconditionaljump														{$$ = $1; }
| label																	{$$ = $1; }
| printstatement														{$$ = $1; }
;
assignment: IDENTIFIER '=' IDENTIFIER operator IDENTIFIER 				{$$ = new struct classline; $$ -> ltype = ASSIGNMENT; ($$ -> USE).insert($3); ($$ -> USE).insert($5); ($$ -> DEF).insert($1);	}
| IDENTIFIER '=' IDENTIFIER operator INT								{$$ = new struct classline; $$ -> ltype = ASSIGNMENT; ($$ -> USE).insert($3); ($$ -> DEF).insert($1);							}
| IDENTIFIER '=' INT operator IDENTIFIER								{$$ = new struct classline; $$ -> ltype = ASSIGNMENT; ($$ -> USE).insert($5); ($$ -> DEF).insert($1);							}
| IDENTIFIER '=' INT operator INT										{$$ = new struct classline; $$ -> ltype = ASSIGNMENT; ($$ -> DEF).insert($1);													}
| IDENTIFIER '=' IDENTIFIER												{$$ = new struct classline; $$ -> ltype = ASSIGNMENT; ($$ -> USE).insert($3); ($$ -> DEF).insert($1);							}
| IDENTIFIER '=' INT													{$$ = new struct classline; $$ -> ltype = ASSIGNMENT; ($$ -> DEF).insert($1);													}
| IDENTIFIER '=' unaryoperator IDENTIFIER								{$$ = new struct classline; $$ -> ltype = ASSIGNMENT; ($$ -> USE).insert($4); ($$ -> DEF).insert($1);							}
;
conditionaljump: IF IDENTIFIER COMPARATOR IDENTIFIER GOTO IDENTIFIER	{$$ = new struct classline; $$ -> ltype = CONDITIONALJUMP; ($$ -> USE).insert($2); ($$ -> USE).insert($4); $$ -> label = $6; 	};
unconditionaljump: GOTO IDENTIFIER 									 	{$$ = new struct classline; $$ -> ltype = UNCONDITIONALJUMP; $$ -> label = $2; };
label: IDENTIFIER ':' 												 	{$$ = new struct classline; $$ -> ltype = LABEL; $$ -> label = $1; };
printstatement: PRINT IDENTIFIER										{$$ = new struct classline; $$ -> ltype = PRINTSTATEMENT; ($$ -> USE).insert($2); };

//------Query Parsing------

queries: queries query | {};
query: INT{
	int lineno = stoi($1);
	if(num_to_line[lineno] -> ltype == REDUNDANT){
		cout << "Line removed in optimized TAC" << endl;
	}else{
		for(auto livevar : num_to_line[lineno] -> OUT){
			cout << livevar << " ";
		}
		cout << endl;
	}
};

operator: '+' | '-' | '*' | '/';
unaryoperator: '-' | '!';

%%

void yyerror(const char *s) {
    fprintf(stderr, "%s\n", s);
	exit(1);
}

/* int main(void) {
    yyparse();
	
    return 0;
} */

int main(int argc, char* argv[]){
    yyin = fopen(argv[1], "r");
    yyparse();
    fclose(yyin);

	string out_filename;
	string path = argv[1];
	size_t pos = path.find_last_of("/\\");
    out_filename = path.substr(pos + 1);
	
	ofstream ofile;
	ofile.open(out_filename, ios::out);

    FILE* queries = fopen(argv[2], "r");
    int num;
    while (fscanf(queries, "%d", &num) != EOF) {
        int lineno = num;
	    if(num_to_line[lineno] -> ltype == REDUNDANT){
		    ofile << "Line removed in optimized TAC" << endl;
	    }else if ( num_to_line.empty() ) {
			ofile << " " << endl;
		} else {
		    for(auto livevar : num_to_line[lineno] -> OUT){
			    ofile << livevar << " ";
		    }
		    ofile << endl;
	    }
    }

	ofile.close();
	return 0;
}
