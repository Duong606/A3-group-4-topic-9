// [TV5 - nhanh feature/thanhtoan-docs] Thong ke mon ban chay (tinh tren cac don da thanh toan)
#ifndef THONGKE_H
#define THONGKE_H
#include <string>
#include <utility>
#include <vector>
#include "DonGoi.h"

class ThongKe {
    std::vector<std::pair<std::string, int> > ds;   // (ten mon, tong so luong)
public:
    void ghiNhan(const DonGoi& don);
    void hienThi() const;
};

#endif
