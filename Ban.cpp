// [TV4 - nhanh feature/nhahang]
#include "Ban.h"

Ban::Ban(int so) : so(so), dangMo(false), don(so) {}
int Ban::getSo() const { return so; }
bool Ban::isDangMo() const { return dangMo; }
void Ban::mo() { dangMo = true; don.lamMoi(); }
void Ban::dong() { dangMo = false; }
DonGoi& Ban::getDon() { return don; }
const DonGoi& Ban::getDon() const { return don; }
