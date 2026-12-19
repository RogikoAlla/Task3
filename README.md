# Задание №3: генетический алгоритм и игра «Жизнь»

Вариант 3: случайная селекция S1, одноточечное скрещивание C1, мутация M3 (реверс хвоста). Ограничение учитывается штрафом.

## Сборка

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=C:/mingw64/bin/g++.exe
cmake --build build
```

## Проверки

```powershell
.\build\test_life.exe
.\build\test_survival.exe
.\build\test_ga.exe
```

## Один запуск

```powershell
.\build\ga_life.exe --series 0 --run 1 --outdir results
```

Программа печатает критерий лучшего корректного решения и сохраняет:

- `results/series_0_run_1_sol.txt`
- `results/series_0_run_1_sol_after100.txt`

Для отладки можно уменьшить поле:

```powershell
.\build\ga_life.exe --series 0 --run 1 --width 10 --height 10 --steps 8 --population 20 --stagnation 5 --outdir results_debug
```

## Исследование

```powershell
.\scripts\run_research.ps1
python .\scripts\plot_results.py
```

Одна серия:

```powershell
.\scripts\run_series.ps1 -Series 3
```

## Визуализатор

```powershell
.\build\life_vis.exe .\results\series_0_run_1_sol.txt
```

Архитектурные решения записаны в `docs/adr.md`. Краткий отчёт по исследованию — в `docs/report.md`.
