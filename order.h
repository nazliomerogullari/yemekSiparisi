#ifndef ORDER_H
#define ORDER_H
#include "common.h"

void addOrder();     // Siparis ver (Pending Kuyruguna ekle)
void processOrder(); // Hazirlandi (Pending'den cikar, Delivery'ye ekle)
void deliverOrder(); // Teslim et (Delivery'den cikar, Stack'e at)
void listOrders();   // Bekleyen siparisleri listele
void loadOrders();   // (Opsiyonel: Program acilinca yukleme)

#endif
