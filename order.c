#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "order.h"
#include "menu.h"    // Fiyat bilgisi icin
#include "finance.h" // Gelir eklemek icin

// KUYRUK 1: Hazirlanmayi Bekleyenler
Order *pendingFront = NULL;
Order *pendingRear = NULL;

// KUYRUK 2: Teslim Edilmeyi Bekleyenler
Order *deliveryFront = NULL;
Order *deliveryRear = NULL;

void addOrder() {
    int foodID;
    listMenu(); // Kullanici menuyu gorsun
    
    printf("\nSiparis verilecek Yemek ID: "); scanf("%d", &foodID);
    Food *f = findFood(foodID);
    if(f == NULL) {
        printf("Gecersiz Yemek ID!\n");
        return;
    }
    
    Order *newOrder = (Order*)malloc(sizeof(Order));
    newOrder->foodID = foodID;
    printf("Siparis ID: "); scanf("%d", &newOrder->orderID);
    printf("Musteri Adi: "); scanf(" %[^\n]s", newOrder->customerName);
    printf("Telefon: "); scanf(" %[^\n]s", newOrder->phone);
    printf("Adres: "); scanf(" %[^\n]s", newOrder->address);
    newOrder->next = NULL;
    
    // Kuyruga Ekle (Enqueue - Pending)
    if(pendingRear == NULL) {
        pendingFront = pendingRear = newOrder;
    } else {
        pendingRear->next = newOrder;
        pendingRear = newOrder;
    }
    printf("Siparis alindi, hazirlanma kuyruguna eklendi.\n");
}

void processOrder() {
    // Hazirlanma kuyruðundan (Pending) cikar, Teslimat (Delivery) kuyruguna ekle
    if(pendingFront == NULL) {
        printf("Hazirlanacak siparis yok.\n");
        return;
    }
    
    Order *temp = pendingFront;
    pendingFront = pendingFront->next;
    
    if(pendingFront == NULL) pendingRear = NULL;
    
    // Teslimat Kuyruguna Ekle
    temp->next = NULL; 
    if(deliveryRear == NULL) {
        deliveryFront = deliveryRear = temp;
    } else {
        deliveryRear->next = temp;
        deliveryRear = temp;
    }
    
    printf("Siparis hazirlandi ve kuryeye teslim edildi (Teslimat kuyrugunda).\n");
}

void deliverOrder() {
    // Teslimat kuyruðundan cikar, Parayi kasaya (Stack) at
    if(deliveryFront == NULL) {
        printf("Teslim edilecek siparis yok.\n");
        return;
    }
    
    Order *temp = deliveryFront;
    deliveryFront = deliveryFront->next;
    if(deliveryFront == NULL) deliveryRear = NULL;
    
    // Odeme tutarini bul
    Food *f = findFood(temp->foodID);
    float price = (f != NULL) ? f->price : 0.0;
    
    // Gelir Yiginina Ekle (Stack Push)
    char today[20];
    printf("Bugunun Tarihi (Gun.Ay.Yil): "); scanf("%s", today);
    pushIncome(temp->orderID, price, today);
    
    printf("Siparis teslim edildi. Ucret (%.2f TL) kasaya eklendi.\n", price);
    free(temp); // Siparis bellekten silindi
}

void listOrders() {
    Order *temp = pendingFront;
    printf("\n--- HAZIRLANAN SIPARISLER ---\n");
    while(temp != NULL) {
        printf("Siparis ID: %d - Musteri: %s\n", temp->orderID, temp->customerName);
        temp = temp->next;
    }
    
    temp = deliveryFront;
    printf("\n--- DAGITIMDAKI SIPARISLER ---\n");
    while(temp != NULL) {
        printf("Siparis ID: %d - Musteri: %s (Adres: %s)\n", temp->orderID, temp->customerName, temp->address);
        temp = temp->next;
    }
}
