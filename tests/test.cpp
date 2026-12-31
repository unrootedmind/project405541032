#include <cassert>
#include <cmath>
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

    array<double, 3> validArray = {100.0, 200.0, 300.0};
    array<double, 3> zeroArray = {100.0, 0.0, 200.0};
    array<double, 3> negativeArray = {100.0, -50.0, 200.0};
    array<double, 3> outOfRangeArray = {0.0001, 100.0, 200.0};

    assert(areValidResistors(validArray) == true);
    assert(areValidResistors(zeroArray) == false);
    assert(areValidResistors(negativeArray) == false);
    assert(areValidResistors(outOfRangeArray) == false);

    double reqSeries = calculateSeriesResistance(validArray);
    double iSeries = calculateCurrent(12.0, reqSeries);
    double pSeries = calculatePower(12.0, iSeries);
    assert(isNearlyEqual(reqSeries, 600.0) == true);
    assert(isNearlyEqual(iSeries, 0.02) == true);
    assert(isNearlyEqual(pSeries, 0.24) == true);

    array<double, 3> equalParallel = {300.0, 300.0, 300.0};
    double reqEqual = calculateParallelResistance(equalParallel);
    double iEqual = calculateCurrent(12.0, reqEqual);
    double pEqual = calculatePower(12.0, iEqual);
    assert(isNearlyEqual(reqEqual, 100.0) == true);
    assert(isNearlyEqual(iEqual, 0.12) == true);
    assert(isNearlyEqual(pEqual, 1.44) == true);

    double reqParallel = calculateParallelResistance(validArray);
    double iParallel = calculateCurrent(12.0, reqParallel);
    double pParallel = calculatePower(12.0, iParallel);
    assert(isNearlyEqual(reqParallel, 600.0 / 11.0) == true);
    assert(isNearlyEqual(iParallel, 0.22) == true);
    assert(isNearlyEqual(pParallel, 2.64) == true);

    double iZeroVolt = calculateCurrent(0.0, reqSeries);
    double pZeroVolt = calculatePower(0.0, iZeroVolt);
    assert(isNearlyEqual(iZeroVolt, 0.0) == true);
    assert(isNearlyEqual(pZeroVolt, 0.0) == true);

    cout << "all v0.3 unit tests passed successfully!\n";
    return 0;
}