#include <lexeme.h>
#include <string>
#include <vector>
#include <map>

using namespace std;


class TArithmeticExpression {
	string infix;
	vector<Lexeme> postfix;
	vector<Lexeme> lexemes;
	map<string, int> priority;
	map<string, double> operands;
	void Parse();
	void ToPostfix();

public:
	TArithmeticExpression(string infx);
	string GetInfix() const;
	vector<Lexeme> GetPostfix() const;
	vector<string> GetOperands() const;
	vector<string> GetSyntaxErrors() const;
	double Calculate(const map<string, double>& values);
};
