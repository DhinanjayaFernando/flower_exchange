#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include "IOrderBook.h"
#include "Enums.h"

struct ExecutionReport {
    std::string clientOrderId;
    std::string orderId;
    std::string instrument;
    Side side;
    double price;
    int quantity;
    Status status;
    std::string reason;
    std::string transactionTime;

    std::string toCSV() const {
        std::ostringstream oss;
        oss << clientOrderId << ","
            << orderId << ","
            << instrument << ","
            << sideToInt(side) << ","
            << std::fixed << std::setprecision(2) << price << ","
            << quantity << ","
            << statusToInt(status) << ","
            << reason << ","
            << transactionTime;
        return oss.str();
    }
};

class OrderBook : public IOrderBook {
public:
    OrderBook();
    OrderBook(std::string instrument);

    std::string getInstrument() const override;
    std::vector<ExecutionReport> addOrder(Order& order) override;

private:
    std::string instrument;
    std::vector<Order> buyOrders;
    std::vector<Order> sellOrders;

    void insertBuyOrder(Order& order);
    void insertSellOrder(Order& order);
};

#endif
