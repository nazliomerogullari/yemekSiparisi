#ifndef COMMON_H
#define COMMON_H

// YEMEK YAPISI (BAGLI LISTE ICIN)
typedef struct Food {
    int id;
    char name[50];
    float price;
    int prepTime; // Dakika
    struct Food *next;
} Food;

// SIPARIS YAPISI (KUYRUK ICIN)
typedef struct Order {
    int orderID;
    int foodID;
    char customerName[50];
    char phone[15];
    char address[100];
    struct Order *next;
} Order;

// GELIR YAPISI (YIGIN - STACK ICIN)
typedef struct Payment {
    int orderID;
    float amount;
    char date[20]; // Gun.Ay.Yil formati
    struct Payment *next;
} Payment;

#endif
