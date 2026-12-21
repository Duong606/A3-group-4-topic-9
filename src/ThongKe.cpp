// [TV5 - nhanh feature/thanhtoan-docs]
#include "ThongKe.h"
#include <algorithm>
#include <iostream>
using namespace std;

static bool nhieuHon(const pair<string, int>& a, const pair<string, int>& b) {
    return a.second > b.second;
}

void ThongKe::ghiNhan(const DonGoi& don) {
    for (int i = 0; i < don.soMuc(); i++) {
        const MucMon& m = don.getMuc(i);
        string ten = m.mon->getTen();
        bool thay = false;
        for (size_t j = 0; j < ds.size(); j++) {
            if (ds[j].first == ten) { ds[j].second += m.soLuong; thay = true; break; }
        }
        if (!thay) ds.push_back(make_pair(ten, m.soLuong));
    }
}

void ThongKe::hienThi() const {
    if (ds.empty()) {
        cout << "Chua co mon nao duoc ban (chi tinh cac don da thanh toan).\n";
        return;
    }
    vector<pair<string, int> > tam = ds;
    stable_sort(tam.begin(), tam.end(), nhieuHon);
    cout << "=== MON BAN CHAY ===\n";
    for (size_t i = 0; i < tam.size(); i++)
        cout << (i + 1) << ". " << tam[i].first << " - " << tam[i].second << " phan\n";
}
