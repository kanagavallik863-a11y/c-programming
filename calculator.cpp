#include <iostream>
using namespace std;

int main() {
    int choice;
    double a, b;
    char again;

    do {
        cout << "\n===== BASIC CALCULATOR =====\n";
        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Division\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        if (choice == 5) {
            cout << "Thank you for using the calculator!\n";
            break;
        }

        if (choice < 1 || choice > 4) {
            cout << "Invalid choice. Please select 1 to 5.\n";
            continue;
        }

        cout << "Enter first number: ";
        cin >> a;
        cout << "Enter second number: ";
        cin >> b;

        switch (choice) {
            case 1:
                cout << "Result: " << a << " + " << b << " = " << a + b << endl;
                break;
            case 2:
                cout << "Result: " << a << " - " << b << " = " << a - b << endl;
                break;
            case 3:
                cout << "Result: " << a << " * " << b << " = " << a * b << endl;
                break;
            case 4:
                if (b == 0)
                    cout << "Error: Division by zero is not allowed.\n";
                else
                    cout << "Result: " << a << " / " << b << " = " << a / b << endl;
                break;
        }

        cout << "\nDo you want to calculate again? (y/n): ";
        cin >> again;
    } while (again == 'y' || again == 'Y');

    return 0;
}
