#ifndef STOCK_H // FIX: include guard (prima c'era #define stock .h)
#define STOCK_H

#include <stdio.h>
#define MAX_RIGHE 10000

// defining a struct that's gonna hold all the values from the csv
struct Stock {
  char date[12];
  double open;
  double high;
  double low;
  double close;
  long volume;
};

double sma_calculator(struct Stock t[MAX_RIGHE], int days, int k) {
  double sum_closevalues = 0;
  double sam;
  for (int i = 0; i < days; i++) {
    sum_closevalues += t[k - i].close;
  }
  sam = sum_closevalues / days;
  return sam;
}

// calculating actual profit
// FIX: solo commissione percentuale sul prezzo, il costo fisso va sul capitale
// (nel main)
double transaction_cost(double pTheory, double c, int position) {
  double pReal = 0;
  if (position == 1) {
    pReal = pTheory * (1 + c / 100.0);
  } else if (position == -1) {
    pReal = pTheory * (1 - c / 100.0);
  }
  return pReal;
}

// calculating yield
double trading_yield(double pBuy, double pSell, int position) {
  double yield = 0.0;
  if (position == 1) {
    yield = (pSell - pBuy) / pBuy; // calculating yield from a long position
  } else if (position == -1) {
    yield = (pSell - pBuy) / pSell; // calculating yield from a short position
  }
  return yield;
}

double performance(double initial_capital, double end_capital) {
  double performance = 0.0;
  performance = ((end_capital - initial_capital) / initial_capital) * 100;
  return performance;
}

#endif
