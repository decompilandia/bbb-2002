#ifndef BBB_SHOP_H
#define BBB_SHOP_H

#include <stdbool.h>
#include <stddef.h>

bool shop_init(int starting_estalecas);
void shop_shutdown(void);
int shop_balance(void);
bool shop_earn(int amount);
int shop_item_count(void);
const char *shop_item_name(int item);
int shop_item_price(int item);
float shop_item_hunger(int item);
bool shop_can_afford(int item);
bool shop_buy(int item);
int shop_inventory(int item);
bool shop_consume(int item, float *hunger_out);

#endif
