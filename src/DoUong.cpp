// [TV2 - nhanh feature/mon]
#include "DoUong.h"

DoUong::DoUong(const std::string& ten, double gia, int thoiGian)
    : Mon(ten, gia), thoiGian(thoiGian) {}
int DoUong::thoiGianChuanBi() const { return thoiGian; }
std::string DoUong::phuTrach() const { return "QuayBar"; }
std::string DoUong::loaiMon() const { return "Do uong"; }
