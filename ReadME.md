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
```


