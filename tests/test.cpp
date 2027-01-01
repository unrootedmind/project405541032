#include <cassert>
#include <cmath>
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

bool isClose(double a, double b) {
    return abs(a - b) < 1e-6;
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

    assert(isValidResistorCount(1) == true);
    assert(isValidResistorCount(500) == true);
    assert(isValidResistorCount(1000) == true);
    assert(isValidResistorCount(0) == false);
    assert(isValidResistorCount(-3) == false);
    assert(isValidResistorCount(1001) == false);

    double current1 = calculateCurrent(12.0, 100.0);
    double power1 = calculatePower(12.0, current1);
    assert(isClose(current1, 0.12));
    assert(isClose(power1, 1.44));

    double current2 = calculateCurrent(5.0, 250.0);
    double power2 = calculatePower(5.0, current2);
    assert(isClose(current2, 0.02));
    assert(isClose(power2, 0.10));

    double current3 = calculateCurrent(0.0, 50.0);
    double power3 = calculatePower(0.0, current3);
    assert(isClose(current3, 0.0));
    assert(isClose(power3, 0.0));

    vector<double> emptyCircuit;
    vector<double> zeroVector = {100.0, 0.0, 200.0};
    vector<double> negativeVector = {100.0, -50.0, 200.0};
    vector<double> outOfRangeVector = {0.0001, 100.0, 200.0};
    vector<double> singleVector = {100.0};
    vector<double> twoResistors = {100.0, 200.0};
    vector<double> threeResistors = {100.0, 200.0, 300.0};
    vector<double> fiveResistors = {10.0, 20.0, 30.0, 40.0, 50.0};

    assert(areValidResistors(emptyCircuit) == false);
    assert(areValidResistors(zeroVector) == false);
    assert(areValidResistors(negativeVector) == false);
    assert(areValidResistors(outOfRangeVector) == false);
    assert(areValidResistors(singleVector) == true);
    assert(areValidResistors(twoResistors) == true);
    assert(areValidResistors(threeResistors) == true);
    assert(areValidResistors(fiveResistors) == true);

    assert(isClose(calculateSeriesResistance(singleVector), 100.0));
    assert(isClose(calculateParallelResistance(singleVector), 100.0));

    double reqTwoSeries = calculateSeriesResistance(twoResistors);
    double iTwoSeries = calculateCurrent(12.0, reqTwoSeries);
    double pTwoSeries = calculatePower(12.0, iTwoSeries);
    assert(isClose(reqTwoSeries, 300.0));
    assert(isClose(iTwoSeries, 0.04));
    assert(isClose(pTwoSeries, 0.48));

    double reqTwoParallel = calculateParallelResistance(twoResistors);
    double iTwoParallel = calculateCurrent(12.0, reqTwoParallel);
    double pTwoParallel = calculatePower(12.0, iTwoParallel);
    assert(isClose(reqTwoParallel, 200.0 / 3.0));
    assert(isClose(iTwoParallel, 0.18));
    assert(isClose(pTwoParallel, 2.16));

    double reqThreeSeries = calculateSeriesResistance(threeResistors);
    double iThreeSeries = calculateCurrent(12.0, reqThreeSeries);
    double pThreeSeries = calculatePower(12.0, iThreeSeries);
    assert(isClose(reqThreeSeries, 600.0));
    assert(isClose(iThreeSeries, 0.02));
    assert(isClose(pThreeSeries, 0.24));

    vector<double> equalParallel = {300.0, 300.0, 300.0};
    double reqEqual = calculateParallelResistance(equalParallel);
    double iEqual = calculateCurrent(12.0, reqEqual);
    double pEqual = calculatePower(12.0, iEqual);
    assert(isClose(reqEqual, 100.0));
    assert(isClose(iEqual, 0.12));
    assert(isClose(pEqual, 1.44));

    double reqFiveSeries = calculateSeriesResistance(fiveResistors);
    assert(isClose(reqFiveSeries, 150.0));

    double iZeroVolt = calculateCurrent(0.0, calculateSeriesResistance(singleVector));
    double pZeroVolt = calculatePower(0.0, iZeroVolt);
    assert(isClose(iZeroVolt, 0.0));
    assert(isClose(pZeroVolt, 0.0));

    cout << "all v0.4 unit tests passed successfully!\n";
    return 0;
}