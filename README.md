# Twin Relay — PSP homebrew

**Twin Relay 0.2 — Station Cut** is an independent sci-fi co-operative puzzle platformer for Sony PSP. Atlas is a heavy engineering robot; Volt is a nimble scout. Restore 18 relays across three decks of an abandoned orbital station to return home.

- 18 levels, three distinct industrial environments, one or two gates per level, alternating robot roles, raised platforms, gaps and electrical hazards.
- Two control schemes: simultaneous dual controls or solo switching. Interpolated movement, animated original pixel-art robots, thematic environments and an animated interface.
- Three medals per level (finish, beat the par time, collect all three data cores), best times, persistent unlocked levels and final campaign completion, mute/mode options and backup save recovery.
- Original instrumental soundtrack generated for this project and compressed into a compact loop; original synthetic event effects. No assets from another game are used.

## Установка на PSP

Распакуйте ZIP в корень Memory Stick. Папка должна содержать **оба файла**:

```
PSP/GAME/TWINRELAY/EBOOT.PBP
PSP/GAME/TWINRELAY/relay.trm
```

Запуск: Игра → Memory Stick на консоли с поддержкой homebrew, либо PPSSPP. Файл сохранения создаётся рядом с EBOOT.PBP. Не удаляйте `twinrelay.sav` и его резервную копию.

## Управление

- Двойной режим: Atlas — крестовина влево/вправо и X; Volt — аналоговый стик влево/вправо (или квадрат/треугольник) и круг.
- Одиночный режим: крестовина и X для выбранного робота, L/R для переключения.
- Меню: крестовина — выбор уровня, X — игра, треугольник — инструкция, L — режим, R — звук.
- Start — пауза, X — перезапуск, треугольник — меню (в паузе), Select — выход.
- Подберите робота по цвету пластины. Второй робот должен активировать реле за дверью. После фиксации реле дверь остаётся открытой. Соберите ядра данных и приведите обоих к своим выходам.

## Сборка

PSPSDK/PSPDEV: `make`. GitHub Actions компилирует, тестирует, упаковывает EBOOT.PBP и soundtrack.
На ПК:
```sh
gcc -std=c99 -Wall -Wextra -Werror -O2 src/game.c tests/test.c -o test && ./test
gcc -std=c99 -Wall -Wextra -Werror -O2 src/music.c tests/music_test.c -o music_test && ./music_test
```

Автоматические тесты проверяют маршрут с тремя медалями на каждом уровне, смерть от пропасти и кабеля, рекорды, настройки, восстановление из резервной копии и декодирование саундтрека. Они не заменяют реальный игровой тест на PSP/PPSSPP. До него это кандидат, а не сертифицированный коммерческий релиз.

## Audio
`assets/relay.trm`: 31.5-second original generated instrumental track, loop crossfade, mono 22.05 kHz, custom IMA-ADPCM stream. `tools/encode_music.py` documents the conversion. The original source and generation continuation are not included.

## Graphics preview

`sh tools/preview/run.sh` renders the same in-game menu, sprites, zones and title artwork on a desktop C compiler using a software rasterizer. The resulting PPM files demonstrate the drawing routines only; they are not screenshots from actual PSP hardware.
