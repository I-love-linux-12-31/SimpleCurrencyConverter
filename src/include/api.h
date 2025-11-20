#ifndef API_H
#define API_H

#include <time.h>

typedef struct {
    char name[128];
    double nominal;
    double value;
} Currency;

typedef struct {
    Currency *currencies;
    int count;
} CurrencyData;

CurrencyData* fetch_currency_data(struct tm *date);
void free_currency_data(CurrencyData *data);
double convert_currency(CurrencyData *data, const char *from, const char *to, double amount);
Currency* find_currency(CurrencyData *data, const char *name);

#endif
