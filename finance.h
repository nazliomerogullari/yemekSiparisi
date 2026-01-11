#ifndef FINANCE_H
#define FINANCE_H
#include "common.h"

void pushIncome(int orderID, float amount, char *date);
void printDailyIncome();
void saveIncome();
void loadIncome();

#endif
