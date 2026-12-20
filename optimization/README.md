# NumGradDescCLI

Запуск из папки с бинарником (например, `x64/Release`):

```bash
./NumGradDescCLI <rosenbrock|sphere|linear> <gradient|random> <X> <Y> [опции]
```

**Примеры:**
```bash
./NumGradDescCLI rosenbrock gradient 3 -4
./NumGradDescCLI sphere random 5 -7 --iterations 50000
./NumGradDescCLI linear gradient 0 0 --coeff 2 -3 --bounds -2 5 -4 3
```

**Опции (необязательные):**
- `--bounds xmin xmax ymin ymax` — границы области
- `--iterations N` — макс. итераций
- `--ftol E` / `--xtol E` — точность по функции / координатам
- `--coeff a b` — коэффициенты `a*x + b*y` для `linear`
- `gradient`: `--step S` (макс. шаг), `--precision E` (точность Фибоначчи), `--h H` (шаг дифф.)
- `random`: `--probability P` (вероятность), `--radius R` (радиус), `--seed N` (сид)

Справка: `./NumGradDescCLI --help`