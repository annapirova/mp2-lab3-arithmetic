#include <stack.h>
#include <arithmetic.h>
#include <some_functions.h>
#include <cctype>
#include <cmath>
#include <iostream>

using namespace std;



TArithmeticExpression::TArithmeticExpression(string infx) {
	infix = infx;

	priority = {{"(", 0}, {"+", 1}, {"-", 1}, {"*", 2}, {"/", 2}, {"%", 2}, {"^", 3},
	 			{"sin", 4}, {"cos", 4}, {"exp", 4}, {"sqrt", 4}};

	Parse();

	vector<string> errors = GetSyntaxErrors();

	if (errors.size() != 0) {
		string error_text = "SYNTAX ERRORS: \n";

		for (string e: errors) {
			error_text = error_text + e + "\n";
		}

		throw error_text;
	}

	ToPostfix();
}




void TArithmeticExpression::Parse() {
	size_t i = 0;

	while (i < infix.size()) {
		if (infix[i] == ' ') {
			i++;
			continue;
		}

		else if (infix[i] == '(') {
			Lexeme l("(", OPENING_BRACKET);
			lexemes.push_back(l);
			i++;
			continue;
		}

		else if (infix[i] == ')') {
			Lexeme l(")", CLOSING_BRACKET);
			lexemes.push_back(l);
			i++;
			continue;
		}

		else if ((infix[i] == '+') || (infix[i] == '-') || (infix[i] == '*') || 
				(infix[i] == '/') || (infix[i] == '%') || (infix[i] == '^')) {
			Lexeme l(string(1, infix[i]), OPERATION);
			lexemes.push_back(l);
			i++;
			continue;
		}

		else if (isdigit(infix[i])) {
			string number;

			while ((i < infix.size()) && (isdigit(infix[i]) || (infix[i] == '.'))) {
				number += infix[i];
				i++;
			}

			Lexeme l(number, NUMBER);
			lexemes.push_back(l);
			continue;
		}

		else if (isalpha(infix[i]) || (infix[i] == '_')) {
			string var;

			while ((i < infix.size()) && (isdigit(infix[i]) || isalpha(infix[i]) || (infix[i] == '_'))) {
				var += infix[i];
				i++;
			}

			if ((var == "cos") || (var == "sin") || (var == "exp") || (var == "sqrt")) {
				Lexeme l(var, FUNCTION);
				lexemes.push_back(l);
				continue;
			}

			else if ((var == "Pi") || (var == "e")) {
				Lexeme l(var, CONSTANT);
				lexemes.push_back(l);
				continue;
			}

			Lexeme l(var, VARIABLE);
			lexemes.push_back(l);
			continue;
		}

		i++;
	}

	//for (int i = 0; i < lexemes.size(); i++)
	//	cout << lexemes[i].token << '\t' << to_string(lexemes[i].type) << '\n';
	//cout << "\n\n";
}




void TArithmeticExpression::ToPostfix() {
	TDynamicStack<Lexeme> stack;

	for (Lexeme l: lexemes) {
		if (l.type == OPENING_BRACKET) {
			stack.Push(l);
		}

		else if (l.type == CLOSING_BRACKET) {
			while ((!stack.IsEmpty()) && (stack.At().type != OPENING_BRACKET)) {
				postfix.push_back(stack.At());
				stack.Pop();
			}

			stack.Pop();
		}

		else if ((l.type == OPERATION) || (l.type == FUNCTION)) {  // расширил алгоритм перевода в постфиксную форму для синуса, косинуса, ...
			while ((!stack.IsEmpty()) && (priority.at(l.token) <= priority.at(stack.At().token))) {
				postfix.push_back(stack.At());
				stack.Pop();
			}

			stack.Push(l);
		}

		else if ((l.type == NUMBER) || (l.type == VARIABLE) || (l.type == CONSTANT)) {  
			postfix.push_back(l);
		}
	}

	while (!stack.IsEmpty()) {
		postfix.push_back(stack.At());
		stack.Pop();
	}

	//for (int i = 0; i < postfix.size(); i++)
	//	cout << postfix[i].token << '\t';
	//cout << "\n\n";
}

	


double TArithmeticExpression::Calculate(const map<string, double>& values) {
	TDynamicStack<double> stack;

	for (Lexeme l: postfix) {
		if (l.type == OPERATION) {
			double lvalue = 0.0, rvalue, result;  
			// сделал левый операнд по умолчанию нулём для работы выражения -a (0 - a)

			rvalue = stack.At();
			stack.Pop();

			if (!stack.IsEmpty()) {
				lvalue = stack.At();
				stack.Pop();
			}

			if (l.token == "+")
				result = lvalue + rvalue;

			else if (l.token == "-")
				result = lvalue - rvalue;

			else if (l.token == "*")
				result = lvalue * rvalue;

			else if (l.token == "/")
				result = lvalue / rvalue;

			else if (l.token == "%")
				result = fmod(lvalue, rvalue);

			else if (l.token == "^")
				result = pow(lvalue, rvalue);

			stack.Push(result);
		}

		else if (l.type == FUNCTION) {
			double argument = stack.At(), result;
			stack.Pop();

			if (l.token == "sin")
				result = Taylor(argument, 30, FirstSin, JumpSin, NextSin);

			else if (l.token == "cos")
				result = Taylor(argument, 30, FirstCos, JumpCos, NextCos);

			else if (l.token == "exp")
				result = Taylor(argument, 30, FirstExp, JumpExp, NextExp);

			else if (l.token == "sqrt")
				result = sqrt(argument);

			stack.Push(result);
		}

		else if (l.type == NUMBER) {
			stack.Push(stod(l.token));
		}

		else if (l.type == VARIABLE) {
			stack.Push(values.at(l.token));
		}

		else if (l.type == CONSTANT) {
			if (l.token == "Pi")
				stack.Push(3.1415926535);

			else if (l.token == "e")
				stack.Push(2.7182818284);
		}
	}

	double final_result = stack.At();

	if (isnan(final_result)) {
        throw string("MATH ERROR: Square root of negative number");
	}
   
    if (isinf(final_result))
        throw string("MATH ERROR: Division by zero");

	return final_result;
}




string TArithmeticExpression::GetInfix() const { 
	return infix; 
}




vector<Lexeme> TArithmeticExpression::GetPostfix() const { 
	return postfix; 
}




vector<string> TArithmeticExpression::GetOperands() const {
	vector<string> op;

	for (Lexeme l: lexemes) {
		if (l.type == VARIABLE)
			op.push_back(l.token);
	}

	return op;
}




vector<string> TArithmeticExpression::GetSyntaxErrors() const {
	vector<string> errors;
	string error;

	if (lexemes.size() == 0) {
		error = "Expression is empty";
		errors.push_back(error);
		return errors;
	}

	else if (lexemes.size() == 1) {
		if ((lexemes[0].type == OPENING_BRACKET) || (lexemes[0].type == CLOSING_BRACKET)) {
			error = "Expression is a single bracket";
			errors.push_back(error);
		}

		else if (lexemes[0].type == OPERATION) {
			error = "Incorrect use of binary operation " + lexemes[0].token;
			errors.push_back(error);
		}

		else if (lexemes[0].type == FUNCTION) {
			error = "Function " + lexemes[0].token + " must have argument";	
			errors.push_back(error);
		}

		return errors;
	}


	int bracket_counter = 0; 
	bool bracket_error = false;

	for (size_t i = 0; i < lexemes.size() - 1; i++) {
		// проверка правильности расстановки скобок
		if (lexemes[i].type == OPENING_BRACKET)
			bracket_counter++;

		else if (lexemes[i].type == CLOSING_BRACKET)
			bracket_counter--;

		if (i == lexemes.size() - 2) {
			if (lexemes[i+1].type == OPENING_BRACKET)
				bracket_counter++;

			else if (lexemes[i+1].type == CLOSING_BRACKET)
				bracket_counter--;
		}

		if (!bracket_error) {
			if (bracket_counter < 0)
				bracket_error = true;
		}


		Lexeme left = lexemes[i], right = lexemes[i+1];  // проверка ошибок совместимости соседних лексем

		if ((left.type == OPENING_BRACKET) && (right.type == CLOSING_BRACKET)) {
			error = "Lexemes[" + to_string(i) + "]: Empty inner of brackets";
			errors.push_back(error);
		}

		else if ((left.type == OPERATION) && (right.type == OPERATION)) {
			error = "Lexemes[" + to_string(i) + "]: Incorrect use of binary operation";
			errors.push_back(error);
		}

		else if ((left.type == FUNCTION) && (right.type != OPENING_BRACKET)) {
			error = "Lexemes[" + to_string(i) + "]: Function must have argument";
			errors.push_back(error);
		}

		else if ((left.type == OPENING_BRACKET) && (right.type == OPERATION)) {
			if ((right.token != "+") && (right.token != "-")) {
				error = "Lexemes[" + to_string(i) + "]: Incorrect use of binary operation (where is first argument?)";
				errors.push_back(error);
			}
		}

		else if ((left.type == OPERATION) && (i == 0)) {
			if ((left.token != "+") && (left.token != "-")) {
				error = "Lexemes[" + to_string(i) + "]: Incorrect use of binary operation (where is first argument?)";
				errors.push_back(error);
			}
		}

		else if ((left.type == OPERATION) && (right.type == CLOSING_BRACKET)) {
			error = "Lexemes[" + to_string(i) + "]: Incorrect use of binary operation (where is second argument?)";
			errors.push_back(error);
		}

		else if ((right.type == OPERATION) && (i + 1 == lexemes.size() - 1)) {
			error = "Lexemes[" + to_string(i+1) + "]: Incorrect use of binary operation (where is second argument?)";
			errors.push_back(error);
		}
	}

	if (bracket_error || (bracket_counter != 0)) {
		error = "Check brackets in your expression";
		errors.push_back(error);
	}

	return errors;
}
