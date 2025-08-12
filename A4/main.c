#include<bits/stdc++.h>
using namespace std;
#include "a4.tab.h"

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

extern FILE *yyin;
extern map<int, struct classline*> num_to_line;
extern map<string, struct classline*> label_line;
extern int totallines;

int yyparse();			//implicitly extern

int main(int argc, char* argv[]){
    yyin = fopen(argv[1], "r");
    yyparse();
    fclose(yyin);

	string out_filename;
	string path = argv[2];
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

}