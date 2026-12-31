#include <cassert>
#include <cmath>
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

bool isNearlyEqual(double a, double b, double eps = 1e-6) {
    if (fabs(a - b) < eps) {
        return true;
    }
    return false;
}

int main() {

    assert(isValidVoltage(0.0) == true);
    assert(isValidVoltage(12.5) == true);
    assert(isValidVoltage(1e6) == true);
    assert(isValidVoltage(-0.001) == false);
    assert(isValidVoltage(-10.0) == false);
    assert(isValidVoltage(1e6 + 1.0) == false);

    assert(isValidResistance(0.001) == true);
    assert(isValidResistance(100.0) == true);
    assert(isValidResistance(1e12) == true);
    assert(isValidResistance(0.0) == false);
    assert(isValidResistance(0.0005) == false);
    assert(isValidResistance(-50.0) == false);
    assert(isValidResistance(2e12) == false);

    double current1 = calculateCurrent(12.0, 100.0);
    double power1 = calculatePower(12.0, current1);
    assert(isNearlyEqual(current1, 0.12) == true);
    assert(isNearlyEqual(power1, 1.44) == true);

    double current2 = calculateCurrent(5.0, 250.0);
    double power2 = calculatePower(5.0, current2);
    assert(isNearlyEqual(current2, 0.02) == true);
    assert(isNearlyEqual(power2, 0.10) == true);

    double current3 = calculateCurrent(0.0, 50.0);
    double power3 = calculatePower(0.0, current3);
    assert(isNearlyEqual(current3, 0.0) == true);
    assert(isNearlyEqual(power3, 0.0) == true);

    cout << "all v0.2 unit tests passed successfully!\n";
    return 0;
}