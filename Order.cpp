#include "Order.h"
#include <chrono>
#include <sstream>
#include <iomanip>
#include <ctime>

using namespace std;

int Order::nextOrderId = 1;

Order::Order()
    : side(Side::Buy), price(0.0), quantity(0) {}

Order::Order(string clientOrderId, string orderId, string instrument,
             Side side, double price, int quantity)
    : clientOrderId(clientOrderId),
      orderId(orderId),
      instrument(instrument),
      side(side),
      price(price),
      quantity(quantity) {}

string Order::getClientOrderId() const { return clientOrderId; }
string Order::getOrderId() const { return orderId; }
string Order::getInstrument() const { return instrument; }
Side Order::getSide() const { return side; }
double Order::getPrice() const { return price; }
int Order::getQuantity() const { return quantity; }

void Order::setQuantity(int qty) { quantity = qty; }

string Order::generateOrderId() {
    return "ord" + to_string(nextOrderId++);
}

string Order::getCurrentTimestamp() {
    auto now = chrono::system_clock::now();
    auto timeT = chrono::system_clock::to_time_t(now);
    auto ms = chrono::duration_cast<chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    struct tm* timeInfo = localtime(&timeT);

    ostringstream oss;
    oss << put_time(timeInfo, "%Y%m%d-%H%M%S");
    oss << "." << setfill('0') << setw(3) << ms.count();
    return oss.str();
}
