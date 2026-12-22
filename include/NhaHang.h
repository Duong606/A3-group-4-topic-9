// [TV4 - nhanh feature/nhahang] NhaHang: quan ly ban, thuc don, 3 tram bep; ket noi cac phan lai
#ifndef NHAHANG_H
#define NHAHANG_H
#include <string>
#include <vector>
#include "Ban.h"
#include "Mon.h"
#include "TramBep.h"
#include "ThanhToan.h"
#include "ThongKe.h"

class NhaHang {
    std::vector<Mon*> thucDon;
    std::vector<Ban> dsBan;
    BepNong bepNong;
    BepLanh bepLanh;
    QuayBar quayBar;
    std::vector<TramBep*> dsTram;
    ThongKe thongKe;

    NhaHang(const NhaHang&);              // cam sao chep
    NhaHang& operator=(const NhaHang&);
public:
    NhaHang(int soBan);
    ~NhaHang();

    int soBan() const;
    int soMon() const;
    int soTram() const;
    TramBep* getTram(int i);              // i tu 0
    Ban* timBan(int so);                  // so tu 1; sai -> NULL
    const ThongKe& getThongKe() const;

    // Cac ham nghiep vu: tra ve false va ghi thong diep vao 'loi' neu that bai
    bool moBan(int so, std::string& loi);
    bool goiMon(int so, int maMon, int soLuong, std::string& loi);
    bool huyMon(int so, int viTri, std::string& loi);        // viTri tu 0
    bool baoMonXong(int chiSoTram, int chiSoHang, std::string& loi);   // ca hai tu 0
    bool thanhToan(int so, const std::string& maKM, HoaDon& hd, std::string& loi);

    void hienThiThucDon() const;
    void hienThiDon(int so);
};

#endif
