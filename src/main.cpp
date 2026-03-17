#include <iostream>
#include <cmath>
using namespace std;

void displayArray(double arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << endl;
}

void copyArray(double source[], double dest[], int size) {
    for (int i = 0; i < size; i++) {
        dest[i] = source[i];
    }
}

void sortArray(double arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        double temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

double calculateMean(double arr[], int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum = sum + arr[i];
    }
    return sum / size;
}

double calculateMedian(double arr[], int size) {
    if (size % 2 == 1) {
        int middleIndex = size / 2;
        return arr[middleIndex];
    }
    else {
        int middle1 = size / 2 - 1;
        int middle2 = size / 2;
        return (arr[middle1] + arr[middle2]) / 2.0;
    }
}

double calculateRange(double arr[], int size) {
    return arr[size - 1] - arr[0];
}

double calculateVariance(double arr[], int size, double mean) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        double diff = arr[i] - mean;
        sum = sum + (diff * diff);
    }
    return sum / (size - 1);
}

double calculateStdDeviation(double variance) {
    return sqrt(variance);
}

void calculateMode(double arr[], int size) {
    double unique[100];
    int frequency[100];
    int filled = 0;
    
    for (int i = 0; i < size; i++) {
        bool found = false;
        for (int j = 0; j < filled; j++) {
            if (arr[i] == unique[j]) {
                frequency[j]++;
                found = true;
                break;
            }
        }
        if (!found) {
            unique[filled] = arr[i];
            frequency[filled] = 1;
            filled++;
        }
    }
    
    int maxFreq = frequency[0];
    for (int i = 1; i < filled; i++) {
        if (frequency[i] > maxFreq) {
            maxFreq = frequency[i];
        }
    }
    
    bool allSame = true;
    for (int i = 0; i < filled; i++) {
        if (frequency[i] != maxFreq) {
            allSame = false;
            break;
        }
    }
    
    cout << "Mode: ";
    if (allSame) {
        cout << "[None]" << endl;
    } else {
        bool first = true;
        for (int i = 0; i < filled; i++) {
            if (frequency[i] == maxFreq) {
                if (!first) cout << " ";
                cout << "[" << (int)unique[i] << "]";
                first = false;
            }
        }
        cout << endl;
    }
}

int main() {    
    int size;
    cout << "Enter number of data points: ";
    cin >> size;
    
    double data[100];
    
    cout << "\nEnter " << size << " numbers:\n";
    for (int i = 0; i < size; i++) {
        cout << "Value " << (i + 1) << ": ";
        cin >> data[i];
    }
    
    cout << "\n ORIGINAL DATA " << endl;
    cout << "Data: ";
    displayArray(data, size);
    
    double sortedData[100];
    copyArray(data, sortedData, size);
    sortArray(sortedData, size);
    
    cout << "\n SORTED DATA " << endl;
    cout << "Sorted: ";
    displayArray(sortedData, size);
    
    cout << "\n STATISTICS " << endl;
    
    double mean = calculateMean(sortedData, size);
    cout << "Mean: " << mean << endl;
    
    double median = calculateMedian(sortedData, size);
    cout << "Median: " << median << endl;
    
    double range = calculateRange(sortedData, size);
    cout << "Range: " << range << endl;
    
    double variance = calculateVariance(sortedData, size, mean);
    cout << "Variance: " << variance << endl;
    
    double stdDev = calculateStdDeviation(variance);
    cout << "Standard Deviation: " << stdDev << endl;
    
    cout << "\n";
    calculateMode(sortedData, size);
    
    return 0;
}
