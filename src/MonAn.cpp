// [TV2 - nhanh feature/mon]
#include "MonAn.h"

MonAn::MonAn(const std::string& ten, double gia, int thoiGian, const std::string& tram)
    : Mon(ten, gia), thoiGian(thoiGian), tram(tram) {}
int MonAn::thoiGianChuanBi() const { return thoiGian; }
std::string MonAn::phuTrach() const { return tram; }
std::string MonAn::loaiMon() const { return "Mon an"; }

MonNuong::MonNuong(const std::string& ten, double gia, int thoiGian)
    : MonAn(ten, gia, thoiGian, "BepNong") {}
int MonNuong::thoiGianChuanBi() const { return MonAn::thoiGianChuanBi() + 5; }
std::string MonNuong::loaiMon() const { return "Mon nuong"; }

MonNuongBBQ::MonNuongBBQ(const std::string& ten, double gia, int thoiGian)
    : MonNuong(ten, gia, thoiGian) {}
int MonNuongBBQ::thoiGianChuanBi() const { return MonNuong::thoiGianChuanBi() + 5; }
std::string MonNuongBBQ::loaiMon() const { return "Mon nuong BBQ"; }
