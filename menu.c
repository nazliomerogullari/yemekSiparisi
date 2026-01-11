#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"

Food *head = NULL; // Bagli liste basi

void addFood() {
    Food *newFood = (Food*)malloc(sizeof(Food));
    printf("\n--- YEMEK EKLE ---\n");
    printf("Yemek ID: "); scanf("%d", &newFood->id);
    printf("Yemek Adi: "); scanf(" %[^\n]s", newFood->name); // Onceki hatayi duzelttigimiz yer
    printf("Fiyat: "); scanf("%f", &newFood->price);
    printf("Hazirlama Suresi (dk): "); scanf("%d", &newFood->prepTime);
    
    newFood->next = head;
    head = newFood;
    
    printf("Yemek basariyla eklendi!\n");
    saveMenu();
}

void listMenu() {
    Food *temp = head;
    printf("\n--- YEMEK MENUSU ---\n");
    printf("ID\tFiyat\tSure\tAd\n");
    printf("------------------------------------\n");
    while(temp != NULL) {
        printf("%d\t%.2f\t%d dk\t%s\n", temp->id, temp->price, temp->prepTime, temp->name);
        temp = temp->next;
    }
}

void deleteFood() {
    int id;
    printf("Silinecek Yemek ID: "); scanf("%d", &id);
    
    Food *temp = head;
    Food *prev = NULL;
    
    if(temp != NULL && temp->id == id) {
        head = temp->next;
        free(temp);
        printf("Yemek silindi.\n");
        saveMenu();
        return;
    }
    
    while(temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    
    if(temp == NULL) {
        printf("Yemek bulunamadi.\n");
        return;
    }
    
    prev->next = temp->next;
    free(temp);
    printf("Yemek silindi.\n");
    saveMenu();
}
void updateFood() {
    int id;
    printf("\n--- YEMEK GUNCELLEME ---");
    printf("\nGuncellenecek Yemek ID giriniz: ");
    scanf("%d", &id);

    Food *temp = head; // Listeyi en baþtan taramaya baþla
    while (temp != NULL) {
        if (temp->id == id) { // ID eþleþirse içeri gir
            printf("Su anki isim: %s\n", temp->name);
            printf("Yeni Yemek Adi: ");
            scanf(" %[^\n]s", temp->name); // Boþluklu isimleri okur
            
            printf("Yeni Fiyat: ");
            scanf("%f", &temp->price);
            
            printf("Yeni Hazirlanma Suresi (dk): ");
            scanf("%d", &temp->prepTime);

            saveMenu(); // Deðiþikliði dosyaya (menu.txt) kaydet
            printf("\nBasariyla guncellendi!\n");
            return;
        }
        temp = temp->next; // Bir sonraki düðüme geç
    }
    printf("\nHata: %d ID'li yemek bulunamadi.\n", id);
}

Food* findFood(int id) {
    Food *temp = head;
    while(temp != NULL) {
        if(temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

void saveMenu() {
    FILE *fp = fopen("menu.txt", "w");
    if(fp == NULL) return;
    Food *temp = head;
    while(temp != NULL) {
        fprintf(fp, "%d;%f;%d;%s\n", temp->id, temp->price, temp->prepTime, temp->name);
        temp = temp->next;
    }
    fclose(fp);
}

void loadMenu() {
    FILE *fp = fopen("menu.txt", "r");
    if(fp == NULL) return;
    
    while(!feof(fp)) {
        Food *newFood = (Food*)malloc(sizeof(Food));
        if(fscanf(fp, "%d;%f;%d;%[^\n]\n", &newFood->id, &newFood->price, &newFood->prepTime, newFood->name) == 4) {
             newFood->next = head;
             head = newFood;
        } else {
            free(newFood);
        }
    }
    fclose(fp);
}
