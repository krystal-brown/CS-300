//============================================================================
// Name        : VectorSorting.cpp
// Author      : Krystal Brown
// Version     : 1.0
// Copyright   : Copyright © 2023 SNHU COCE
// Description : Vector Sorting Algorithms
//============================================================================

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "CSVparser.hpp"

using namespace std;

// forward declaration
double strToDouble(string str, char ch);

// Structure to hold bid information
struct Bid {
    string bidId;
    string title;
    string fund;
    double amount;

    Bid() {
        amount = 0.0;
    }
};

// Display a bid
void displayBid(Bid bid) {
    cout << bid.bidId << ": " << bid.title << " | " << bid.amount << " | "
        << bid.fund << endl;
}

// Get bid from user
Bid getBid() {
    Bid bid;

    cout << "Enter Id: ";
    cin >> ws;               // clears whitespace safely
    getline(cin, bid.bidId);

    cout << "Enter title: ";
    getline(cin, bid.title);

    cout << "Enter fund: ";
    cin >> ws;
    getline(cin, bid.fund);

    cout << "Enter amount: ";
    cin >> ws;
    string strAmount;
    getline(cin, strAmount);
    bid.amount = strToDouble(strAmount, '$');

    return bid;
}

// Load bids from CSV
vector<Bid> loadBids(string csvPath) {
    cout << "Loading CSV file " << csvPath << endl;

    vector<Bid> bids;

    try {
        csv::Parser file = csv::Parser(csvPath);

        for (size_t i = 0; i < file.rowCount(); i++) {

            // Skip malformed rows
            if (file[i].size() < 9) {
                continue;
            }

            Bid bid;
            bid.bidId = file[i][1];
            bid.title = file[i][0];
            bid.fund = file[i][8];

            string amountStr = file[i][4];
            bid.amount = strToDouble(amountStr, '$');

            bids.push_back(bid);
        }
    }
    catch (csv::Error& e) {
        cerr << e.what() << endl;
    }
    return bids;
}

// Partition function for quicksort
int partition(vector<Bid>& bids, int begin, int end) {

    int low = begin;
    int high = end;

    string pivot = bids[end].title;
    bool done = false;

    while (!done) {

        while (bids[low].title < pivot) {
            ++low;
        }

        while (pivot < bids[high].title) {
            --high;
        }

        if (low >= high) {
            done = true;
        }
        else {
            swap(bids[low], bids[high]);
            ++low;
            --high;
        }
    }

    return high;
}

// Quicksort algorithm
namespace {
    void quickSort(std::vector<Bid>& bids, int begin, int end) {

        if (begin >= end) {
            return;
        }

        int mid = partition(bids, begin, end);

        quickSort(bids, begin, mid);
        quickSort(bids, mid + 1, end);
    }
} // namespace

// Selection sort algorithm
void selectionSort(vector<Bid>& bids) {

    size_t size = bids.size();

    for (size_t pos = 0; pos + 1 < size; ++pos) {

        size_t min = pos;

        for (size_t i = pos + 1; i < size; ++i) {
            if (bids[i].title < bids[min].title) {
                min = i;
            }
        }

        if (min != pos) {
            swap(bids[pos], bids[min]);
        }
    }
}

// Convert string to double
double strToDouble(string str, char ch) {
    str.erase(remove(str.begin(), str.end(), ch), str.end());
    return atof(str.c_str());
}

// Main program
int main(int argc, char* argv[]) {

    string csvPath;
    switch (argc) {
    case 2:
        csvPath = argv[1];
        break;
    default:
        csvPath = "eBid_Monthly_Sales.csv";
    }

    vector<Bid> bids;
    clock_t ticks = 0;

    int choice = 0;
    while (choice != 9) {
        cout << "Menu:" << endl;
        cout << "  1. Load Bids" << endl;
        cout << "  2. Display All Bids" << endl;
        cout << "  3. Selection Sort All Bids" << endl;
        cout << "  4. Quick Sort All Bids" << endl;
        cout << "  9. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            ticks = clock();
            bids = loadBids(csvPath);
            cout << bids.size() << " bids read" << endl;
            ticks = clock() - ticks;
            cout << "time: " << ticks << " clock ticks" << endl;
            cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds" << endl;
            break;

        case 2:
            for (size_t i = 0; i < bids.size(); ++i) {
                displayBid(bids[i]);
            }
            cout << endl;
            break;

        case 3:
            if (bids.size() > 1) {
                ticks = clock();
                selectionSort(bids);
                ticks = clock() - ticks;
                cout << bids.size() << " bids sorted (selectionSort)" << endl;
                cout << "time: " << ticks << " clock ticks" << endl;
                cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds" << endl;
            }
            else {
                cout << "Need at least 2 bids loaded to sort." << endl;
            }
            break;

        case 4:
            if (bids.size() > 1) {
                ticks = clock();
                quickSort(bids, 0, static_cast<int>(bids.size()) - 1);
                ticks = clock() - ticks;
                cout << bids.size() << " bids sorted (quickSort)" << endl;
                cout << "time: " << ticks << " clock ticks" << endl;
                cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds" << endl;
            }
            else {
                cout << "Need at least 2 bids loaded to sort." << endl;
            }
            break;
        }
    }

    cout << "Good bye." << endl;
    return 0;
}
```[cite: 3]

