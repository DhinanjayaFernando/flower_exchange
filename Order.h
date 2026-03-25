#ifndef ORDER_H
#define ORDER_H

#include <string>
#include "Enums.h"

class Order {
public:
    Order();
    Order(std::string clientOrderId, std::string orderId, std::string instrument,
          Side side, double price, int quantity);

    std::string getClientOrderId() const;
    std::string getOrderId() const;
    std::string getInstrument() const;
    Side getSide() const;
    double getPrice() const;
    int getQuantity() const;

    void setQuantity(int quantity);

    static std::string generateOrderId();
    static std::string getCurrentTimestamp();

private:
    std::string clientOrderId;
    std::string orderId;
    std::string instrument;
    Side side;
    double price;
    int quantity;

    static int nextOrderId;
};

#endif
