// [TV2 - nhanh feature/mon] Factory tao mon theo ma trong thuc don
#ifndef MONFACTORY_H
#define MONFACTORY_H
#include "Mon.h"

class MonFactory {
public:
    static int soMon();            // so mon trong thuc don
    static Mon* taoMon(int ma);    // ma tu 1..soMon(); sai ma tra ve NULL. Noi goi phai delete.
};

#endif
