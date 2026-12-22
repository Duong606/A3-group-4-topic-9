// [TV4 - nhanh feature/nhahang]
#ifndef BAN_H
#define BAN_H
#include "DonGoi.h"

class Ban {
    int so;
    bool dangMo;
    DonGoi don;
public:
    Ban(int so);
    int getSo() const;
    bool isDangMo() const;
    void mo();      // mo ban: don moi hoan toan
    void dong();    // tra ban
    DonGoi& getDon();
    const DonGoi& getDon() const;
};

#endif
