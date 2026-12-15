Run `IO` from the `io` directory without arguments to read `data/input.tsv`.
Pass a different path as the first argument to check another case.

| File | Expected result |
| --- | --- |
| `input.tsv` | Three rows of tab-separated numbers |
| `sample.csv` | Two rows of comma-separated numbers |
| `bad_columns.csv` | Error on line 3: incorrect number of columns |
| `bad_number.tsv` | Error on line 2, column 2: invalid number |
| `empty_header.tsv` | Error: empty column name 2 |
