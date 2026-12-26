#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <unordered_set>
#include <vector>
using namespace std;
using Clock = chrono::steady_clock;

double secondsSince(Clock::time_point start) {
    return chrono::duration<double>(Clock::now() - start).count();
}

// Search every target, then print one row of the table
template <typename Search>
void report(const char* name, const char* bigO, double build,
            const vector<int>& targets, Search search) {
    // Repeat the 1,000 searches until at least 0.5 s has passed,
    // then take the average, so very fast methods can be measured
    auto start = Clock::now();
    int found = 0, rounds = 0;
    double total = 0;
    do {
        found = 0;
        for (int t : targets)
            if (search(t)) found++;
        rounds++;
        total = secondsSince(start);
    } while (total < 0.5);
    double s = total / rounds;

    cout << left << setw(17) << name << setw(10) << bigO << right << fixed
         << setw(10) << setprecision(4) << build
         << setw(13) << setprecision(6) << s
         << setw(7) << found << "\n";
}

int main() {
    const int N = 1000000, K = 1000;
    mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(1, 10000000);

    // Step 1: generate 1,000,000 random integers
    vector<int> data(N);
    for (int& x : data) x = dist(rng);

    // Step 2: pick 1,000 values to search for
    vector<int> targets = data;              // copy the data
    shuffle(targets.begin(), targets.end(), rng);  // mix it up
    targets.resize(K);                       // keep the first 1,000

    // Preparation is timed separately from searching
    auto start = Clock::now();
    unordered_set<int> dataSet(data.begin(), data.end());
    double setBuild = secondsSince(start);

    start = Clock::now();
    vector<int> sortedData = data;
    sort(sortedData.begin(), sortedData.end());
    double sortBuild = secondsSince(start);

    // Steps 3 and 4: search and time
    cout << left << setw(17) << "Method" << setw(10) << "Big-O" << right
         << setw(10) << "Build (s)" << setw(13) << "Search (s)"
         << setw(7) << "Found" << "\n";

    report("Array (linear)", "O(n)", 0.0, targets, [&](int t) {
        return find(data.begin(), data.end(), t) != data.end();
    });
    report("unordered_set", "O(1) avg", setBuild, targets, [&](int t) {
        return dataSet.count(t) > 0;
    });
    report("Sorted + binary", "O(log n)", sortBuild, targets, [&](int t) {
        return binary_search(sortedData.begin(), sortedData.end(), t);
    });
}
