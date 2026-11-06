#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAXCHAR 1000
#define MAX_RIGHE 10000
#include "stock.h"

int main() {
  FILE *fp; // fp is a pointer to a file

  char row[MAXCHAR];

  fp = fopen("amzn_us_d.csv", "r");
  if (fp == NULL) {
    printf("Errore: Impossibile aprire il file CSV.\n");
    return 1;
  }

  struct Stock data[MAX_RIGHE]; // verifying that every data has been read in
  int i = 0;

  // Salta la prima riga di intestazione del CSV se presente
  fgets(row, MAXCHAR, fp);

  while (feof(fp) != true) {
    // reads a row of the file of MAXCHAR characters
    if (fgets(row, MAXCHAR, fp) == NULL)
      break; // saves the row in row

    // defining my type of structure a correct way
    int parsed =
        sscanf(row, "%[^,],%lf,%lf,%lf,%lf,%ld", data[i].date, &data[i].open,
               &data[i].high, &data[i].low, &data[i].close, &data[i].volume);

    // SAYING HOW THE CSV IS STRUCTURED
    if (parsed == 6) {
      i++;
      if (i >= MAX_RIGHE)
        break; // Protezione buffer overflow
    }
  }
  fclose(fp);

  int days_sma;
  printf("For how many days do you wanna calculate the sma: ");
  scanf("%d", &days_sma);

  int position = 0;
  double pTheory = 0.0;
  double pBuy = 0.0;
  double pSell = 0.0;

  double c;
  printf("What's the commission percentage: ");
  scanf("%lf", &c);

  int operation_cost;
  printf("What's the operation cost: ");
  scanf("%d", &operation_cost);

  double initial_capital;
  printf("What is the initial capital: ");
  scanf("%lf", &initial_capital);

  // Inizializzazione della gestione corretta e progressiva del denaro composto
  double capitale_corrente = initial_capital;
  double daily_capital = initial_capital;

  // Il ciclo parte in sicurezza da days_sma + 1 per non andare in indici
  // negativi
  for (int j = days_sma + 1; j < i; j++) {
    // calculate sma so that we can confront it
    double today_sma = sma_calculator(data, days_sma, j);
    double yesterday_sma = sma_calculator(data, days_sma, j - 1);

    // extracting the closing price relative to their daily sma
    double today_price = data[j].close;
    double yesterday_price = data[j - 1].close;

    // checking weather the market has a bullish or bearish trend
    if (yesterday_price < yesterday_sma && today_sma < today_price &&
        position == 0) {
      pTheory = data[j].close; // saving bullish trend stock closing value
      position = 1;
      pBuy = transaction_cost(data[j].close, c, position);
      capitale_corrente -= operation_cost; // FIX: costo fisso di apertura
    }
    // checking when to Sell in a long position
    else if (yesterday_sma < yesterday_price && today_price < today_sma &&
             position == 1) {
      pSell =
          transaction_cost(data[j].close, c, -1); // -1 per simulare la vendita
      double yield =
          trading_yield(pBuy, pSell, 1); // Forza 1 per usare la formula Long

      // Calcolo progressivo composto dell'investimento reale
      // FIX: costo fisso di chiusura tolto dal capitale
      capitale_corrente = capitale_corrente * (1 + yield) - operation_cost;

      printf(
          "-----\nTrade Long Closed! Yield: %.2f%%\nCapitale Attuale: %.2f \n",
          yield * 100.0, capitale_corrente);

      // FIX: stesso segnale ribassista, apri subito lo short
      pTheory = data[j].close;
      position = -1;
      pSell = transaction_cost(data[j].close, c, position);
      capitale_corrente -= operation_cost;
    } else if (yesterday_sma < yesterday_price && today_price < today_sma &&
               position == 0) {
      pTheory = data[j].close; // saving bearish trend stcok closing value
      position = -1;
      pSell = transaction_cost(data[j].close, c, position);
      capitale_corrente -= operation_cost; // FIX: costo fisso di apertura
    }
    // checking when to BUY in a SHORT position
    else if (yesterday_price < yesterday_sma && today_sma < today_price &&
             position == -1) {
      pBuy =
          transaction_cost(data[j].close, c, 1); // 1 per simulare il riacquisto
      double yield =
          trading_yield(pBuy, pSell, -1); // Forza -1 per usare la formula Short

      // Calcolo progressivo composto dell'investimento reale
      // FIX: costo fisso di chiusura tolto dal capitale
      capitale_corrente = capitale_corrente * (1 + yield) - operation_cost;

      printf(
          "-----\nTrade Short Closed! Yield: %.2f%%\nCapitale Attuale: %.2f \n",
          yield * 100.0, capitale_corrente);

      // FIX: stesso segnale rialzista, apri subito il long
      pTheory = data[j].close;
      position = 1;
      pBuy = transaction_cost(data[j].close, c, position);
      capitale_corrente -= operation_cost;
    }

    // ====================================================================
    // FINE GIORNATA: Calcolo della Daily Yield Curve (Eseguito OGNI GIORNO j)
    // ====================================================================
    if (position == 1) {
      daily_capital = capitale_corrente * (data[j].close / pBuy);
    } else if (position == -1) {
      // FIX: formula dello short coerente con trading_yield
      daily_capital = capitale_corrente * (1 + (pSell - data[j].close) / pSell);
    } else {
      daily_capital = capitale_corrente;
    }

    // Calcolo della resa percentuale del portafoglio di oggi rispetto alla
    // partenza
    double daily_yield =
        ((daily_capital - initial_capital) / initial_capital) * 100.0;

    // Puoi decommentare la riga sotto se vuoi spiare la curva scorrere giorno
    // per giorno: printf("[%s] Capitale Virtuale: %.2f | Resa Giornaliera:
    // %.2f%%\n", data[j].date, daily_capital, daily_yield);
  }

  // Il summary finale usa il capitale_corrente consolidato alla fine di tutta
  // la storia
  printf("\n\nFinal summary of all transactions (ROI): %.2f %%\n",
         performance(initial_capital, capitale_corrente));

  return 0;
}
