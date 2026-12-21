// [TV5 - nhanh feature/thanhtoan-docs]
#include "ThanhToan.h"
#include <cctype>

static const double PHU_THU = 0.05;

double ThanhToan::phanTramKhuyenMai(const std::string& ma) {
    std::string m = ma;
    for (size_t i = 0; i < m.size(); i++) m[i] = (char)toupper((unsigned char)m[i]);
    if (m.empty()) return 0;
    if (m == "GIAM10") return 10;
    if (m == "GIAM20") return 20;
    return -1;
}

HoaDon ThanhToan::tinhHoaDon(const DonGoi& don, double phanTramKM) {
    HoaDon hd;
    hd.tong = don.tongTien();
    hd.phuThu = hd.tong * PHU_THU;
    hd.phanTramKM = phanTramKM;
    hd.giamGia = hd.tong * phanTramKM / 100.0;
    hd.thanhTien = hd.tong + hd.phuThu - hd.giamGia;
    return hd;
}
