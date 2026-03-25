#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include "ExchangeApp.h"
#include "CSVReader.h"

using namespace std;

int main(int argc, char* argv[]) {
    string inputFile = "orders.csv";
    string outputFile = "execution_rep.csv";

    if (argc > 1) inputFile = argv[1];
    if (argc > 2) outputFile = argv[2];

    vector<vector<string>> rows = CSVReader::readFile(inputFile);

    if (rows.empty()) {
        ifstream testFile(inputFile);
        if (!testFile.is_open()) {
            cout << "Error: Cannot open input file: " << inputFile << endl;
            return 1;
        }
        testFile.close();
    }

    auto startTime = chrono::high_resolution_clock::now();

    ExchangeApp exchange;
    vector<ExecutionReport> allReports;

    for (auto& fields : rows) {
        if (fields.size() < 5) {
            string orderId = Order::generateOrderId();
            ExecutionReport report;
            report.clientOrderId = (fields.size() > 0) ? CSVReader::trim(fields[0]) : "";
            report.orderId = orderId;
            report.instrument = (fields.size() > 1) ? CSVReader::trim(fields[1]) : "";
            report.side = Side::Buy;
            report.price = 0;
            report.quantity = 0;
            report.status = Status::Rejected;
            report.reason = "Invalid fields";
            report.transactionTime = Order::getCurrentTimestamp();
            allReports.push_back(report);
            continue;
        }

        string clientOrderId = CSVReader::trim(fields[0]);
        string instrument = CSVReader::trim(fields[1]);
        int side = 0;
        double price = 0.0;
        int quantity = 0;

        try { side = stoi(CSVReader::trim(fields[2])); } catch (...) { side = -1; }
        try { price = stod(CSVReader::trim(fields[3])); } catch (...) { price = -1.0; }
        try { quantity = stoi(CSVReader::trim(fields[4])); } catch (...) { quantity = -1; }

        vector<ExecutionReport> reports = exchange.processOrder(
            clientOrderId, instrument, side, price, quantity);

        for (auto& rep : reports) {
            allReports.push_back(rep);
        }
    }

    ofstream outFile(outputFile);
    if (!outFile.is_open()) {
        cout << "Error: Cannot open output file: " << outputFile << endl;
        return 1;
    }

    outFile << "Client Order ID,Order ID,Instrument,Side,Price,Quantity,Status,Reason,Transaction Time" << endl;
    for (auto& report : allReports) {
        outFile << report.toCSV() << endl;
    }
    outFile.close();

    auto endTime = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime);

    cout << "Done! Processed " << allReports.size() << " execution reports." << endl;
    cout << "Input:  " << inputFile << endl;
    cout << "Output: " << outputFile << endl;
    cout << "Time taken: " << duration.count() << " ms" << endl;

    return 0;
}
