#ifndef IORDERBOOK_H
#define IORDERBOOK_H

#include <vector>
#include <string>
#include "Order.h"

struct ExecutionReport;

class IOrderBook {
public:
    virtual ~IOrderBook() = default;

    virtual std::string getInstrument() const = 0;
    virtual std::vector<ExecutionReport> addOrder(Order& order) = 0;
};

#endif
