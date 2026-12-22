// [TV4 - nhanh feature/nhahang]
#include "NhaHang.h"
#include "MonFactory.h"
#include "NhapLieu.h"
#include <iostream>
using namespace std;

static string soBanLoi(int so, int tong) {
    return "Khong co ban so " + NhapLieu::soSangChuoi(so) +
           " (nha hang co ban tu 1 den " + NhapLieu::soSangChuoi(tong) + ").";
}

NhaHang::NhaHang(int soBan) {
    for (int ma = 1; ma <= MonFactory::soMon(); ma++)
        thucDon.push_back(MonFactory::taoMon(ma));
    for (int i = 1; i <= soBan; i++) dsBan.push_back(Ban(i));
    dsTram.push_back(&bepNong);
    dsTram.push_back(&bepLanh);
    dsTram.push_back(&quayBar);
}

NhaHang::~NhaHang() {
    for (size_t i = 0; i < thucDon.size(); i++) delete thucDon[i];
}

int NhaHang::soBan() const { return (int)dsBan.size(); }
int NhaHang::soMon() const { return (int)thucDon.size(); }
int NhaHang::soTram() const { return (int)dsTram.size(); }
TramBep* NhaHang::getTram(int i) { return dsTram[i]; }
const ThongKe& NhaHang::getThongKe() const { return thongKe; }

Ban* NhaHang::timBan(int so) {
    if (so < 1 || so > (int)dsBan.size()) return NULL;
    return &dsBan[so - 1];
}

bool NhaHang::moBan(int so, string& loi) {
    Ban* b = timBan(so);
    if (!b) { loi = soBanLoi(so, soBan()); return false; }
    if (b->isDangMo()) {
        loi = "Ban " + NhapLieu::soSangChuoi(so) +
              " dang co khach. Hay dung muc 'Them / huy mon' de goi them.";
        return false;
    }
    b->mo();
    for (size_t i = 0; i < dsTram.size(); i++) b->getDon().dangKy(dsTram[i]);
    return true;
}

bool NhaHang::goiMon(int so, int maMon, int soLuong, string& loi) {
    Ban* b = timBan(so);
    if (!b) { loi = soBanLoi(so, soBan()); return false; }
    if (!b->isDangMo()) { loi = "Ban " + NhapLieu::soSangChuoi(so) + " chua mo."; return false; }
    if (maMon < 1 || maMon > soMon()) { loi = "Ma mon khong ton tai trong thuc don."; return false; }
    if (soLuong < 1 || soLuong > 20) { loi = "So luong moi lan goi phai tu 1 den 20."; return false; }
    b->getDon().themMon(thucDon[maMon - 1], soLuong);
    return true;
}

bool NhaHang::huyMon(int so, int viTri, string& loi) {
    Ban* b = timBan(so);
    if (!b) { loi = soBanLoi(so, soBan()); return false; }
    if (!b->isDangMo()) { loi = "Ban " + NhapLieu::soSangChuoi(so) + " chua mo."; return false; }
    DonGoi& d = b->getDon();
    if (viTri < 0 || viTri >= d.soMuc()) { loi = "Khong co mon thu tu nay trong don."; return false; }
    if (d.getMuc(viTri).xong) {
        loi = "Mon '" + d.getMuc(viTri).mon->getTen() + "' da che bien xong, khong the huy.";
        return false;
    }
    d.huyMon(viTri);
    return true;
}

bool NhaHang::baoMonXong(int chiSoTram, int chiSoHang, string& loi) {
    if (chiSoTram < 0 || chiSoTram >= soTram()) { loi = "Tram bep khong ton tai."; return false; }
    TramBep* t = dsTram[chiSoTram];
    if (chiSoHang < 0 || chiSoHang >= t->soHang()) {
        loi = "Tram " + t->tenTram() + " khong co mon thu tu nay.";
        return false;
    }
    HangCho h = t->getHang(chiSoHang);   // sao chep truoc, vi thongBao se doi hang doi
    Ban* b = timBan(h.soBan);
    if (!b || !b->getDon().danhDauXong(h.viTri)) { loi = "Khong cap nhat duoc trang thai mon."; return false; }
    return true;
}

bool NhaHang::thanhToan(int so, const string& maKM, HoaDon& hd, string& loi) {
    Ban* b = timBan(so);
    if (!b) { loi = soBanLoi(so, soBan()); return false; }
    if (!b->isDangMo()) { loi = "Ban " + NhapLieu::soSangChuoi(so) + " chua mo, khong co gi de thanh toan."; return false; }
    DonGoi& d = b->getDon();
    if (!d.tatCaXong()) { loi = "Con mon chua che bien xong, chua the thanh toan."; return false; }
    double pt = ThanhToan::phanTramKhuyenMai(maKM);
    if (pt < 0) { loi = "Ma khuyen mai khong hop le."; return false; }

    hd = ThanhToan::tinhHoaDon(d, pt);
    thongKe.ghiNhan(d);
    d.dong();                                   // bao cac tram xoa hang doi
    for (size_t i = 0; i < dsTram.size(); i++) d.huyDangKy(dsTram[i]);
    b->dong();
    return true;
}

void NhaHang::hienThiThucDon() const {
    cout << "=== THUC DON ===\n";
    for (size_t i = 0; i < thucDon.size(); i++) {
        const Mon* m = thucDon[i];
        cout << "  " << (i + 1) << ". " << m->getTen() << " [" << m->loaiMon() << "] - "
             << NhapLieu::dinhDangTien(m->getGia()) << " - " << m->phuTrach()
             << " - " << m->thoiGianChuanBi() << " phut\n";
    }
}

void NhaHang::hienThiDon(int so) {
    Ban* b = timBan(so);
    if (!b) return;
    const DonGoi& d = b->getDon();
    cout << "=== DON CUA BAN " << so << " ===\n";
    if (d.soMuc() == 0) { cout << "  (chua goi mon nao)\n"; return; }
    for (int i = 0; i < d.soMuc(); i++) {
        const MucMon& m = d.getMuc(i);
        cout << "  " << (i + 1) << ". " << m.mon->getTen() << " x" << m.soLuong << " - "
             << NhapLieu::dinhDangTien(m.mon->getGia() * m.soLuong)
             << (m.xong ? " [da xong]" : " [dang cho]") << "\n";
    }
    cout << "  Tam tinh: " << NhapLieu::dinhDangTien(d.tongTien()) << "\n";
}
