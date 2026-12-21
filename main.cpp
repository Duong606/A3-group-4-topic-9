// [TV1 - nhanh feature/menu] Menu lap + moi lua chon la 1 ham rieng
#include <iostream>
#include <string>
#include "NhaHang.h"
#include "NhapLieu.h"
using namespace std;

static const int SO_BAN = 6;

static void baoLoi(const string& loi) { cout << "[LOI] " << loi << "\n"; }

static void inMenu() {
    cout << "\n========== QUAN LY NHA HANG & BEP ==========\n"
         << "1. Mo ban va goi mon\n"
         << "2. Them / huy mon\n"
         << "3. Xem hang doi tung tram bep\n"
         << "4. Bao mon xong\n"
         << "5. Thanh toan\n"
         << "6. Thong ke mon ban chay\n"
         << "0. Thoat\n";
}

static int chonBan(NhaHang& nh) {
    return NhapLieu::docSoNguyen("Nhap so ban (1-" + NhapLieu::soSangChuoi(nh.soBan()) + "): ", 1, nh.soBan());
}

// true neu ban dang mo; nguoc lai bao loi
static bool banDangMo(NhaHang& nh, int so) {
    if (!nh.timBan(so)->isDangMo()) {
        baoLoi("Ban " + NhapLieu::soSangChuoi(so) + " chua mo.");
        return false;
    }
    return true;
}

// Goi mon lien tuc cho 1 ban den khi nhap 0
static void vongGoiMon(NhaHang& nh, int ban) {
    nh.hienThiThucDon();
    for (;;) {
        int ma = NhapLieu::docSoNguyen("Nhap ma mon (0 = xong): ", 0, nh.soMon());
        if (ma == 0) break;
        int sl = NhapLieu::docSoNguyen("So luong (1-20): ", 1, 20);
        string loi;
        if (nh.goiMon(ban, ma, sl, loi)) cout << "Da them mon vao don.\n";
        else baoLoi(loi);
    }
}

static void moBanVaGoiMon(NhaHang& nh) {
    int ban = chonBan(nh);
    string loi;
    if (!nh.moBan(ban, loi)) { baoLoi(loi); return; }
    cout << "Da mo ban " << ban << ".\n";
    vongGoiMon(nh, ban);
}

static void themHuyMon(NhaHang& nh) {
    int ban = chonBan(nh);
    if (!banDangMo(nh, ban)) return;
    int c = NhapLieu::docSoNguyen("1. Them mon  2. Huy mon  0. Quay lai: ", 0, 2);
    if (c == 1) {
        vongGoiMon(nh, ban);
    } else if (c == 2) {
        nh.hienThiDon(ban);
        int n = nh.timBan(ban)->getDon().soMuc();
        if (n == 0) { baoLoi("Don dang trong, khong co mon de huy."); return; }
        int stt = NhapLieu::docSoNguyen("Nhap STT mon can huy (0 = quay lai): ", 0, n);
        if (stt == 0) return;
        string loi;
        if (nh.huyMon(ban, stt - 1, loi)) cout << "Da huy mon.\n";
        else baoLoi(loi);
    }
}

static void xemHangDoi(NhaHang& nh) {
    for (int i = 0; i < nh.soTram(); i++) nh.getTram(i)->hienThiHangDoi();
}

static void baoMonXong(NhaHang& nh) {
    cout << "Chon tram:\n";
    for (int i = 0; i < nh.soTram(); i++)
        cout << "  " << (i + 1) << ". " << nh.getTram(i)->tenTram() << "\n";
    int t = NhapLieu::docSoNguyen("Nhap so tram (0 = quay lai): ", 0, nh.soTram());
    if (t == 0) return;
    TramBep* tram = nh.getTram(t - 1);
    if (tram->soHang() == 0) { baoLoi("Tram " + tram->tenTram() + " chua co mon nao dang cho."); return; }
    tram->hienThiHangDoi();
    int h = NhapLieu::docSoNguyen("Nhap STT mon vua xong (0 = quay lai): ", 0, tram->soHang());
    if (h == 0) return;
    string loi;
    if (nh.baoMonXong(t - 1, h - 1, loi)) cout << "Da bao mon xong, san sang phuc vu.\n";
    else baoLoi(loi);
}

static void thanhToan(NhaHang& nh) {
    int ban = chonBan(nh);
    if (!banDangMo(nh, ban)) return;
    nh.hienThiDon(ban);
    string ma = NhapLieu::docDong("Ma khuyen mai (GIAM10 / GIAM20, Enter neu khong co): ", true);
    HoaDon hd;
    string loi;
    if (!nh.thanhToan(ban, ma, hd, loi)) { baoLoi(loi); return; }
    cout << "----- HOA DON BAN " << ban << " -----\n"
         << "Tien mon:        " << NhapLieu::dinhDangTien(hd.tong) << "\n"
         << "Phu thu DV (5%): " << NhapLieu::dinhDangTien(hd.phuThu) << "\n"
         << "Khuyen mai (" << (int)hd.phanTramKM << "%): -" << NhapLieu::dinhDangTien(hd.giamGia) << "\n"
         << "THANH TIEN:      " << NhapLieu::dinhDangTien(hd.thanhTien) << "\n";
}

static void thongKe(NhaHang& nh) { nh.getThongKe().hienThi(); }

int main() {
    NhaHang nh(SO_BAN);
    for (;;) {
        inMenu();
        int chon = NhapLieu::docSoNguyen("Chon chuc nang: ", 0, 6);
        switch (chon) {
            case 1: moBanVaGoiMon(nh); break;
            case 2: themHuyMon(nh); break;
            case 3: xemHangDoi(nh); break;
            case 4: baoMonXong(nh); break;
            case 5: thanhToan(nh); break;
            case 6: thongKe(nh); break;
            case 0: cout << "Tam biet!\n"; return 0;
        }
    }
}
