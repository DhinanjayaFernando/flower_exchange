#ifndef EXCHANGEAPP_H
#define EXCHANGEAPP_H

#include <map>
#include <vector>
#include <string>
#include <memory>
#include "IOrderBook.h"
#include "OrderBook.h"

class ExchangeApp {
public:
    ExchangeApp();

    std::vector<ExecutionReport> processOrder(std::string clientOrderId, std::string instrument,
                                              int side, double price, int quantity);

private:
    std::map<std::string, std::unique_ptr<IOrderBook>> orderBooks;

    std::string validate(const std::string& instrument, int side, double price, int quantity);
};

#endif
