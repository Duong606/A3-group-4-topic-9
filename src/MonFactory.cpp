// [TV2 - nhanh feature/mon]
#include "MonFactory.h"
#include "MonAn.h"
#include "DoUong.h"
#include <cstddef>

int MonFactory::soMon() { return 11; }

Mon* MonFactory::taoMon(int ma) {
    switch (ma) {
        case 1:  return new MonAn("Goi cuon", 35000, 8, "BepLanh");
        case 2:  return new MonAn("Salad tron", 40000, 6, "BepLanh");
        case 3:  return new MonAn("Pho bo", 50000, 10);
        case 4:  return new MonAn("Com chien", 45000, 12);
        case 5:  return new MonNuong("Suon nuong", 90000, 15);
        case 6:  return new MonNuong("Ca nuong", 110000, 18);
        case 7:  return new MonNuongBBQ("Bo BBQ", 150000, 20);
        case 8:  return new MonNuongBBQ("Ga BBQ", 130000, 18);
        case 9:  return new DoUong("Tra da", 10000, 2);
        case 10: return new DoUong("Ca phe", 25000, 4);
        case 11: return new DoUong("Sinh to", 35000, 5);
        default: return NULL;
    }
}
