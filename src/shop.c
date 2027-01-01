#include "shop.h"

#define SHOP_ITEM_COUNT 6

typedef struct {
    const char *name;
    int price;
    float hunger;
} ShopItem;

static const ShopItem shop_items[SHOP_ITEM_COUNT] = {
    { "Arroz", 3, 8.0f },
    { "Feijao", 4, 10.0f },
    { "Pao", 2, 5.0f },
    { "Leite", 5, 7.0f },
    { "Carne", 8, 15.0f },
    { "Fruta", 3, 6.0f }
};

static int shop_balance_value = 0;
static int shop_inventory_counts[SHOP_ITEM_COUNT] = { 0 };

static int shop_is_valid_item(int item) {
    return item >= 0 && item < SHOP_ITEM_COUNT;
}

bool shop_init(int starting_estalecas) {
    int i;

    if (starting_estalecas < 0) {
        starting_estalecas = 0;
    }

    shop_balance_value = starting_estalecas;
    for (i = 0; i < SHOP_ITEM_COUNT; ++i) {
        shop_inventory_counts[i] = 0;
    }

    return true;
}

void shop_shutdown(void) {
    int i;

    shop_balance_value = 0;
    for (i = 0; i < SHOP_ITEM_COUNT; ++i) {
        shop_inventory_counts[i] = 0;
    }
}

int shop_balance(void) {
    return shop_balance_value;
}

bool shop_earn(int amount) {
    if (amount <= 0) {
        return false;
    }

    shop_balance_value += amount;
    return true;
}

int shop_item_count(void) {
    return SHOP_ITEM_COUNT;
}

const char *shop_item_name(int item) {
    if (!shop_is_valid_item(item)) {
        return NULL;
    }

    return shop_items[item].name;
}

int shop_item_price(int item) {
    if (!shop_is_valid_item(item)) {
        return -1;
    }

    return shop_items[item].price;
}

float shop_item_hunger(int item) {
    if (!shop_is_valid_item(item)) {
        return -1.0f;
    }

    return shop_items[item].hunger;
}

bool shop_can_afford(int item) {
    if (!shop_is_valid_item(item)) {
        return false;
    }

    return shop_balance_value >= shop_items[item].price;
}

bool shop_buy(int item) {
    if (!shop_is_valid_item(item)) {
        return false;
    }

    if (shop_balance_value < shop_items[item].price) {
        return false;
    }

    shop_balance_value -= shop_items[item].price;
    shop_inventory_counts[item]++;
    return true;
}

int shop_inventory(int item) {
    if (!shop_is_valid_item(item)) {
        return -1;
    }

    return shop_inventory_counts[item];
}

bool shop_consume(int item, float *hunger_out) {
    if (!shop_is_valid_item(item)) {
        return false;
    }

    if (shop_inventory_counts[item] <= 0) {
        return false;
    }

    shop_inventory_counts[item]--;
    if (hunger_out != NULL) {
        *hunger_out = shop_items[item].hunger;
    }

    return true;
}
