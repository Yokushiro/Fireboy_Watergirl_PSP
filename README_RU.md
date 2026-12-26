# Fireboy & Watergirl — PSP Homebrew Demo

![Platform](https://img.shields.io/badge/platform-PSP%20%2F%20PPSSPP-2867B2)
![Language](https://img.shields.io/badge/language-C-555555)
![Build](https://github.com/Yokushiro/Fireboy_Watergirl_PSP/actions/workflows/build-psp.yml/badge.svg)
![Status](https://img.shields.io/badge/status-early%20prototype-orange)

**Нативная техническая демка для Sony PSP и PPSSPP.** Проект проверяет запуск homebrew-приложения, ввод с контроллера и базовую физику двух управляемых персонажей.

> Это ранний прототип, а не готовый порт Flash-игры. Оригинальные уровни, графика, анимации, звук и физика ещё не перенесены. Текущая сцена использует текстовую отладочную графику.

## Содержание
- [Возможности](#возможности)
- [Управление](#управление)
- [Запуск на PSP и PPSSPP](#запуск-на-psp-и-ppsspp)
- [Сборка из исходников](#сборка-из-исходников)
- [Сборка через GitHub Actions](#сборка-через-github-actions)
- [Структура проекта](#структура-проекта)
- [План разработки](#план-разработки)
- [Известные ограничения](#известные-ограничения)
- [Источники и права](#источники-и-права)

## Возможности
- Нативный PSP homebrew entry point.
- Два независимых персонажа.
- Управление D-pad и аналоговым стиком.
- Прыжки, гравитация, ускорение и затухание движения.
- Простая тестовая сцена и условие завершения демки.
- Сборка `EBOOT.PBP` через PSPSDK.
- CI-сборка в GitHub Actions.

## Управление

| Действие | Fireboy | Watergirl |
|---|---|---|
| Влево / вправо | D-pad | Аналоговый стик |
| Прыжок | **X** | **O** |
| Перезапуск | **START** | **START** |
| Выход из приложения | **SELECT** | **SELECT** |

В PPSSPP управление можно переназначить в **Settings → Controls**.

## Запуск на PSP и PPSSPP

### Готовый артефакт GitHub Actions
1. Открой вкладку [Actions](https://github.com/Yokushiro/Fireboy_Watergirl_PSP/actions).
2. Выбери workflow **Build PSP demo**.
3. Открой последний успешный запуск (зелёная галочка).
4. Внизу страницы скачай artifact **FireboyWatergirl-PSP-Demo**.
5. Распакуй ZIP. Внутри ожидается каталог `PSP/GAME/FWDEMO/` с `EBOOT.PBP` и `ICON0.PNG`.

### Sony PSP
Скопируй каталог `FWDEMO` в корень Memory Stick:

```text
ms0:/
└── PSP/
    └── GAME/
        └── FWDEMO/
            ├── EBOOT.PBP
            └── ICON0.PNG
```

На PSP открой **Game → Memory Stick → Fireboy & Watergirl PSP Demo**.

Для запуска требуется совместимая прошивка с поддержкой homebrew. На неподготовленной штатной прошивке homebrew-приложения могут не отображаться.

### PPSSPP
1. Установи актуальную версию PPSSPP.
2. Укажи каталог виртуальной Memory Stick либо открой `EBOOT.PBP` через файловый менеджер PPSSPP.
3. Запусти **Fireboy & Watergirl PSP Demo**.

Если приложение не появляется в списке, проверь путь: `PSP/GAME/FWDEMO/EBOOT.PBP`.

## Сборка из исходников

### Требования
- PSPSDK / PSPDEV toolchain.
- GNU Make.
- Git.
- Переменная окружения `PSPSDK`, указывающая на каталог SDK.

Проверь окружение:

```sh
echo "$PSPSDK"
which psp-gcc
which make
```

Установи PSPSDK способом, рекомендованным проектом [pspdev/pspdev](https://github.com/pspdev/pspdev), затем:

```sh
git clone https://github.com/Yokushiro/Fireboy_Watergirl_PSP.git
cd Fireboy_Watergirl_PSP
make clean
make
```

Для Windows рекомендуется WSL2 с настроенным PSPDEV. PowerShell-обёртка `build.ps1` запускает сборку, но сама по себе не устанавливает SDK.

При успешной сборке в корне проекта появится `EBOOT.PBP`. Подробности: [docs/BUILDING.md](docs/BUILDING.md).

## Сборка через GitHub Actions
Workflow: [Build PSP demo](.github/workflows/build-psp.yml).

- Автоматический запуск при изменениях в исходниках, ресурсах, Makefile или workflow в ветке `main`.
- Ручной запуск: **Actions → Build PSP demo → Run workflow**.
- Сборка выполняется в контейнере `pspdev/pspdev`.
- Артефакт содержит отдельный `EBOOT.PBP` и ZIP-структуру Memory Stick.

Если сборка упала, открой лог шага **Build EBOOT.PBP** и проверь окружение PSPSDK.

## Структура проекта

```text
.
├── .github/workflows/build-psp.yml
├── assets/ICON0.PNG
├── docs/
│   ├── BUILDING.md
│   ├── CONTROLS.md
│   ├── CONTRIBUTING.md
│   └── DEVELOPMENT.md
├── src/main.c
├── CHANGELOG.md
├── Makefile
├── README.md
├── README_RU.md
└── SWF_ANALYSIS.txt
```

## План разработки
- [x] Базовый PSP homebrew entry point.
- [x] Чтение D-pad, аналогового стика и кнопок.
- [x] Два управляемых объекта, прыжок и гравитация.
- [x] CI workflow для сборки EBOOT.
- [ ] Подтвердить успешную сборку EBOOT в Actions.
- [ ] Запустить EBOOT в PPSSPP.
- [ ] Рендерер на PSP GU вместо текстовой отладочной графики.
- [ ] Импорт и оптимизация графических ресурсов.
- [ ] Восстановление геометрии первого уровня Forest Temple.
- [ ] Коллизии, опасности, кристаллы, переключатели и двери.
- [ ] Анимации, звук, меню и сохранения.
- [ ] Тестирование на реальном оборудовании PSP.

## Известные ограничения
- Текущая демка использует текстовый PSP debug screen, а не полноценный 2D-рендерер.
- Уровень условный: оригинальная геометрия SWF не используется.
- Персонажи представлены простыми символами.
- Нет оригинальных звуков, меню, системы уровней и сохранений.
- Фактическая совместимость должна быть подтверждена успешной CI-сборкой и тестом в PPSSPP/на PSP.

## Источники и права
Исходный Flash-файл используется как материал для технического анализа и реконструкции. Его содержимое и оригинальные игровые ресурсы не распространяются этим репозиторием. Название и персонажи Fireboy & Watergirl принадлежат соответствующим правообладателям.

Это неофициальный фанатский homebrew-проект, не связанный с разработчиками или издателями оригинальной игры. Перед публикацией или распространением извлечённых оригинальных ресурсов необходимо убедиться в наличии соответствующих прав.

## Документация
- [Сборка и устранение ошибок](docs/BUILDING.md)
- [Управление](docs/CONTROLS.md)
- [Техническое состояние и план](docs/DEVELOPMENT.md)
- [История изменений](CHANGELOG.md)
- [Как внести вклад](docs/CONTRIBUTING.md)
