#include <cmath>
#include <iomanip>
#include <iostream>
#include <array>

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

bool areValidResistors(const array<double, 3>& resistors) {
    for (double r : resistors) {
        if (isValidResistance(r) == false) {
            return false;
        }
    }
    return true;
}

double calculateSeriesResistance(const array<double, 3>& resistors) {
    double sum = 0.0;
    for (double r : resistors) {
        sum = sum + r;
    }
    return sum;
}

double calculateParallelResistance(const array<double, 3>& resistors) {
    double conductance = 0.0;
    for (double r : resistors) {
        conductance = conductance + (1.0 / r);
    }
    return 1.0 / conductance;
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

void runResistorArrayAnalysis() {
    char connection = ' ';
    double voltage = 0.0;
    array<double, 3> resistors{};

    cout << "Connection type (S for Series, P for Parallel): ";
    cin >> connection;

    if (cin.fail() == true) {
        if (cin.eof() == true) {
            return;
        }
        clearInvalidInput();
        cerr << "Error: Invalid connection input.\n";
        return;
    }

    if (connection != 'S' && connection != 's' && connection != 'P' && connection != 'p') {
        cerr << "Error: Invalid connection type (use S or P).\n";
        return;
    }

    cout << "Enter voltage (V): ";
    cin >> voltage;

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

    for (size_t i = 0; i < resistors.size(); i++) {
        cout << "Enter resistance " << (i + 1) << " (ohm): ";
        cin >> resistors[i];

        if (cin.fail() == true) {
            if (cin.eof() == true) {
                return;
            }
            clearInvalidInput();
            cerr << "Error: Invalid numeric input.\n";
            return;
        }
    }

    if (areValidResistors(resistors) == false) {
        cerr << "Error: Invalid resistance (all values must be between 0.001 and 1e12 ohm).\n";
        return;
    }

    double equivalentResistance = 0.0;
    if (connection == 'S' || connection == 's') {
        equivalentResistance = calculateSeriesResistance(resistors);
    } else {
        equivalentResistance = calculateParallelResistance(resistors);
    }

    double current = calculateCurrent(voltage, equivalentResistance);
    double power = calculatePower(voltage, current);

    cout << fixed << setprecision(3);
    cout << "Equivalent Resistance: " << equivalentResistance << " ohm\n";
    cout << "Total Current:         " << current << " A\n";
    cout << "Total Power:           " << power << " W\n";
}

int main() {
    cout << "ElectroLab v0.3 - DC Circuit Analyzer\n";

    while (true) {
        cout << "\n1 Single Resistor  2 Three Resistors (Series/Parallel)  0 Exit\n";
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
        } else if (option == 2) {
            runResistorArrayAnalysis();
        } else {
            cerr << "Error: Unknown option.\n";
        }
    }

    return 0;
}