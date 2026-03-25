#include "OrderBook.h"
#include <algorithm>

using namespace std;

OrderBook::OrderBook() {}

OrderBook::OrderBook(string instrument)
    : instrument(instrument) {}

string OrderBook::getInstrument() const { return instrument; }

void OrderBook::insertBuyOrder(Order& order) {
    auto it = buyOrders.begin();
    while (it != buyOrders.end() && it->getPrice() > order.getPrice()) {
        it++;
    }
    while (it != buyOrders.end() && it->getPrice() == order.getPrice()) {
        it++;
    }
    buyOrders.insert(it, order);
}

void OrderBook::insertSellOrder(Order& order) {
    auto it = sellOrders.begin();
    while (it != sellOrders.end() && it->getPrice() < order.getPrice()) {
        it++;
    }
    while (it != sellOrders.end() && it->getPrice() == order.getPrice()) {
        it++;
    }
    sellOrders.insert(it, order);
}

vector<ExecutionReport> OrderBook::addOrder(Order& order) {
    vector<ExecutionReport> reports;

    if (order.getSide() == Side::Buy) {
        int remainingQty = order.getQuantity();
        int i = 0;

        while (i < (int)sellOrders.size() && remainingQty > 0) {
            if (sellOrders[i].getPrice() <= order.getPrice()) {
                int matchQty = min(remainingQty, sellOrders[i].getQuantity());
                double execPrice = sellOrders[i].getPrice();
                string timestamp = Order::getCurrentTimestamp();

                remainingQty -= matchQty;
                sellOrders[i].setQuantity(sellOrders[i].getQuantity() - matchQty);

                ExecutionReport aggReport;
                aggReport.clientOrderId = order.getClientOrderId();
                aggReport.orderId = order.getOrderId();
                aggReport.instrument = order.getInstrument();
                aggReport.side = order.getSide();
                aggReport.price = execPrice;
                aggReport.quantity = matchQty;
                aggReport.status = (remainingQty == 0) ? Status::Fill : Status::PFill;
                aggReport.transactionTime = timestamp;

                ExecutionReport passReport;
                passReport.clientOrderId = sellOrders[i].getClientOrderId();
                passReport.orderId = sellOrders[i].getOrderId();
                passReport.instrument = order.getInstrument();
                passReport.side = sellOrders[i].getSide();
                passReport.price = execPrice;
                passReport.quantity = matchQty;
                passReport.status = (sellOrders[i].getQuantity() == 0) ? Status::Fill : Status::PFill;
                passReport.transactionTime = timestamp;

                reports.push_back(aggReport);
                reports.push_back(passReport);

                if (sellOrders[i].getQuantity() == 0) {
                    sellOrders.erase(sellOrders.begin() + i);
                } else {
                    i++;
                }
            } else {
                break;
            }
        }

        if (remainingQty > 0) {
            order.setQuantity(remainingQty);

            ExecutionReport newReport;
            newReport.clientOrderId = order.getClientOrderId();
            newReport.orderId = order.getOrderId();
            newReport.instrument = order.getInstrument();
            newReport.side = order.getSide();
            newReport.price = order.getPrice();
            newReport.quantity = remainingQty;
            newReport.status = Status::New;
            newReport.transactionTime = Order::getCurrentTimestamp();
            reports.push_back(newReport);

            insertBuyOrder(order);
        }

    } else {
        int remainingQty = order.getQuantity();
        int i = 0;

        while (i < (int)buyOrders.size() && remainingQty > 0) {
            if (buyOrders[i].getPrice() >= order.getPrice()) {
                int matchQty = min(remainingQty, buyOrders[i].getQuantity());
                double execPrice = buyOrders[i].getPrice();
                string timestamp = Order::getCurrentTimestamp();

                remainingQty -= matchQty;
                buyOrders[i].setQuantity(buyOrders[i].getQuantity() - matchQty);

                ExecutionReport aggReport;
                aggReport.clientOrderId = order.getClientOrderId();
                aggReport.orderId = order.getOrderId();
                aggReport.instrument = order.getInstrument();
                aggReport.side = order.getSide();
                aggReport.price = execPrice;
                aggReport.quantity = matchQty;
                aggReport.status = (remainingQty == 0) ? Status::Fill : Status::PFill;
                aggReport.transactionTime = timestamp;

                ExecutionReport passReport;
                passReport.clientOrderId = buyOrders[i].getClientOrderId();
                passReport.orderId = buyOrders[i].getOrderId();
                passReport.instrument = order.getInstrument();
                passReport.side = buyOrders[i].getSide();
                passReport.price = execPrice;
                passReport.quantity = matchQty;
                passReport.status = (buyOrders[i].getQuantity() == 0) ? Status::Fill : Status::PFill;
                passReport.transactionTime = timestamp;

                reports.push_back(aggReport);
                reports.push_back(passReport);

                if (buyOrders[i].getQuantity() == 0) {
                    buyOrders.erase(buyOrders.begin() + i);
                } else {
                    i++;
                }
            } else {
                break;
            }
        }

        if (remainingQty > 0) {
            order.setQuantity(remainingQty);

            ExecutionReport newReport;
            newReport.clientOrderId = order.getClientOrderId();
            newReport.orderId = order.getOrderId();
            newReport.instrument = order.getInstrument();
            newReport.side = order.getSide();
            newReport.price = order.getPrice();
            newReport.quantity = remainingQty;
            newReport.status = Status::New;
            newReport.transactionTime = Order::getCurrentTimestamp();
            reports.push_back(newReport);

            insertSellOrder(order);
        }
    }

    return reports;
}
