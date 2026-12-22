// [TV3 - nhanh feature/observer]
#include "TramBep.h"
#include "DonGoi.h"
#include <iostream>
using namespace std;

TramBep::~TramBep() {}

void TramBep::capNhat(const DonGoi& don) {
    // 1. bo cac hang cu cua ban nay
    vector<HangCho> moi;
    for (size_t i = 0; i < hangDoi.size(); i++)
        if (hangDoi[i].soBan != don.getSoBan()) moi.push_back(hangDoi[i]);
    hangDoi = moi;
    if (don.isDaDong()) return;   // don da thanh toan: khong them lai

    // 2. them lai nhung mon chua xong thuoc tram nay
    for (int i = 0; i < don.soMuc(); i++) {
        const MucMon& m = don.getMuc(i);
        if (!m.xong && m.mon->phuTrach() == tenTram()) {
            HangCho h;
            h.soBan = don.getSoBan();
            h.viTri = i;
            h.tenMon = m.mon->getTen();
            h.soLuong = m.soLuong;
            h.thoiGian = m.mon->thoiGianChuanBi();
            hangDoi.push_back(h);
        }
    }
}

int TramBep::soHang() const { return (int)hangDoi.size(); }
const HangCho& TramBep::getHang(int i) const { return hangDoi[i]; }

void TramBep::hienThiHangDoi() const {
    cout << "=== " << tenTram() << " ===\n";
    if (hangDoi.empty()) { cout << "  (khong co mon nao dang cho)\n"; return; }
    for (size_t i = 0; i < hangDoi.size(); i++) {
        cout << "  " << (i + 1) << ". Ban " << hangDoi[i].soBan << " - "
             << hangDoi[i].tenMon << " x" << hangDoi[i].soLuong
             << " (" << hangDoi[i].thoiGian << " phut)\n";
    }
}

string BepNong::tenTram() const { return "BepNong"; }
string BepLanh::tenTram() const { return "BepLanh"; }
string QuayBar::tenTram() const { return "QuayBar"; }
