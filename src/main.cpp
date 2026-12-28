#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    double voltage = 0.0;
    double resistance = 0.0;

    cout << "ElectroLab v0.1 - DC Ohm's Law Calculator\n";
    cout << "Enter voltage (V) and resistance (ohm): ";

    cin >> voltage >> resistance;

    if (cin.fail() == true) {
        cerr << "Error: Invalid numeric input.\n";
        return 1;
    }

    if (isfinite(voltage) == false || voltage < 0.0) {
        cerr << "Error: Invalid voltage (must be >= 0).\n";
        return 1;
    }

    if (isfinite(resistance) == false || resistance <= 0.0) {
        cerr << "Error: Invalid resistance (must be > 0).\n";
        return 1;
    }

    double current = voltage / resistance;
    double power = voltage * current;

    cout << fixed << setprecision(3);
    cout << "Current: " << current << " A\n";
    cout << "Power:   " << power << " W\n";

    return 0;
}