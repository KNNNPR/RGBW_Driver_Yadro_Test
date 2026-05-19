# RGBW LED Controller Driver

## Описание проекта

Проект представляет собой программный драйвер на языке C для управления RGBW LED-контроллером по интерфейсу I2C.

Драйвер предназначен для микроконтроллерной системы, в которой RGBW LED-контроллер подключен к I2C-шине через линии `SCL` и `SDA`. Управление микросхемой выполняется путем записи значений во внутренние регистры LED-контроллера.

На текущем этапе реализованы:

- первоначальная инициализация устройства;
- перевод микросхемы в режим нормальной работы;
- принудительное выключение всех светодиодов при старте;
- включение и выключение отдельного канала D1-D4;
- глобальное включение и выключение всех светодиодов.

Проект написан в соответствии со стандартом C99.

---

## Структура проекта

Рекомендуемая структура проекта:

```text
project/
├── Makefile
├── include/
│   ├── i2c_driver.h
│   └── rgbw_driver.h
└── src/
    ├── i2c_driver.c
    ├── main.c
    └── rgbw_driver.c
```

Назначение файлов:

```text
include/i2c_driver.h    — предоставленный API I2C-драйвера
include/rgbw_driver.h   — публичный интерфейс RGBW-драйвера
src/i2c_driver.c        — реализация или тестовая заглушка I2C-драйвера
src/rgbw_driver.c       — реализация RGBW-драйвера
src/main.c              — тестовый пример использования
Makefile                — файл сборки проекта
```

---

## Требования

Для сборки проекта требуется:

- компилятор GCC;
- стандарт языка C99;
- система сборки Make.

Код должен собираться с флагами:

```bash
-std=c99 -Wall -Wextra -Werror
```

Эти флаги включают строгую проверку предупреждений компилятора.

---

## Используемый I2C API

Драйвер использует предоставленный API I2C:

```c
I2C_Error_t I2C_Init(I2C_Ch_t i2c_ch, I2C_Freq_t i2c_freq);
I2C_Error_t I2C_Start(I2C_Ch_t i2c_ch, uint8_t i2c_addr, I2C_Dir_t direction);
I2C_Error_t I2C_Write(I2C_Ch_t i2c_ch, const uint8_t* data_bytes, uint16_t length);
I2C_Error_t I2C_Stop(I2C_Ch_t i2c_ch);
```

Прямой доступ к регистрам микроконтроллера в проекте не используется. Управление LED-контроллером выполняется только через предоставленные функции I2C API.

---

## I2C-адрес устройства

RGBW LED-контроллер имеет 7-битный I2C slave address. В проекте определены возможные адреса в зависимости от аппаратного подключения вывода `AD`:

```c
#define RGBW_I2C_ADDR_AD_GND  (0x3CU)
#define RGBW_I2C_ADDR_AD_SCL  (0x3DU)
#define RGBW_I2C_ADDR_AD_SDA  (0x3EU)
#define RGBW_I2C_ADDR_AD_VCC  (0x3FU)
```

Выбор конкретного адреса зависит от аппаратной разводки платы.

Например, если вывод `AD` подключен к `GND`, используется адрес:

```c
RGBW_I2C_ADDR_AD_GND
```

---

## Используемые регистры

На текущем этапе используются следующие регистры RGBW LED-контроллера:

| Регистр | Адрес | Назначение |
|---|---:|---|
| Shutdown Register | `0x00` | Перевод микросхемы в software shutdown или normal operation |
| Update Register | `0x25` | Применение данных LED Control Registers |
| LED Control Register D1 | `0x2A` | Включение/выключение канала D1 |
| LED Control Register D2 | `0x2B` | Включение/выключение канала D2 |
| LED Control Register D3 | `0x2C` | Включение/выключение канала D3 |
| LED Control Register D4 | `0x2D` | Включение/выключение канала D4 |
| Global Control Register | `0x4A` | Глобальное выключение или разрешение работы всех LED |

---

## Реализованные функции

### `RGBW_Init`

```c
I2C_Error_t RGBW_Init(
    I2C_Ch_t i2c_ch,
    I2C_Freq_t i2c_freq,
    uint8_t i2c_addr
);
```

Функция выполняет первоначальную инициализацию RGBW LED-контроллера.

Последовательность действий:

1. Инициализирует выбранный I2C-канал.
2. Записывает `0x01` в Shutdown Register `0x00`.
3. Переводит микросхему в режим normal operation.
4. Записывает `0x01` в Global Control Register `0x4A`.
5. Принудительно выключает все светодиоды при старте.

После выполнения `RGBW_Init` микросхема переведена в normal operation, но светодиоды глобально выключены.

Чтобы разрешить работу светодиодов после инициализации, необходимо вызвать:

```c
RGBW_SetAllEnabled(i2c_ch, i2c_addr, true);
```

---

### `RGBW_SetChannelEnabled`

```c
I2C_Error_t RGBW_SetChannelEnabled(
    I2C_Ch_t i2c_ch,
    uint8_t i2c_addr,
    RGBW_Channel_t channel,
    bool enabled
);
```

Функция включает или выключает отдельный канал D1-D4.

Параметр `channel` выбирает канал:

```c
RGBW_CHANNEL_D1
RGBW_CHANNEL_D2
RGBW_CHANNEL_D3
RGBW_CHANNEL_D4
```

Если `enabled == true`, в соответствующий LED Control Register записывается:

```c
RGBW_LED_ON_IMAX
```

Это значение включает канал с настройкой тока `IMAX`.

Если `enabled == false`, записывается:

```c
RGBW_LED_OFF
```

После записи в LED Control Register функция дополнительно записывает `0x00` в Update Register `0x25`, чтобы применить изменение.

Пример:

```c
RGBW_SetChannelEnabled(
    I2C_CH0,
    RGBW_I2C_ADDR_AD_GND,
    RGBW_CHANNEL_D1,
    true
);
```

---

### `RGBW_SetAllEnabled`

```c
I2C_Error_t RGBW_SetAllEnabled(
    I2C_Ch_t i2c_ch,
    uint8_t i2c_addr,
    bool enabled
);
```

Функция управляет глобальным состоянием всех светодиодов через Global Control Register `0x4A`.

Если `enabled == true`, в регистр записывается:

```c
RGBW_GLOBAL_NORMAL
```

Это снимает глобальное выключение светодиодов.

Если `enabled == false`, в регистр записывается:

```c
RGBW_GLOBAL_SHUTDOWN
```

Это принудительно выключает все светодиоды.

Важно: `RGBW_SetAllEnabled(true)` не включает каждый канал отдельно. Она только снимает глобальный запрет работы LED. Конкретные каналы всё равно должны быть включены через `RGBW_SetChannelEnabled`.

---

## Обработка ошибок

Все публичные функции возвращают значение типа:

```c
I2C_Error_t
```

После каждой операции I2C результат проверяется.

Если одна из функций I2C API возвращает ошибку, выполнение текущей операции прекращается, а код ошибки возвращается вызывающему коду.

Пример обработки ошибки:

```c
I2C_Error_t err;

err = RGBW_Init(I2C_CH0, I2C_FREQ_100_KHZ, RGBW_I2C_ADDR_AD_GND);
if (err != I2C_ERR_SUCCESS)
{
    return err;
}
```

---

## Пример использования

```c
#include "../include/rgbw_driver.h"

#include <stdio.h>

int main(void)
{
    I2C_Error_t err = I2C_ERR_SUCCESS;

    err = RGBW_Init(
        I2C_CH0,
        I2C_FREQ_100_KHZ,
        RGBW_I2C_ADDR_AD_GND
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_Init failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_Init success\n");

    err = RGBW_SetAllEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        true
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetAllEnabled(true) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetAllEnabled(true) success\n");

    err = RGBW_SetChannelEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        RGBW_CHANNEL_D1,
        true
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetChannelEnabled(D1, true) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetChannelEnabled(D1, true) success\n");

    err = RGBW_SetChannelEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        RGBW_CHANNEL_D1,
        false
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetChannelEnabled(D1, false) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetChannelEnabled(D1, false) success\n");

    err = RGBW_SetAllEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        false
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetAllEnabled(false) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetAllEnabled(false) success\n");

    return 0;
}
```

---

## Makefile

```make
CC := gcc

PROJECT_NAME := rgbw_test

SRC_DIR := src
INC_DIR := include
BUILD_DIR := build

CFLAGS := -std=c99 -Wall -Wextra -Werror -I$(INC_DIR)

SRCS := \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/i2c_driver.c \
	$(SRC_DIR)/rgbw_driver.c

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

TARGET := $(BUILD_DIR)/$(PROJECT_NAME)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
```

---

## Сборка проекта

Для сборки используется `Makefile`.

Команда сборки:

```bash
make
```

После успешной сборки исполняемый файл будет создан в директории:

```text
build/rgbw_test
```

---

## Запуск тестовой программы

```bash
make run
```

Ожидаемый вывод зависит от реализации `i2c_driver.c`.

Если используется тестовая заглушка I2C-драйвера, вывод может быть примерно таким:

```text
I2C_Init: ch=0, freq=2
I2C_Start: ch=0, addr=0x3C, dir=0
I2C_Write: ch=0, len=2, data=0x00 0x01
I2C_Stop: ch=0
I2C_Start: ch=0, addr=0x3C, dir=0
I2C_Write: ch=0, len=2, data=0x4A 0x01
I2C_Stop: ch=0
RGBW_Init success
I2C_Start: ch=0, addr=0x3C, dir=0
I2C_Write: ch=0, len=2, data=0x4A 0x00
I2C_Stop: ch=0
RGBW_SetAllEnabled(true) success
I2C_Start: ch=0, addr=0x3C, dir=0
I2C_Write: ch=0, len=2, data=0x2A 0x01
I2C_Stop: ch=0
I2C_Start: ch=0, addr=0x3C, dir=0
I2C_Write: ch=0, len=2, data=0x25 0x00
I2C_Stop: ch=0
RGBW_SetChannelEnabled(D1, true) success
```

---

## Очистка проекта

```bash
make clean
```

Команда удаляет директорию `build`.

---

## Текущий статус реализации

Реализовано:

- инициализация I2C;
- перевод RGBW LED-контроллера в normal operation;
- принудительное выключение всех LED при старте;
- включение и выключение отдельного канала;
- глобальное включение и выключение всех LED;
- проверка ошибок после операций I2C.

Пока не реализовано:

- установка яркости каналов через PWM Registers;
- установка цвета RGB;
- настройка PWM-частоты;
- настройка режима выходного тока;
- отдельная функция сброса устройства через Reset Register.

Эти функции могут быть добавлены на следующих этапах разработки.
