// [TV2 - nhanh feature/mon] Chuoi ke thua: Mon -> MonAn -> MonNuong -> MonNuongBBQ
#ifndef MONAN_H
#define MONAN_H
#include "Mon.h"

class MonAn : public Mon {
protected:
    int thoiGian;
    std::string tram;
public:
    MonAn(const std::string& ten, double gia, int thoiGian,
          const std::string& tram = "BepNong");
    virtual int thoiGianChuanBi() const;
    virtual std::string phuTrach() const;
    virtual std::string loaiMon() const;
};

class MonNuong : public MonAn {
public:
    MonNuong(const std::string& ten, double gia, int thoiGian);
    virtual int thoiGianChuanBi() const;   // them thoi gian nuong
    virtual std::string loaiMon() const;
};

class MonNuongBBQ : public MonNuong {
public:
    MonNuongBBQ(const std::string& ten, double gia, int thoiGian);
    virtual int thoiGianChuanBi() const;   // them thoi gian uop gia vi BBQ
    virtual std::string loaiMon() const;
};

#endif
