// реализация пользовательского приложения

#include "arithmetic.h"
#include "stack.h"

int main() {

    std::string formula;
    cout << "Enter formyla: ";
    cin >> formula;
    // Создаём объект для преобразования в постфиксную запись
    TArithmeticExpression converter(formula);
    vector<Lexem> tokens = converter.GetInfix();

    // Отладочная информация о токенах
    std::cout << "Tokens generated: " << std::endl;
    for (const auto& token : tokens) {
        std::cout << "Token: " << token.value << ", Type: ";

        // Определяем тип токена
        switch (token.type) {
        case NUMBER:
            std::cout << "NUMBER";
            break;
        case FUNCTION:
            std::cout << "FUNCTION";
            break;
        case VARIABLE:
            std::cout << "VARIABLE";
            break;
        case OPERATOR:
            std::cout << "OPERATOR";
            break;
        case LEFT_PAREN:
            std::cout << "LEFT_PAREN";
            break;
        case RIGHT_PAREN:
            std::cout << "RIGHT_PAREN";
            break;
        case UNARY_MINUS:
            std::cout << "UNARY_MIN";
            break;
        default:
            std::cout << "UNKNOWN";
            break;
        }
        std::cout << std::endl;
    } // for token in tokens
    try {
        // Устанавливаем переменные в PostfixConverter
        converter.setVariables();

        // Печатаем результат
        std::cout << "Postfix notation: ";
        converter.printPostfix(std::cout);

        // Вычисляем результат
        double result = converter.evaluate();
        std::cout << "Result: " << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
};
