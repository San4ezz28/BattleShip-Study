# BattleShip-Study

Учебный проект: игра «Морской бой» на C++. Цель — не только написать игру, но и по ходу изучить язык:
основы, классы, контейнеры STL, алгоритмы, ООП, тесты и графику (SFML).

- План этапов и чек-лист: [docs/PLAN.md](docs/PLAN.md)
- Карточки заданий по этапам: [docs/stages/](docs/stages/)

## Установка окружения (Windows)

Ставится один раз. Делай по порядку.

1. **Git** — <https://git-scm.com/download/win>. Все настройки установщика можно оставить по умолчанию.
   После установки один раз представься гиту (в терминале):
   ```
   git config --global user.name "Твоё Имя"
   git config --global user.email "твоя@почта"
   ```
2. **Компилятор MSVC** — скачай «Build Tools for Visual Studio 2022» с
   <https://visualstudio.microsoft.com/ru/downloads/> (раздел «Инструменты для Visual Studio»).
   В установщике отметь галочку **«Разработка классических приложений на C++»** и нажми «Установить».
   Это сам компилятор C++, без него ничего собираться не будет.
3. **CMake** — <https://cmake.org/download/> (Windows x64 Installer).
   В установщике выбери **«Add CMake to the system PATH»**.
4. **VS Code** — <https://code.visualstudio.com>.
5. Перезагрузи компьютер (чтобы все программы увидели новый PATH).

Проверка: открой новый терминал (`Win + R` → `cmd`) и выполни
```
git --version
cmake --version
```
Обе команды должны напечатать версию, а не «не является внутренней или внешней командой».

## Получение проекта

```
cd /d "D:\My projects"
git clone https://github.com/San4ezz28/BattleShip-Study.git BattleShip_Study
```

Затем в VS Code: **File → Open Folder** → `D:\My projects\BattleShip_Study`.

VS Code предложит установить рекомендованные расширения (**C/C++** и **CMake Tools**) — соглашайся.
Если не предложил: вкладка Extensions (`Ctrl+Shift+X`), найди и установи их вручную.

## Сборка и запуск в VS Code

При первом открытии CMake Tools спрашивает про Kit. Слово Kit здесь означает выбранный компилятор. Выбери `Visual Studio Build Tools 2026 Release - amd64`. Если вопрос не появился, нажми `Ctrl+Shift+P` и выполни `CMake: Select a Kit`. Год в названии совпадает с установленными Build Tools.

`F7` только собирает программу. Команда называется `CMake: Build`. Расширение сначала сохраняет открытые файлы. CMake читает `CMakeLists.txt` и готовит папку `build/` под выбранный Kit. Компилятор MSVC компилирует `src/console/main.cpp`. Линкер записывает результат в `build/Debug/battleship_console.exe`. В панели Output должна появиться строка `Build finished with exit code 0`. Текст ошибки компилятора появляется там же. Пока этой строки нет, нового exe нет.

`Shift+F5` запускает этот exe под отладчиком, если отладка ещё не идёт. Команда называется `CMake: Debug`. Перед запуском расширение собирает проект ещё раз, если исходники новее exe. Отладчик загружает `battleship_console.exe`. В Debug Console сначала идут строки `Loaded ...dll`. Это список библиотек, которые Windows подключила к процессу. Затем печатается вывод программы. Сейчас `main.cpp` печатает поле 10 на 10. Столбцы подписаны от A до J, строки от 1 до 10. В клетках A1 и B5 стоит `#`. В остальных клетках стоит точка. В конце стоит `exited with code 0`. Код `0` означает, что `main` дошёл до `return 0`. Точку останова ставят кликом слева от номера строки. Пока программа стоит на точке, `F10` выполняет следующую строку. `F11` заходит внутрь функции. `F5` продолжает выполнение до следующей точки или до конца. Повторное `Shift+F5` во время такой паузы останавливает отладку.

`Ctrl+Shift+F5` запускает тот же exe без отладчика. Команда называется `CMake: Run Without Debugging`. Точки останова не срабатывают. Вывод программы идёт в терминал.

Папка `build/` в `.gitignore`. Её не коммитят.

## Сборка из терминала (если нужно)

Запускай команды из корня проекта. В этой папке лежит `CMakeLists.txt`.

```
cmake -S . -B build
```

`cmake -S . -B build` запускает программу CMake. Флаг `-S .` задаёт папку с исходниками. CMake читает в ней `CMakeLists.txt`. Флаг `-B build` задаёт папку, куда CMake записывает файлы проекта Visual Studio. CMake выбирает генератор `Visual Studio 18 2026`. Генератор готовит проект для компилятора MSVC. В VS Code этот компилятор называется Kit `Visual Studio Build Tools 2026 Release - amd64`. Следующая команда компилирует `src/console/main.cpp`.

```
cmake --build build
```

`cmake --build build` запускает программу CMake. CMake вызывает MSBuild. MSBuild запускает компилятор MSVC `cl.exe` для `src/console/main.cpp`. `CMakeLists.txt` задаёт стандарт C++17. Для MSVC `CMakeLists.txt` задаёт флаги `/W4`, `/utf-8` и `/permissive-`. Линкер `link.exe` записывает `build\Debug\battleship_console.exe`. Без флага `--config` MSBuild собирает конфигурацию Debug.

```
build\Debug\battleship_console.exe
```

Терминал запускает `build\Debug\battleship_console.exe`. Windows загружает этот exe. Отладчик не подключается. Вывод программы идёт в этот терминал. Печатается то же поле, что и при запуске из VS Code.

## Структура

```
CMakeLists.txt      описание сборки
src/console/        консольная версия игры
src/core/           (появится на этапе 3) логика игры без ввода/вывода
src/gui/            (этап 8) графическая версия на SFML
tests/              (этап 7) тесты
docs/               план и карточки заданий
```
