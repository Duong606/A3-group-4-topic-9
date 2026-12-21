// [TV2 - nhanh feature/mon] Lop truu tuong Mon (goc cua cay ke thua)
#ifndef MON_H
#define MON_H
#include <string>

class Mon {
protected:
    std::string ten;
    double gia;
public:
    Mon(const std::string& ten, double gia);
    virtual ~Mon();
    virtual int thoiGianChuanBi() const = 0;   // phut, moi mon khac nhau
    virtual std::string phuTrach() const = 0;  // ten tram bep phu trach
    virtual std::string loaiMon() const = 0;   // dung de hien thi
    std::string getTen() const;
    double getGia() const;
};

#endif
