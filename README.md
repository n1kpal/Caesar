# CaesarCipher

Консольная утилита на **C++23** для шифрования, дешифрования и криптоанализа текста с помощью шифра Цезаря на Windows.

## Возможности

* **Шифрование (`encrypt`) и дешифрование (`decrypt`):** преобразование содержимого файла по заданному числовому ключу с сохранением результата в выходной файл.
* **Полный перебор (`bruteforce`):** вывод всех возможных вариантов расшифровки файла перебором ключей.
* **Автоматический взлом (`crack`):** автоматическое определение наиболее вероятного ключа и расшифровка текста без знания ключа.
* **Безопасная работа с файлами:** используется RAII-обёртка над WinAPI (`FileWrapper`) с поддержкой Unicode-путей.

## Структура проекта

```text
CaesarCipher/
├── data/
│   ├── input.txt           # Пример входного файла
├── include/                # Заголовочные файлы
│   ├── Caesar.hpp          # Объявление функций шифрования и взлома
│   └── File.hpp            # RAII-обёртка над файлами WinAPI
├── src/                    # Исходный код
│   ├── Caesar.cpp          # Реализация алгоритмов шифра Цезаря
│   ├── File.cpp            # Реализация работы с файлами
│   └── main.cpp            # Точка входа и разбор аргументов командной строки
└── .gitignore
```

## Сборка

### Требования
* **ОС:** Windows
* **Компилятор:** GCC (MSYS2 / MinGW) или MSVC с поддержкой **C++23**

### Компиляция через g++ (PowerShell / cmd)

Создайте папку `bin` (если её ещё нет) и скомпилируйте проект из корневой директории:

```bush
mkdir bin
g++ -std=c++23 -I .\include\ .\src\Caesar.cpp .\src\File.cpp .\src\main.cpp -o .\bin\main.exe
```

## Использование

Программа запускается из командной строки с указанием режима работы и необходимых аргументов:

```bush
.\bin\main.exe <режим> [аргументы...]
```

### Доступные режимы

1. **Шифрование файла (`encrypt`)**
   ```bush
   .\bin\main.exe encrypt <key> <input_path> <output_path>
   ```
   *Пример:*
   ```bush
   .\bin\main.exe encrypt 3 data/input.txt data/output.txt
   ```

2. **Дешифрование файла (`decrypt`)**
   ```bush
   .\bin\main.exe decrypt <key> <input_path> <output_path>
   ```
   *Пример:*
   ```bush
   .\bin\main.exe decrypt 3 data/output.txt data/input.txt
   ```

3. **Перебор всех ключей (`bruteforce`)**
   ```bush
   .\bin\main.exe bruteforce <input_path>
   ```
   *Пример:*
   ```bush
   .\bin\main.exe bruteforce data/output.txt
   ```

4. **Автоматический взлом (`crack`)**
   ```bush
   .\bin\main.exe crack <input_path>
   ```
   *Пример:*
   ```bush
   .\bin\main.exe crack data/output.txt
   ```
