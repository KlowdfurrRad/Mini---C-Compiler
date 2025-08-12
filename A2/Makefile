a.out: y.tab.c lex.yy.c
	g++ -w lex.yy.c y.tab.c -o a.out

y.tab.c: a2.y 
	bison -y -d a2.y

lex.yy.c: a2.l y.tab.h
	flex a2.l

clean:
	rm -f a.out lex.yy.c y.tab.c y.tab.h