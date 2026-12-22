// [TV3 - nhanh feature/observer] TramBep = Observer (lop truu tuong) + 3 lop con
#ifndef TRAMBEP_H
#define TRAMBEP_H
#include <string>
#include <vector>

class DonGoi;

struct HangCho {
    int soBan;
    int viTri;          // vi tri mon trong DonGoi (tu 0)
    std::string tenMon;
    int soLuong;
    int thoiGian;       // phut
};

class TramBep {
protected:
    std::vector<HangCho> hangDoi;
public:
    virtual ~TramBep();
    virtual std::string tenTram() const = 0;       // ten tram, trung voi Mon::phuTrach()
    virtual void capNhat(const DonGoi& don);       // tu loc mon thuoc tram minh
    int soHang() const;
    const HangCho& getHang(int i) const;
    void hienThiHangDoi() const;
};

class BepNong : public TramBep {
public:
    virtual std::string tenTram() const;
};

class BepLanh : public TramBep {
public:
    virtual std::string tenTram() const;
};

class QuayBar : public TramBep {
public:
    virtual std::string tenTram() const;
};

#endif
