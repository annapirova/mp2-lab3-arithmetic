// взял из лабораторной, написанной на 1 курсе
#include <stdlib.h>
#include <math.h>


double FirstSin(double x) {
	return x;
}

int JumpSin(){  // шаг в цикле
	return 2;
}

double NextSin(double x, int i) {
	return -x*x/((i-1)*i);
}


double FirstCos(double x) {
	return 1;
}

int JumpCos(){
	return 2;
}

double NextCos(double x, int i) {
	i--;
	return -x*x/((i-1)*i);
}


double FirstExp(double x) {
	return 1;
}

int JumpExp(){
	return 1;
}

double NextExp(double x, int i) {
	i--;
	return x/i;
}


typedef double (First)(double);
typedef int (Jump)();
typedef double (Next)(double, int);


double Taylor(double x, int N, First f, Jump h, Next g) {
	double prev, next, summ;
	int i, jump;

	prev = f(x); summ = 0.0;

	jump = h();

	for (i=1; i<N; i+=jump){
		if (i == 1)
			summ += prev;

		else {
			next = prev*g(x, i);
			summ += next;
			prev = next;
		}
	}

	return summ;
}
