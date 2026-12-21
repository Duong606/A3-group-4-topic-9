// [TV1 - nhanh feature/menu]
#include "NhapLieu.h"
#include <iostream>
#include <sstream>
#include <cctype>
using namespace std;

namespace NhapLieu {

static string catKhoangTrang(const string& s) {
    size_t dau = 0, cuoi = s.size();
    while (dau < cuoi && isspace((unsigned char)s[dau])) dau++;
    while (cuoi > dau && isspace((unsigned char)s[cuoi - 1])) cuoi--;
    return s.substr(dau, cuoi - dau);
}

string soSangChuoi(int n) {
    ostringstream os; os << n; return os.str();
}

string dinhDangTien(double x) {
    long v = (long)(x + 0.5);
    ostringstream os; os << v;
    string d = os.str(), kq;
    int dem = 0;
    for (int i = (int)d.size() - 1; i >= 0; i--) {
        kq = string(1, d[i]) + kq;
        if (++dem % 3 == 0 && i > 0) kq = "." + kq;
    }
    return kq + " VND";
}

int docSoNguyen(const string& loiNhac, int tu, int den) {
    string s;
    for (;;) {
        cout << loiNhac;
        if (!getline(cin, s)) { cin.clear(); return tu; }   // het du lieu vao
        s = catKhoangTrang(s);
        if (s.empty()) {
            cout << "[LOI] Khong duoc de trong, vui long nhap lai.\n";
            continue;
        }
        size_t i = (s[0] == '-') ? 1 : 0;
        bool hopLe = i < s.size();
        for (size_t j = i; j < s.size(); j++)
            if (!isdigit((unsigned char)s[j])) hopLe = false;
        if (!hopLe) {
            cout << "[LOI] Chi duoc nhap so nguyen (khong nhap chu hay ky tu khac).\n";
            continue;
        }
        if (s.size() - i > 9) {
            cout << "[LOI] So qua lon, vui long nhap so tu " << tu << " den " << den << ".\n";
            continue;
        }
        int v = 0;
        istringstream is(s);
        is >> v;
        if (v < tu || v > den) {
            cout << "[LOI] Gia tri phai tu " << tu << " den " << den << ".\n";
            continue;
        }
        return v;
    }
}

string docDong(const string& loiNhac, bool choPhepRong) {
    string s;
    for (;;) {
        cout << loiNhac;
        if (!getline(cin, s)) { cin.clear(); return ""; }
        s = catKhoangTrang(s);
        if (!s.empty() || choPhepRong) return s;
        cout << "[LOI] Khong duoc de trong, vui long nhap lai.\n";
    }
}

}  // namespace NhapLieu
