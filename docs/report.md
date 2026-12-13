# Исследование игрового движка Godot 4 для 2D-игры на C++
## 1. Цель исследования и сравнение вариантов
Цель — выбрать оптимальный способ разработки 2D пиксельной игры на **C++** и проверить связку движка с IDE на практике.

| Вариант | Поддержка 2D / Pixel Art | Работа с C++ | Плюсы | Минусы |
| :--- | :--- | :--- | :--- | :--- |
| **Godot 4 + GDExtension** | Отличная (`Sprite2D`, `TileMapLayer`, `Nearest`) | Официальная (`godot-cpp`, `.dll`) | Лёгкий (~100 МБ), бесплатный (MIT), стабильный, удобный UI и сцены | Нужна первичная настройка CMake и регистрация классов |
| **Godot 4 + Jenova** | Отличная | `.cpp` прямо в редакторе | Нет ручной обвязки `godot-cpp` | Сторонний проект, автоустановщик сейчас отключён разработчиками |
| **Qt (C++)** | Базовая (фреймворк для приложений) | Нативный C++ | Быстрый старт для UI-задач | Нет редактора уровней, спрайт-анимаций и игровых инструментов |
| **Unreal Engine** | Слабая (`Paper2D` устарел) | Нативный C++ | Мощный 3D-движок | Огромный вес (50+ ГБ), избыточен для 2D-квеста |

## 2. Выводы и практический результат

- **Итоговый выбор:** **Godot 4 + официальный C++ (GDExtension)** с разработкой кода в **CLion**.
- Godot 4 хорошо подходит для пиксель-арта: достаточно выставить фильтр текстур `Nearest`, чтобы спрайты оставались чёткими при масштабировании.
- **Проверено на практике:**
  - настроена связка **CLion + CMake (MinGW) + Godot 4.7**;
  - собран первый C++-класс **`MainMenu`**, унаследованный от `Control`;
  - собрана сцена главного меню с кнопками (**«ИГРАТЬ»** / **«ВЫХОД»**);
  - через сигналы `pressed()` привязаны C++-методы перехода на сцену карты (`res://map.tscn`) и выхода из игры (`quit()`).
  
<div style="page-break-before: always;"></div>

## 3. Инструкция для команды: настройка CLion + Godot 4 (Windows)

### Шаг 1. Клонирование шаблона
Убедитесь, что установлены **Git**, **Python 3**, **CLion** и **Godot 4**.

> **Важно:** путь к папке проекта не должен содержать русских букв и пробелов (например, `C:\godot`).

Откройте `cmd` и выполните:
```bat
mkdir C:\godot
cd /d C:\godot
git clone --recursive [https://github.com/godotengine/godot-cpp-template.git](https://github.com/godotengine/godot-cpp-template.git) icherisheher
```
*(Флаг `--recursive` обязателен — он скачивает подмодуль `godot-cpp`.)*

### Шаг 2. Настройка и сборка в CLion
1. В CLion откройте файл `CMakeLists.txt` → **Open as Project** → **Trust Project**, выберите встроенный тулчейн **MinGW**.
2. Откройте **Settings (`Ctrl + Alt + S`) → Build, Execution, Deployment → CMake**.
3. В поле **CMake options** пропишите два флага:
   ```text
   -DGODOTCPP_API_VERSION=4.3 -DGODOTCPP_USE_STATIC_CPP=OFF
   ```
4. Нажмите **Apply → OK**.
5. В верхней панели CLion переключите цель сборки с `generate_doc_source` на **`EXTENSION-NAME`** и нажмите **Build**. Первая сборка займёт 1–3 минуты, последующие — пару секунд.

### Шаг 3. Подключение DLL в Godot 4 (один раз)
1. Скопируйте 3 библиотеки MinGW из `<CLion>\bin\mingw\bin\` в `project\bin\windows\`:
   - `libgcc_s_seh-1.dll`
   - `libstdc++-6.dll`
   - `libwinpthread-1.dll`
2. Откройте **Godot 4** → **Import** → выберите `project/project.godot`.
3. Нажмите `F1` и найдите `ExampleClass` — если класс отображается и во вкладке **Вывод** нет ошибок, связка работает.

### Шаг 4. Как добавлять новые C++-скрипты (классы)


1. Создайте `.h` и `.cpp` в папке `src/`. Пример простого узла (`src/main_menu.cpp`):
   ```cpp
   #include "main_menu.h"
   #include <godot_cpp/classes/scene_tree.hpp>
   #include <godot_cpp/core/class_db.hpp>

   using namespace godot;

   void MainMenu::_bind_methods() {
       ClassDB::bind_method(D_METHOD("on_play_pressed"), &MainMenu::on_play_pressed);
       ClassDB::bind_method(D_METHOD("on_quit_pressed"), &MainMenu::on_quit_pressed);
   }

   void MainMenu::on_play_pressed() {
       get_tree()->change_scene_to_file("res://map.tscn");
   }

   void MainMenu::on_quit_pressed() {
       get_tree()->quit();
   }
   ```
   2. Зарегистрируйте класс в `src/register_types.cpp`:
   ```cpp
   GDREGISTER_CLASS(MainMenu);
   ```
3. Добавьте `.cpp` и `.h` в блок `target_sources(...)` в `CMakeLists.txt` и нажмите **Sync CMake Changes**.
4. **Закройте Godot**, нажмите **Build** в CLion и снова откройте Godot.
5. В дереве сцены Godot кликните правой кнопкой по узлу → **Изменить тип...** → выберите ваш C++-класс. Кнопки и события привязываются к методам класса во вкладке **Сигналы**.

   
*Примечание: при написании и оформлении этого ресерча я использовал ИИ.*
