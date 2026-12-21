// [TV2 - nhanh feature/mon] Nhanh DoUong cua cay Mon
#ifndef DOUONG_H
#define DOUONG_H
#include "Mon.h"

class DoUong : public Mon {
    int thoiGian;
public:
    DoUong(const std::string& ten, double gia, int thoiGian);
    virtual int thoiGianChuanBi() const;
    virtual std::string phuTrach() const;   // luon la QuayBar
    virtual std::string loaiMon() const;
};

#endif
