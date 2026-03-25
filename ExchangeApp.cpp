#include "ExchangeApp.h"

using namespace std;

ExchangeApp::ExchangeApp() {
    orderBooks["Rose"] = make_unique<OrderBook>("Rose");
    orderBooks["Lavender"] = make_unique<OrderBook>("Lavender");
    orderBooks["Lotus"] = make_unique<OrderBook>("Lotus");
    orderBooks["Tulip"] = make_unique<OrderBook>("Tulip");
    orderBooks["Orchid"] = make_unique<OrderBook>("Orchid");
}

string ExchangeApp::validate(const string& instrument, int side, double price, int quantity) {
    if (orderBooks.find(instrument) == orderBooks.end()) {
        return "Invalid instrument";
    }
    if (side != 1 && side != 2) {
        return "Invalid side";
    }
    if (price <= 0) {
        return "Invalid price";
    }
    if (quantity % 10 != 0 || quantity < 10 || quantity > 1000) {
        return "Invalid quantity";
    }
    return "";
}

vector<ExecutionReport> ExchangeApp::processOrder(string clientOrderId, string instrument,
                                                   int side, double price, int quantity) {
    vector<ExecutionReport> reports;
    string orderId = Order::generateOrderId();
    string reason = validate(instrument, side, price, quantity);

    if (!reason.empty()) {
        ExecutionReport report;
        report.clientOrderId = clientOrderId;
        report.orderId = orderId;
        report.instrument = instrument;
        report.side = intToSide(side);
        report.price = price;
        report.quantity = quantity;
        report.status = Status::Rejected;
        report.reason = reason;
        report.transactionTime = Order::getCurrentTimestamp();
        reports.push_back(report);
        return reports;
    }

    Order order(clientOrderId, orderId, instrument, intToSide(side), price, quantity);
    reports = orderBooks[instrument]->addOrder(order);
    return reports;
}
