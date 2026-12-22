// [TV3 - nhanh feature/observer] DonGoi = Subject cua mau Observer
#ifndef DONGOI_H
#define DONGOI_H
#include <vector>
#include "Mon.h"

class TramBep;   // khai bao truoc, tranh include vong

struct MucMon {
    const Mon* mon;   // khong so huu, thuc don do NhaHang giu
    int soLuong;
    bool xong;
};

class DonGoi {
    int soBan;
    bool daDong;
    std::vector<MucMon> dsMon;
    std::vector<TramBep*> dsTram;   // danh sach observer
public:
    DonGoi(int soBan = 0);

    // --- Subject ---
    void dangKy(TramBep* t);
    void huyDangKy(TramBep* t);
    void thongBao() const;

    // --- Nghiep vu don goi (moi thay doi deu thongBao) ---
    void themMon(const Mon* m, int soLuong);
    bool huyMon(int viTri);          // viTri tinh tu 0; false neu sai vi tri hoac mon da xong
    bool danhDauXong(int viTri);
    void dong();                     // thanh toan xong: bao cac tram xoa hang doi
    void lamMoi();                   // dung cho lan mo ban moi

    int soMuc() const;
    const MucMon& getMuc(int viTri) const;
    bool tatCaXong() const;
    double tongTien() const;
    int getSoBan() const;
    bool isDaDong() const;
};

#endif
