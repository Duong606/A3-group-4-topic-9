// [TV3 - nhanh feature/observer]
#include "DonGoi.h"
#include "TramBep.h"

DonGoi::DonGoi(int soBan) : soBan(soBan), daDong(false) {}

void DonGoi::dangKy(TramBep* t) { dsTram.push_back(t); }

void DonGoi::huyDangKy(TramBep* t) {
    for (size_t i = 0; i < dsTram.size(); i++) {
        if (dsTram[i] == t) { dsTram.erase(dsTram.begin() + i); return; }
    }
}

void DonGoi::thongBao() const {
    for (size_t i = 0; i < dsTram.size(); i++) dsTram[i]->capNhat(*this);
}

void DonGoi::themMon(const Mon* m, int soLuong) {
    MucMon mm; mm.mon = m; mm.soLuong = soLuong; mm.xong = false;
    dsMon.push_back(mm);
    thongBao();
}

bool DonGoi::huyMon(int viTri) {
    if (viTri < 0 || viTri >= (int)dsMon.size()) return false;
    if (dsMon[viTri].xong) return false;
    dsMon.erase(dsMon.begin() + viTri);
    thongBao();
    return true;
}

bool DonGoi::danhDauXong(int viTri) {
    if (viTri < 0 || viTri >= (int)dsMon.size()) return false;
    dsMon[viTri].xong = true;
    thongBao();
    return true;
}

void DonGoi::dong() { daDong = true; thongBao(); }

void DonGoi::lamMoi() {
    dsMon.clear();
    dsTram.clear();
    daDong = false;
}

int DonGoi::soMuc() const { return (int)dsMon.size(); }
const MucMon& DonGoi::getMuc(int viTri) const { return dsMon[viTri]; }

bool DonGoi::tatCaXong() const {
    for (size_t i = 0; i < dsMon.size(); i++) if (!dsMon[i].xong) return false;
    return true;
}

double DonGoi::tongTien() const {
    double t = 0;
    for (size_t i = 0; i < dsMon.size(); i++) t += dsMon[i].mon->getGia() * dsMon[i].soLuong;
    return t;
}

int DonGoi::getSoBan() const { return soBan; }
bool DonGoi::isDaDong() const { return daDong; }
