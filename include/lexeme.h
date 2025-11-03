#include <string>

#define OPENING_BRACKET 0
#define CLOSING_BRACKET 1
#define OPERATION 2
#define NUMBER 3
#define VARIABLE 4
#define FUNCTION 5
#define CONSTANT 6
// "(" - 0; ")" - 1; арифм. операция - 2; число - 3; имя переменной - 4; функция - 5; константа - 6


struct Lexeme {
	std::string token;
	unsigned char type;  


	Lexeme() = default;

	Lexeme(std::string lexeme_token, int lexeme_type) {
		token = lexeme_token;
		type = lexeme_type;
	}
};
