#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

bool isValidVoltage(double voltage) {
    if (isfinite(voltage) == false || voltage < 0.0 || voltage > 1e6) {
        return false;
    }
    return true;
}

bool isValidResistance(double resistance) {
    if (isfinite(resistance) == false || resistance < 0.001 || resistance > 1e12) {
        return false;
    }
    return true;
}

double calculateCurrent(double voltage, double resistance) {
    return voltage / resistance;
}

double calculatePower(double voltage, double current) {
    return voltage * current;
}

void clearInvalidInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}

void runOhmsLawCalculation() {
    double voltage = 0.0;
    double resistance = 0.0;

    cout << "Enter voltage (V) and resistance (ohm): ";
    cin >> voltage >> resistance;

    if (cin.fail() == true) {
        if (cin.eof() == true) {
            return;
        }
        clearInvalidInput();
        cerr << "Error: Invalid numeric input.\n";
        return;
    }

    if (isValidVoltage(voltage) == false) {
        cerr << "Error: Invalid voltage (must be between 0 and 1e6 V).\n";
        return;
    }

    if (isValidResistance(resistance) == false) {
        cerr << "Error: Invalid resistance (must be between 0.001 and 1e12 ohm).\n";
        return;
    }

    double current = calculateCurrent(voltage, resistance);
    double power = calculatePower(voltage, current);

    cout << fixed << setprecision(3);
    cout << "Current: " << current << " A\n";
    cout << "Power:   " << power << " W\n";
}

int main() {
    cout << "ElectroLab v0.2 - DC Circuit Analyzer\n";

    while (true) {
        cout << "\n1 Calculate Ohm's Law  0 Exit\n";
        cout << "Select an option: ";

        int option = -1;
        cin >> option;

        if (cin.fail() == true) {
            if (cin.eof() == true) {
                break;
            }
            clearInvalidInput();
            cerr << "Error: Invalid menu input.\n";
            continue;
        }

        if (option == 0) {
            cout << "Exiting ElectroLab.\n";
            break;
        } else if (option == 1) {
            runOhmsLawCalculation();
        } else {
            cerr << "Error: Unknown option.\n";
        }
    }

    return 0;
}