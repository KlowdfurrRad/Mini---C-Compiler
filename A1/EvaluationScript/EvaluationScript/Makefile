a.exe: y.tab.c lex.yy.c
	g++ -w lex.yy.c y.tab.c
	@echo "Run the program as ./a.exe <input.txt"

y.tab.c: CS22B069.y 
	bison -y -d CS22B069.y

lex.yy.c: CS22B069.l y.tab.h
	flex CS22B069.l

clean:
	rm -f a.exe