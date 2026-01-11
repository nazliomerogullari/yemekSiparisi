#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "finance.h"

Payment *top = NULL; // Stack Pointer

void pushIncome(int orderID, float amount, char *date) {
    Payment *newPay = (Payment*)malloc(sizeof(Payment));
    newPay->orderID = orderID;
    newPay->amount = amount;
    strcpy(newPay->date, date);
    
    newPay->next = top;
    top = newPay;
    
    saveIncome(); // Her islemde kaydet
}

void printDailyIncome() {
    char targetDate[20];
    printf("Gelirini gormek istediginiz tarih (Gun.Ay.Yil): ");
    scanf("%s", targetDate);
    
    float total = 0.0;
    Payment *temp = top;
    
    printf("\n--- %s TARIHLI GELIR RAPORU ---\n", targetDate);
    while(temp != NULL) {
        if(strcmp(temp->date, targetDate) == 0) {
            printf("Siparis ID: %d -> %.2f TL\n", temp->orderID, temp->amount);
            total += temp->amount;
        }
        temp = temp->next;
    }
    printf("----------------------------------\n");
    printf("TOPLAM GELIR: %.2f TL\n", total);
}

void saveIncome() {
    FILE *fp = fopen("income.txt", "w");
    if(fp == NULL) return;
    Payment *temp = top;
    while(temp != NULL) {
        fprintf(fp, "%d;%f;%s\n", temp->orderID, temp->amount, temp->date);
        temp = temp->next;
    }
    fclose(fp);
}

void loadIncome() {
    FILE *fp = fopen("income.txt", "r");
    if(fp == NULL) return;
    
    while(!feof(fp)) {
        Payment *newPay = (Payment*)malloc(sizeof(Payment));
        if(fscanf(fp, "%d;%f;%s\n", &newPay->orderID, &newPay->amount, newPay->date) == 3) {
             newPay->next = top;
             top = newPay;
        } else {
            free(newPay);
        }
    }
    fclose(fp);
}
