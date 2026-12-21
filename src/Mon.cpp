// [TV2 - nhanh feature/mon]
#include "Mon.h"

Mon::Mon(const std::string& ten, double gia) : ten(ten), gia(gia) {}
Mon::~Mon() {}
std::string Mon::getTen() const { return ten; }
double Mon::getGia() const { return gia; }
