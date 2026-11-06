# Backtest engine in C for testing trading strategies on historical equity data

## Reading data from a CSV file

For this project I downloaded a CSV file (`amzn_us_d.csv`) containing daily Amazon stock data with the following fields:

- Date
- Open price
- High price
- Low price
- Close price
- Trading volume

### Storing the data

First, I define the maximum number of rows to read and the maximum number of characters per line:

```c
#define MAX_RIGHE 10000   // max rows
#define MAXCHAR   1000    // max characters per line
```

Each row of the CSV is stored in a `Stock` struct, defined in `stock.h`, and all rows are kept in an array of these structs:

```c
//
struct Stock {
    char date[12];
    double open;
    double high;
    double low;
    double close;
    long volume;
};

struct Stock data[MAX_RIGHE];
//
```

The file is opened with `fopen`, and `fgets` reads it one line at a time into a buffer. Each line is then parsed with `sscanf`, which splits the comma-separated values into the matching struct fields:

```c
//
int parsed = sscanf(row, "%[^,],%lf,%lf,%lf,%lf,%ld", data[i].date, &data[i].open, &data[i].high, &data[i].low, &data[i].close, &data[i].volume);
//
`sscanf` returns the number of fields it successfully read. If a line doesn't contain all six values (for example the header row, or a malformed line), it gets skipped:

```c
//
if (parsed == 6) {
    i++;
}
//
```

When the loop ends, `i` holds the number of valid rows loaded, and the file is closed with `fclose`.

## Running a strategy

<!-- Describe the strategy here, e.g.:
For the first strategy I implemented a moving-average crossover: for each day I compute
the average closing price over a short window and a long window. When the short average
crosses above the long one, the engine buys; when it crosses below, it sells. -->

## Measuring the results

<!-- Describe what you compute at the end, e.g.:
At the end of the backtest the engine prints the final portfolio value, the total return,
and the number of trades, and compares the result with simply buying and holding the stock. -->

## Building and running

```bash
gcc -Wall -o backtest main.c
./backtest
```

<!-- Adjust to your actual file names / Makefile. -->

## Next steps

- Read the file size dynamically with `malloc`/`realloc` instead of a fixed `MAX_RIGHE`
- Add more strategies and let the user pick one from the command line
- Include transaction costs
- Compute risk metrics like volatility, Sharpe ratio and maximum drawdown
```


