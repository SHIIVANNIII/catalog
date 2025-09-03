#include<iostream>
#include<vector>
#include<string>
#include<iomanip>
#include<cmath>
#include<algorithm>
#include "json.hpp"   // nlohmann/json.hpp
using namespace std;
using json = nlohmann::json;

// Convert string in given base to decimal
long long toDecimal(const string &s, int base) {
    long long val = 0;
    for(char c : s) {
        int digit;
        if(isdigit(c)) digit = c - '0';
        else digit = 10 + (tolower(c) - 'a');  // for bases > 10
        val = val * base + digit;
    }
    return val;
}

// Lagrange interpolation at x=0
long double lagrangeConstant(const vector<pair<long long,long long>>& points, int k) {
    long double result = 0;
    for(int i=0; i<k; i++) {
        long double term = points[i].second; // y_i
        for(int j=0; j<k; j++) {
            if(i != j) {
                term *= (0.0 - points[j].first);
                term /= (points[i].first - points[j].first);
            }
        }
        result += term;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    json j;
    cin >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<pair<long long,long long>> points;

    for(int i=1; i<=n; i++) {
        string idx = to_string(i);
        if(j.contains(idx)) {
            int base = stoi(j[idx]["base"].get<string>());
            string value = j[idx]["value"];
            long long y = toDecimal(value, base);
            long long x = i;   // x is index
            points.push_back({x, y});
        }
    }

    vector<pair<long long,long long>> subset(points.begin(), points.begin()+k);

    long double c = lagrangeConstant(subset, k);
    cout << fixed << setprecision(0) << c << "\n";
    return 0;
}