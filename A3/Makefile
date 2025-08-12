a.out: a3.l a3.y
	flex a3.l
	bison -d a3.y
	g++ -w lex.yy.c a3.tab.c -o a.out


tac: tac.l tac.y
	flex tac.l
	bison -d tac.y
	g++ -w lex.yy.c tac.tab.c -o tac

clean:
	rm -f a.out lex.yy.c y.tab.c y.tab.h tac.tab.h a3.tab.h tac.tab.c a3.tab.c
