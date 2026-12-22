# ESP32-S3 N8R2 Dual Type-C + SX1262 (DX-LR30) — Meshtastic

Кастомная сборка Meshtastic для платы **ESP32-S3 N8R2 Dual Type-C** (8 MB Flash, 2 MB QSPI PSRAM) с LoRa-модулем **DX-LR30 / DX-PJ27-V1.2 (SX1262)** и OLED-дисплеем **SSD1306 128x64 (I2C)**.

## Железо
- ESP32-S3 N8R2 Dual Type-C (CH343P, 2× USB-C)
- LoRa SX1262: DX-PJ27-V1.2 / DX-LR30 (433 МГц версия — для стендового теста; для РФ/EU нужен 868/900 МГц модуль, например E22-900M22S)
- Дисплей SSD1306 128×64, I2C
- Антенна подключается **до подачи питания**

## Распиновка

### LoRa SX1262 (подписи на плате → модуль)
| Плата ESP32-S3 | Модуль SX1262 | Примечание |
|---|---|---|
| `3V3` | VCC | Питание 3.3 В |
| `GND` | GND | Земля |
| `13` | NSS / CS | SPI CS |
| `21` | MOSI | SPI MOSI |
| `47` | MISO | SPI MISO |
| `14` | SCK | SPI SCK |
| `4` | DIO1 | Прерывание (перенесён с GPIO44/RX UART0) |
| `5` | BUSY | Занятость (перенесён с GPIO43/TX UART0) |
| `6` | NRST / RESET | Сброс (перенесён с GPIO48/RGB LED) |
| — | DIO2, RXEN, TXEN | **Не подключать** (`SX126X_DIO2_AS_RF_SWITCH`) |

<img width="708" height="1153" alt="photo_2_2026-12-22_22-59-30" src="https://github.com/user-attachments/assets/0a9956ae-092b-441f-be99-d18d687b2aa5" />
<img width="1280" height="960" alt="photo_1_2026-12-22_22-59-30" src="https://github.com/user-attachments/assets/da145c49-b73c-4970-a2ec-f8b28b27c75a" />

### Дисплей SSD1306 (I2C)
| Плата ESP32-S3 | Дисплей |
|---|---|
| `3V3` | VCC |
| `GND` | GND |
| `8` | SDA |
| `9` | SCL |

<img width="1280" height="960" alt="photo_4_2026-12-22_22-59-30" src="https://github.com/user-attachments/assets/535a7e1e-3256-4c43-bca8-a4aac422d802" />

Кнопки K1–K4 на модуле дисплея не подключены (для управления через экран можно повесить K1 на свободный GPIO и задать `BUTTON_PIN`).

<img width="1280" height="960" alt="photo_3_2026-12-22_22-59-30" src="https://github.com/user-attachments/assets/b304cab3-c98c-4082-9f89-88bcaf91cd5c" />


## Особенности конфигурации
- **PSRAM 2 MB QSPI**: в Meshtastic `build_flags` не попадают в проход HybridCompile (ESP-IDF), поэтому `-DBOARD_HAS_PSRAM` в `platformio.ini` игнорируется. Решение — собственный `boards/my_n8r2_sx1262.json` с `extra_flags: ["-DBOARD_HAS_PSRAM", ...]`, `psram_type: "qspi"`, `memory_type: "qio_qspi"` и `board = my_n8r2_sx1262` в `variant.h`/`platformio.ini`.
- **Таблица разделов**: `partition-table-8MB.csv` (~6 MB под приложение), иначе полная сборка падает на `checkprogsize`.
- **Пины UART0**: на этой плате `TX`/`RX` заведены на CH343P, поэтому DIO1/BUSY уведены на GPIO4/5, чтобы не конфликтовать с COM-портом.
- **RGB LED**: GPIO48 перенесён на GPIO6 для NRST, чтобы не дёргать светодиод при сбросе LoRa.
- **Исключённые модули**: AUDIO, RTTTL, PAXCOUNTER, STOREFORWARD, REMOTEHARDWARE, ATAK, WAYPOINT, TRACKER, INPUTBROKER, CANNEDMESSAGES, DETECTIONSENSOR, ENVIRONMENTAL_SENSOR, GPS, MQTT, TZ, RANGETEST, POWER_TELEMETRY.

## Настройки радио
- Для 433 МГц модуля: регион **`EU_433`**, пресет `LongFast`, частота **433.875 МГц** (Slot 4), мощность 10 dBm.
- Для РФ (868 МГц): заменить модуль на 868/900 МГц, выставить регион **`RU`** — `LongFast`, **869.075 МГц**, до 20 dBm.

## Как собрать из этого репозитория

Здесь лежат только файлы кастомного варианта, а не весь Meshtastic. База — официальный репозиторий:

- Репозиторий: `https://github.com/meshtastic/firmware.git`
- Версия, под которую собирался этот вариант: **`2.8.4.7e9e4b7`** (upstream-коммит **`7e9e4b7`**)

### 1. Клонировать базу и переключиться на нужную версию

```bash
git clone --recursive https://github.com/meshtastic/firmware.git
cd firmware
git checkout 7e9e4b7
# если есть тег:
# git checkout 2.8.4.7e9e4b7
git submodule update --init --recursive
```

На Windows без Git можно скачать ZIP нужного тега/коммита с GitHub, но `--recursive` надёжнее.

### 2. Скопировать файлы варианта в дерево firmware

Структура должна сохраниться:

```text
firmware/
├── boards/
│   └── my_n8r2_sx1262.json
└── variants/
    └── esp32s3/
        └── my_n8r2_sx1262/
            ├── platformio.ini
            └── variant.h
```

PowerShell из папки этого репозитория:

```powershell
Copy-Item .\boards\my_n8r2_sx1262.json C:\meshtastic\firmware\boards\
Copy-Item .\variants\esp32s3\my_n8r2_sx1262\* C:\meshtastic\firmware\variants\esp32s3\my_n8r2_sx1262\ -Recurse
```

Linux/macOS:

```bash
cp -r boards variants /path/to/firmware/
```

### 3. Что за что отвечает

- `boards/my_n8r2_sx1262.json` — описание платы: 8 MB Flash, 2 MB QSPI PSRAM, `-DBOARD_HAS_PSRAM`. **Обязателен**: без него Meshtastic HybridCompile игнорирует `BOARD_HAS_PSRAM` из `build_flags`, и PSRAM остаётся `0`.
- `variants/esp32s3/my_n8r2_sx1262/platformio.ini` — окружение `my_n8r2_sx1262`: `extends = esp32s3_base`, `board = my_n8r2_sx1262`, `partition-table-8MB.csv`, список исключённых модулей.
- `variants/esp32s3/my_n8r2_sx1262/variant.h` — пины SX1262 и SSD1306.

Корневой `platformio.ini` Meshtastic трогать не нужно: `variants/*/*/platformio.ini` уже подхватывается через `extra_configs`.

### 4. Сборка

```powershell
pio run -e my_n8r2_sx1262
```

Первая сборка долгая (30–60 минут), затем пересборка идёт инкрементально. Готовые файлы появятся в:

```text
.pio\build\my_n8r2_sx1262\
```

Если не хочешь собирать сам — готовые бинарники лежат в разделе **Releases** этого репозитория.

## Прошивка (esptool)

Только приложение (настройки сохраняются, offset `0x10000`):
    esptool.exe --chip esp32s3 --port COM6 --baud 921600 write-flash 0x10000 "firmware-my_n8r2_sx1262-2.8.4.7e9e4b7.bin"

Полный образ с загрузчиком и таблицей разделов (чистая плата / сброс, offset `0x0`):
    esptool.exe --chip esp32s3 --port COM6 --baud 921600 write-flash 0x0 "firmware-my_n8r2_sx1262-2.8.4.7e9e4b7.factory.bin"

## Статус
Проверено:
- загрузка и работа PSRAM 2 MB (`Total PSRAM: 2097152`, `Free PSRAM: 2091712`);
- I2C-дисплей SSD1306 на GPIO8/9;
- передача SX1262 на 433.875 МГц (`LongFast`, `EU_433`), пакеты принимаются SDR (`CRC valid`, `[DECRYPTED] TEXT MSG`);
- ограничение: одна нода — для проверки доставки нужен второй участник сети.
