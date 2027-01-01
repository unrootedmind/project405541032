#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

bool isValidVoltage(double voltage) {
    if (!isfinite(voltage) || voltage < 0.0 || voltage > 1e6) {
        return false;
    }
    return true;
}

bool isValidResistance(double resistance) {
    if (!isfinite(resistance) || resistance < 0.001 || resistance > 1e12) {
        return false;
    }
    return true;
}

bool isValidResistorCount(int count) {
    if (count < 1 || count > 1000) {
        return false;
    }
    return true;
}

bool areValidResistors(const vector<double>& resistors) {
    if (resistors.empty() || resistors.size() > 1000) {
        return false;
    }
    for (double r : resistors) {
        if (!isValidResistance(r)) {
            return false;
        }
    }
    return true;
}

double calculateSeriesResistance(const vector<double>& resistors) {
    double sum = 0.0;
    for (double r : resistors) {
        sum = sum + r;
    }
    return sum;
}

double calculateParallelResistance(const vector<double>& resistors) {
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

void printMenu() {
    cout << "\n1 Single Resistor  2 Multiple Resistors (Series/Parallel)  0 Exit\n";
    cout << "Select an option: ";
}

void runOhmsLawCalculation() {
    double voltage{};
    double resistance{};

    cout << "Enter voltage (V) and resistance (ohm): ";
    cin >> voltage >> resistance;

    if (cin.fail()) {
        cerr << "Error: Invalid numeric input.\n";
        return;
    }

    if (!isValidVoltage(voltage)) {
        cerr << "Error: Invalid voltage (must be between 0 and 1e6 V).\n";
        return;
    }

    if (!isValidResistance(resistance)) {
        cerr << "Error: Invalid resistance (must be between 0.001 and 1e12 ohm).\n";
        return;
    }

    double current = calculateCurrent(voltage, resistance);
    double power = calculatePower(voltage, current);

    cout << fixed << setprecision(3);
    cout << "Current: " << current << " A\n";
    cout << "Power:   " << power << " W\n";
}

void runResistorVectorAnalysis() {
    char connection{};
    double voltage{};
    int count{};

    cout << "Connection type (S for Series, P for Parallel): ";
    cin >> connection;

    if (cin.fail()) {
        cerr << "Error: Invalid connection input.\n";
        return;
    }

    if (connection != 'S' && connection != 's' && connection != 'P' && connection != 'p') {
        cerr << "Error: Invalid connection type (use S or P).\n";
        return;
    }

    cout << "Enter voltage (V): ";
    cin >> voltage;

    if (cin.fail()) {
        cerr << "Error: Invalid numeric input.\n";
        return;
    }

    if (!isValidVoltage(voltage)) {
        cerr << "Error: Invalid voltage (must be between 0 and 1e6 V).\n";
        return;
    }

    cout << "Enter number of resistors (1-1000): ";
    cin >> count;

    if (cin.fail()) {
        cerr << "Error: Invalid numeric input.\n";
        return;
    }

    if (!isValidResistorCount(count)) {
        cerr << "Error: Invalid resistor count (must be between 1 and 1000).\n";
        return;
    }

    vector<double> resistors;
    for (int i = 0; i < count; i++) {
        double value{};
        cout << "Enter resistance " << (i + 1) << " (ohm): ";
        cin >> value;

        if (cin.fail()) {
            cerr << "Error: Invalid numeric input.\n";
            return;
        }

        resistors.push_back(value);
    }

    if (!areValidResistors(resistors)) {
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
    cout << "ElectroLab v0.4 - DC Circuit Analyzer\n";

    int option{};
    printMenu();

    while (cin >> option && option != 0) {
        switch (option) {
            case 1:
                runOhmsLawCalculation();
                break;
            case 2:
                runResistorVectorAnalysis();
                break;
            default:
                cerr << "Error: Unknown option.\n";
                break;
        }

        if (cin.fail()) {
            return 1;
        }

        printMenu();
    }

    cout << "Exiting ElectroLab.\n";
    return 0;
}