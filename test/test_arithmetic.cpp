#include <gtest.h>
#include <arithmetic.h>
#include <algorithm>


TEST(TArithmeticExpression, can_create_correct_expression) {
    ASSERT_NO_THROW(TArithmeticExpression expr("(a + b)/(2*sin(Pi/4))"));
}


TEST(TArithmeticExpression, can_throw_syntax_errors) {
    EXPECT_THROW(TArithmeticExpression expr1(""), string);
    EXPECT_THROW(TArithmeticExpression expr2("(var_1 + (Pi - 34)"), string);  // забыта скобка
    EXPECT_THROW(TArithmeticExpression expr3("(_myvar_ + (Pi - 34)))"), string);  // лишняя скобка
    EXPECT_THROW(TArithmeticExpression expr4("(e-1+a+"), string);  // забыт операнд
    EXPECT_THROW(TArithmeticExpression expr5("a+"), string);  // забыт операнд
}


TEST(TArithmeticExpression, can_throw_math_errors) {
	TArithmeticExpression expr("(a / b) + sqrt(c)");

    EXPECT_THROW(expr.Calculate({{"a", 5.0}, {"b", 0.0}, {"c", 1.0}}), string);  // деление на 0
    EXPECT_THROW(expr.Calculate({{"a", 5.0}, {"b", 2.5}, {"c", -1.0}}), string);  // корень из отрицательного числа
}


TEST(TArithmeticExpression, can_calculate_simple_expression) {
    TArithmeticExpression expr("2 + 3");
    EXPECT_EQ(5.0, expr.Calculate({}));
}


TEST(TArithmeticExpression, can_calculate_expression_with_variables) {
    TArithmeticExpression expr("a * b + c");
    map<string, double> vars = {{"a", 2.0}, {"b", 3.0}, {"c", 1.0}};
    EXPECT_EQ(7.0, expr.Calculate(vars));
}


TEST(TArithmeticExpression, can_calculate_expression_with_constants) {
    TArithmeticExpression expr("Pi + (e - 1)");
    double expected = 3.1415926535 + 2.7182818284 - 1;
    EXPECT_EQ(expected, expr.Calculate({}));
}


TEST(TArithmeticExpression, can_calculate_expression_with_functions) {
    TArithmeticExpression expr("sin(Pi/2) + cos(0)");
    EXPECT_EQ(2.0, expr.Calculate({}));
}


TEST(TArithmeticExpression, can_calculate_complex_expression) {
    TArithmeticExpression expr("(a + b) * (c - d) / 2");
    map<string, double> vars = {{"a", 5.0}, {"b", 3.0}, {"c", 10.0}, {"d", 2.0}};
    EXPECT_EQ(32.0, expr.Calculate(vars));
}


TEST(TArithmeticExpression, can_calculate_with_unary_minus) {
    TArithmeticExpression expr("-a + b");
    map<string, double> vars = {{"a", 5.0}, {"b", 3.0}};
    EXPECT_EQ(-2.0, expr.Calculate(vars));
}


TEST(TArithmeticExpression, can_calculate_power) {
    TArithmeticExpression expr("2 ^ 3");
    EXPECT_EQ(8.0, expr.Calculate({}));
}


TEST(TArithmeticExpression, can_calculate_remainder) {
    TArithmeticExpression expr("7 % 3");
    EXPECT_EQ(1.0, expr.Calculate({}));
}


TEST(TArithmeticExpression, operator_priority) {
    TArithmeticExpression expr("2 + 3 * 4");
    EXPECT_EQ(14.0, expr.Calculate({}));
}


TEST(TArithmeticExpression, brackets_priority) {
    TArithmeticExpression expr("(2 + 3) * 4");
    EXPECT_EQ(20.0, expr.Calculate({}));
}


TEST(TArithmeticExpression, can_calculate_function_in_function) {
    TArithmeticExpression expr("sin(sqrt(Pi^2))");
    EXPECT_NEAR(0.0, expr.Calculate({}), 0.0000000001);  // небольшая погрешность есть
}


TEST(TArithmeticExpression, can_get_operands_from_expression) {
    TArithmeticExpression expr("a + b * c - d");
    vector<string> operands = expr.GetOperands();
    
    EXPECT_EQ(4, operands.size());
    EXPECT_NE(find(operands.begin(), operands.end(), "a"), operands.end());
    EXPECT_NE(find(operands.begin(), operands.end(), "b"), operands.end());
    EXPECT_NE(find(operands.begin(), operands.end(), "c"), operands.end());
    EXPECT_NE(find(operands.begin(), operands.end(), "d"), operands.end());
}


TEST(TArithmeticExpression, can_get_infix_and_postfix_forms) {
    TArithmeticExpression expr("a + b * c");
    
    EXPECT_EQ("a + b * c", expr.GetInfix());
    
    vector<Lexeme> postfix = expr.GetPostfix();
    EXPECT_FALSE(postfix.empty());
}


TEST(TArithmeticExpression, can_calculate_expression_with_double) {
    TArithmeticExpression expr("2.5 * 3.2 + 1.1");
    EXPECT_EQ(9.1, expr.Calculate({}));
}
