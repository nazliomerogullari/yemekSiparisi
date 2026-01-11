#ifndef MENU_H
#define MENU_H
#include "common.h"

void addFood();
void listMenu();
void deleteFood();
Food* findFood(int id); // Siparis verirken fiyata ulasmak icin lazim
void saveMenu();
void loadMenu();
void updateFood();

#endif
