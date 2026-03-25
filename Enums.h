#ifndef ENUMS_H
#define ENUMS_H

enum class Side {
    Buy = 1,
    Sell = 2
};

enum class Status {
    New = 0,
    Rejected = 1,
    Fill = 2,
    PFill = 3
};

inline int sideToInt(Side s) {
    return static_cast<int>(s);
}

inline int statusToInt(Status s) {
    return static_cast<int>(s);
}

inline Side intToSide(int s) {
    return static_cast<Side>(s);
}

#endif
