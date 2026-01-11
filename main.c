#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "order.h"
#include "finance.h"

int main() {
    // Verileri dosyalardan yukle
    loadMenu();
    loadIncome();
    
    int choice;
    while(1) {
        printf("\n======================================\n");
        printf(" YEMEK SIPARIS VE DAGITIM SISTEMI \n");
        printf("======================================\n");
        printf("1. Menuye Yemek Ekle\n");
        printf("2. Menude Yemek Guncelle\n");
        printf("3. Menuden Yemek Sil\n");
        printf("4. Menuyu Listele\n");
        printf("5. Yeni Siparis Olustur\n");
        printf("6. Siparisi Hazirla (Mutfak -> Kurye)\n");
        printf("7. Siparisi Teslim Et (Kurye -> Tamamlandi)\n");
        printf("8. Siparis Durumlarini Gor\n");
        printf("9. Gunluk Gelir Raporu\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: addFood(); break;
            case 2: updateFood(); break;
            case 3: deleteFood(); break;
            case 4: listMenu(); break;
            case 5: addOrder(); break;
            case 6: processOrder(); break;
            case 7: deliverOrder(); break;
            case 8: listOrders(); break;
            case 9: printDailyIncome(); break;
            case 0: 
                printf("Cikis yapiliyor...\n");
                return 0;
            default: printf("Hatali secim!\n");
        }
    }
    return 0;
}
