#include <iostream>
#include <vector>
#include <string>
#include <regex>
#include <cmath>
using namespace std;

// Convert a number from custom base to decimal
long long toDecimal(const string &num, int base) {
    long long result = 0;
    for (char c : num) {
        int value;
        if (isdigit(c)) value = c - '0';
        else if (isalpha(c)) value = toupper(c) - 'A' + 10;
        else value = 0;
        result = result * base + value;
    }
    return result;
}

// Lagrange interpolation to find constant term
double lagrangeConstant(const vector<pair<double, double>> &points) {
    double constant = 0.0;
    int n = points.size();
    for (int i = 0; i < n; i++) {
        double term = points[i].second;
        for (int j = 0; j < n; j++) {
            if (i != j) {
                term *= -points[j].first / (points[i].first - points[j].first);
            }
        }
        constant += term;
    }
    return constant;
}

// Extract (base, value) pairs from JSON-like text
vector<pair<int, string>> extractBaseValues(const string &input) {
    vector<pair<int, string>> result;
    regex entryRegex("\\{\\s*\"base\"\\s*:\\s*\"(\\d+)\"\\s*,\\s*\"value\"\\s*:\\s*\"([0-9a-zA-Z]+)\"\\s*\\}");
    auto begin = sregex_iterator(input.begin(), input.end(), entryRegex);
    auto end = sregex_iterator();

    for (auto it = begin; it != end; ++it) {
        int base = stoi((*it)[1]);
        string value = (*it)[2];
        result.push_back({base, value});
    }
    return result;
}

int main() {
    // --- Test Case 1 JSON ---
    string json1 = R"({
        "keys": { "n": 4, "k": 3 },
        "1": { "base": "10", "value": "4" },
        "2": { "base": "2", "value": "111" },
        "3": { "base": "10", "value": "12" },
        "6": { "base": "4", "value": "213" }
    })";

    // --- Test Case 2 JSON ---
    string json2 = R"({
        "keys": { "n": 10, "k": 7 },
        "1": { "base": "6", "value": "13444211440455345511" },
        "2": { "base": "15", "value": "aed7015a346d635" },
        "3": { "base": "15", "value": "6aeeb69631c227c" },
        "4": { "base": "16", "value": "e1b5e05623d881f" },
        "5": { "base": "8", "value": "316034514573652620673" },
        "6": { "base": "3", "value": "2122212201122002221120200210011020220200" },
        "7": { "base": "3", "value": "20120221122211000100210021102001201112121" },
        "8": { "base": "6", "value": "20220554335330240002224253" },
        "9": { "base": "12", "value": "45153788322a1255483" },
        "10": { "base": "7", "value": "1101613130313526312514143" }
    })";

    vector<string> testCases = {json1, json2};

    for (int t = 0; t < testCases.size(); t++) {
        cout << "\n--- Solving Test Case " << t + 1 << " ---\n";
        auto baseValues = extractBaseValues(testCases[t]);

        vector<pair<double, double>> points;
        for (int i = 0; i < baseValues.size(); i++) {
            long long val = toDecimal(baseValues[i].second, baseValues[i].first);
            points.push_back({(double)(i + 1), (double)val});
        }

        double constantTerm = lagrangeConstant(points);
        cout << "Constant term of polynomial: " << (long long)round(constantTerm) << "\n";
    }

    return 0;
}
