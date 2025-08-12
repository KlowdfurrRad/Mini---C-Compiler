a.out: a4.l a4.y
	flex a4.l
	bison -d a4.y
	g++ -w lex.yy.c a4.tab.c -o a.out

clean:
	rm -f a.out lex.yy.c y.tab.c y.tab.h tac.tab.h a4.tab.h tac.tab.c a4.tab.c
