# Сборка и установка

## Требования
Нужен PSPSDK (PSPDEV): компилятор `psp-gcc`, заголовки PSP, библиотеки SDK и GNU Make. Обычный настольный GCC не подходит.

Проверь окружение:

```sh
echo "$PSPSDK"
command -v psp-gcc
command -v make
```

Если SDK не установлен, настрой PSPDEV по официальной инструкции: https://github.com/pspdev/pspdev.

## Получение исходников

```sh
git clone https://github.com/Yokushiro/Fireboy_Watergirl_PSP.git
cd Fireboy_Watergirl_PSP
```

## Сборка

```sh
make clean
make
```

При успехе в корне появится `EBOOT.PBP`.

## Установка на Memory Stick

Создай каталог `PSP/GAME/FWDEMO/` в корне Memory Stick и скопируй туда:

- `EBOOT.PBP`
- `assets/ICON0.PNG`, переименовав копию в `ICON0.PNG`

Итоговый путь: `ms0:/PSP/GAME/FWDEMO/EBOOT.PBP`.

На PSP открой **Game → Memory Stick → Fireboy & Watergirl PSP Demo**. Нужна прошивка, поддерживающая homebrew.

## PPSSPP

Используй ту же структуру каталога в виртуальной Memory Stick PPSSPP. Убедись, что файл лежит в `PSP/GAME/FWDEMO/EBOOT.PBP`.

## GitHub Actions

Открой **Actions → Build PSP demo**. Workflow запускается вручную или автоматически после изменений в `src/`, `assets/`, `Makefile` и самом workflow.

Скачай artifact `FireboyWatergirl-PSP-Demo` после успешного запуска.

## Типичные проблемы

### `psp-gcc: command not found`
PSPSDK не установлен или каталог SDK не добавлен в PATH. Установи PSPDEV и заново открой терминал.

### `PSPSDK is not set`
Настрой переменную окружения согласно расположению SDK. В PSPDEV окружении она обычно устанавливается скриптом окружения.

### `EBOOT.PBP` не появился
Найди первую ошибку в выводе `make`; последняя строка `make: ***` обычно лишь сообщает о прерывании сборки.

### Игра не видна в меню PSP
Проверь путь `ms0:/PSP/GAME/FWDEMO/EBOOT.PBP` и поддержку homebrew используемой прошивкой.

## Чистая сборка

```sh
make clean
make
```

Не коммить локальные объектные файлы и собранные бинарники.
