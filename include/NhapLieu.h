// [TV1 - nhanh feature/menu] Cac ham nhap an toan, dung chung cho ca nhom
#ifndef NHAPLIEU_H
#define NHAPLIEU_H
#include <string>

namespace NhapLieu {
    // Doc 1 so nguyen trong [tu, den]. Nhap chu / rong / ngoai pham vi -> bao loi va hoi lai.
    // (Neu dau vao het du lieu - EOF - ham tra ve 'tu' de khong lap vo han.)
    int docSoNguyen(const std::string& loiNhac, int tu, int den);
    // Doc 1 dong, cat khoang trang 2 dau. Neu !choPhepRong thi hoi lai den khi co chu.
    std::string docDong(const std::string& loiNhac, bool choPhepRong);
    std::string soSangChuoi(int n);
    std::string dinhDangTien(double x);   // 1500000 -> "1.500.000 VND"
}

#endif
