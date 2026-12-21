// [TV5 - nhanh feature/thanhtoan-docs] Tinh tien: phu thu dich vu 5% + khuyen mai
#ifndef THANHTOAN_H
#define THANHTOAN_H
#include <string>
#include "DonGoi.h"

struct HoaDon {
    double tong;         // tien mon
    double phuThu;       // 5% phu thu dich vu
    double phanTramKM;   // % khuyen mai
    double giamGia;
    double thanhTien;
};

class ThanhToan {
public:
    // ma rong -> 0; GIAM10 -> 10; GIAM20 -> 20; ma sai -> -1
    static double phanTramKhuyenMai(const std::string& ma);
    static HoaDon tinhHoaDon(const DonGoi& don, double phanTramKM);
};

#endif
