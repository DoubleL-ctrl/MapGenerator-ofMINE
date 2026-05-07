# MapGenerator

Fantasy World Map Generator — процедурный генератор карт вымышленных вселенных.

![C](https://img.shields.io/badge/C-C11-blue)
![Platform](https://img.shields.io/badge/Platform-Linux-green)
![License](https://img.shields.io/badge/License-MIT-yellow)

## Возможности

- **Процедурная генерация мира**: континенты, биомы, реки, горы
- **Политическая система**: страны, провинции, города
- **Религии и культуры**: с конфессиями и распределением
- **Историческая симуляция**: события, герои, легенды
- **Фэнтези-элементы**: руины, аномалии, логова
- **20 рас** из TES и D&D
- **Интерактивный UI** на SDL2
- **Экспорт карт** в различные форматы

## Сборка

### Зависимости (Fedora):

```bash
sudo dnf install gcc make SDL2-devel SDL2_ttf-devel cairo-devel sqlite-devel jansson-devel
```

### Компиляция:

```bash
git clone <repo-url>
cd mapgen
make clean && make
```

### Запуск:

```bash
./bin/mapgenerator
```

## Управление

| Клавиша | Действие |
|---------|----------|
| 1-6 | Переключение вкладок |
| Ctrl+G | Генерация мира |
| Ctrl+H | Симуляция истории |
| ESC | Выход |

## Вкладки

1. **Projects** — управление проектами
2. **Generation** — настройки генерации
3. **Simulation** — настройки симуляции
4. **Map View** — просмотр карты
5. **Lorebook** — wiki мира
6. **Export** — экспорт карты

## Расы

- **TES**: Altmer, Argonian, Bosmer, Breton, Dunmer, Imperial, Khajiit, Nord, Orsimer, Redguard
- **D&D**: Dragonborn, Drow, Dwarf, Elf, Gnome, Half-Elf, Half-Orc, Halfling, Human, Tiefling

## Архитектура

```
src/
├── core/        # Ядро (память, логирование, шум Перлина)
├── world/       # Модель мира
├── generation/   # Процедурная генерация
├── names/       # Генератор имён
├── db/          # SQLite
├── ui/          # Пользовательский интерфейс
├── export/      # Экспорт
├── lorebook/    # Wiki-система
├── timeline/    # Хронология
└── render/     # Рендеринг
```

## Лицензия

MIT License — свободное использование.

## Авторы

Разработано с использованием C11, SDL2, SQLite3.
# MapGenerator-ofMINE
# MapGenerator-ofMINE
