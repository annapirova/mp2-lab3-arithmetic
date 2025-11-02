#include <arithmetic.h>
#include <iostream>

using namespace std;


int main() {
    string text_expr = "sqrt(b^2 - 4*a*c)";
    TArithmeticExpression expr(text_expr);
    vector<string> ops;
    map<string, double> values;
    double value;

    int choice;

    do {
        cout << "Current expression: " << expr.GetInfix() << "\n\n1. Set new expression\n2. Set variables and calculate\n0. Quit\n>> ";

        cin >> choice;

        switch (choice) {
        case 0:
            break;

        case 1:
            cout << "\nNew expression: ";
            cin.ignore();
            getline(cin, text_expr);
            expr = TArithmeticExpression(text_expr);
            break;

        case 2:
            ops = expr.GetOperands();  
            values.clear();

            cout << "\n";

            for (string op: ops) {
                cout << "Enter value of " << op << ": ";
                cin >> value;
                values[op] = value;
            }

            try {
                cout << "\nResult: " << expr.Calculate(values) << "\n\n";
            }

            catch (string error_text) {
                cerr << error_text;
            }

            break;

        default:
            cout << "Wrong action!\n\n";
            break;
        }
    } 
    while (choice);

    return 0;
}
