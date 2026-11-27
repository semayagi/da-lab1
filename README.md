# 1-я лабораторная по предмету "Дискретный анализ", 3 семестр
Для выполнения работы взят шаблон: https://github.com/toshunster/MAI-da/tree/master/report_pattern.

## Сборка словаря

```sh
make program
./dictionary
```

Программа читает команды до конца стандартного ввода. Поддерживаются `+ key value`,
`- key`, поиск по строке с ключом, а также `! Save path` и `! Load path`.

Отчёт собирается командой `make pdf` при установленном `pdflatex`.
