# NumGradDescCLI

Открой PowerShell в папке с `NumGradDescCLI.exe`, например в `x64/Release`.

```powershell
.\NumGradDescCLI.exe <функция> <метод> <X> <Y> [параметры]
```

- Функция — `rosenbrock`, `sphere` или `linear`.
- Метод — `gradient` (градиентный спуск) или `random` (случайный поиск).
- X и Y — координаты начальной точки через пробел.

### Примеры

```powershell
.\NumGradDescCLI.exe rosenbrock gradient 3 -4
.\NumGradDescCLI.exe sphere random 5 -7 --iterations 50000
.\NumGradDescCLI.exe linear gradient 0 0 --coeff 2 -3 --bounds -2 5 -4 3
```

### Дополнительные параметры

Если параметр пропустить, программа возьмёт значение по умолчанию.

| Параметр | Что задаёт |
|---|---|
| `--bounds xmin xmax ymin ymax` | Границы области |
| `--iterations N` | Максимальное число итераций |
| `--ftol E` | Точность по функции |
| `--xtol E` | Точность по координатам |
| `--coeff a b` | Коэффициенты функции `linear` (`a*x + b*y`) |
| `--step S` | Максимальный шаг для `gradient` |
| `--precision E` | Точность поиска Фибоначчи для `gradient` |
| `--h H` | Шаг дифференцирования для `gradient` |
| `--probability P` | Вероятность локального поиска для `random` |
| `--radius R` | Радиус локального поиска для `random` |
| `--seed N` | Начальное значение генератора случайных чисел для `random` |

Справка — `.\NumGradDescCLI.exe --help`.
