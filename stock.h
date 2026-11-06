#ifndef STOCK_H
#define STOCK_H
#include <stdio.h>

#define MAX_RIGHE 10000

struct Stock {
  char date[12];
  double open;
  double high;
  double low;
  double close;
  long volume;
};

double sma_calculator(struct Stock t[MAX_RIGHE], int days, int k);
double transaction_cost(double pTheory, double c, int position);
double trading_yield(double pBuy, double pSell, int position);
double performance(double initial_capital, double end_capital);
#endif
