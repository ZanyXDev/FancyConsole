# 08. API ПЗУ №2 — таблица векторов

Все подпрограммы вызываются через `CALL`. Параметры — через блок в RAM, указатель в `HL`. Возврат — код ошибки в `A`. Регистры `BC/DE/HL` портятся.

## 8.1. Графика

| Вектор | Назначение |
|---|---|
| API_DRAWPLOT | пиксель |
| API_DRAWLINE | линия Брезенхема |
| API_DRAWTEXT | строка |
| API_DRAWSPRITE | спрайт, аллокация слота |
| API_MOVESPRITE | перемещение слота |
| API_MOVESPRITEREL | перемещение на дельту |
| API_CLEARSPRITE | стереть слот |
| API_CLEARALLSPRITES | стереть все |

## 8.2. Спрайты и коллизии

| Вектор | Назначение |
|---|---|
| API_COL_CHECK | проверить пару |
| API_COL_SCAN | все пары по маске групп |
| API_COL_FIRST | первая коллизия |

## 8.3. Шрифт

| Вектор | Назначение |
|---|---|
| API_FONT_SELECT | 0=встроенный, 1=картриджевый |
| API_FONT_GET_ACTIVE | текущий источник |
| API_FONT_CHAR_WH | 8×8 |
| API_FONT_GET_GLYPH | 8 байт глифа |
| API_TEXT_PUT | один символ |
| API_TEXT_OUT | строка |
| API_TEXT_SIZE | размер строки |

## 8.4. Палитра

| Вектор | Назначение |
|---|---|
| API_PAL_SELECT | активная палитра |
| API_PAL_GET_ACTIVE | текущая |
| API_PAL_SET_ENTRY | запись цвета |
| API_PAL_GET_ENTRY | чтение цвета |
| API_PAL_LOAD | загрузка записей |
| API_PAL_COUNT | 16 low / 4 high |
| API_PAL_ENTRY_COUNT | 4 low / 16 high |
| API_CART_PAL_COUNT | 0..8 |
| API_CART_PAL_GET | чтение цвета из картриджа |
| API_CART_PAL_LOAD | загрузка окна в RAM |

## 8.5. Аудио

| Вектор | Назначение |
|---|---|
| API_AUDIO_MODE | 0 off / 1 speaker / 2 covox |
| API_AUDIO_GET_MODE | текущий режим |
| API_AUDIO_FRAME_SAMPLES | 735 |
| API_AUDIO_GET_COUNTER | счётчик семплов |
| API_AUDIO_SPEAKER_SET | период |
| API_AUDIO_COVOX_WRITE | блок ≤735 |
| API_AUDIO_WAIT_VBLANK | ждать кадр |

## 8.6. Ввод

| Вектор | Назначение |
|---|---|
| API_INPUT_STATE | STATE 16 бит |
| API_INPUT_PRESSED | PRESS_MASK |
| API_INPUT_RELEASED | UP_MASK |
| API_INPUT_EVENT | из FIFO |
| API_INPUT_CLEAR | сброс FIFO |
| API_INPUT_OVERFLOW | флаг |
| API_INPUT_FRAME | номер опроса |

## 8.7. Время

| Вектор | Назначение |
|---|---|
| API_TIMER_GET_MS | 32-бит HT |
| API_RTC_PRESENT | 1/0 |
| API_RTC_GET_DATETIME | 19 ASCII |
| API_RTC_SET_DATETIME | dev |

## 8.8. LED и вибро

| Вектор | Назначение |
|---|---|
| API_LED_SET | цвет, яркость, длительность |
| API_LED_OFF | выкл |
| API_LED_GET_COLOR | текущий цвет |
| API_LED_GET_BRIGHT | яркость |
| API_LED_GET_REMAIN | остаток |
| API_LED_IS_ON | 1/0 |
| API_LED_EXPIRED | флаг |
| API_VIB_SET | мощность, длительность |
| API_VIB_OFF | выкл |
| API_VIB_IS_ON | 1/0 |
| API_VIB_EXPIRED | флаг |
| API_VIB_GET_REMAIN | остаток |
| API_VIB_GET_INTENSITY | мощность |

## 8.9. Маппер

| Вектор | Назначение |
|---|---|
| API_BANK_ROM | 0..15 |
| API_BANK_RAM | 0..15 |
| API_BANK_SRAM | 0..3 |

## 8.10. Save

| Вектор | Назначение |
|---|---|
| API_SAVE_PRESENT | SRAM есть? |
| API_SAVE_COUNT | 4 |
| API_SAVE_RECORD_SIZE | 3584 |
| API_SAVE_READ | idx 0..3, offset, len, dst |
| API_SAVE_WRITE | idx 0..3, name, size, src |
| API_SAVE_DELETE | idx 0..3 |
| API_SAVE_FORMAT | создать `SVH2` |
| API_SAVE_GET_INFO | имя, размер, дата, флаги |

## 8.11. Картридж: MEMR

| Вектор | Назначение |
|---|---|
| API_MEMR_COUNT | 0..64 |
| API_MEMR_INFO | имя, размер, CRC, bank/offset |
| API_MEMR_FIND | по имени |
| API_MEMR_READ | idx, offset, len, dst |
| API_MEMR_CRC | пересчитать CRC |
| API_MEMR_VALID | 1/0 |

## 8.12. PRNG

| Вектор | Назначение |
|---|---|
| API_RNG_NEXT | 32-бит значение |
| API_RNG_RANGE | 0..max-1 |
| API_RNG_SEED | установить seed |
| API_RNG_RESEED | пересчитать из энтропии |
| API_RNG_STATE | прочитать состояние |

## 8.13. Меню и состояние

| Вектор | Назначение |
|---|---|
| API_MENU_SAVE | открыть меню сохранения (монитор/отладка) |
| API_MENU_LOAD | открыть меню загрузки (монитор/отладка) |
| API_MENU_BUSY | 1, если меню открыто |
| API_BOOT_CAUSE | 0=COLD, 1=WARM, 2=SOFT |
| API_RESET | soft reset |
| API_SLEEP | standby (сохраняет preserved RAM) |

Сериализация и десериализация состояния (`SS01`) — внутренние функции ПЗУ №1, не входят в API ПЗУ №2. См. `13_Меню_SAVE_LOAD.md`.

## 8.14. Ошибки

| Код | Значение |
|---:|---|
| 0 | OK |
| 1 | BAD_PARAM |
| 2 | BAD_RANGE |
| 3 | NO_FONT |
| 4 | BAD_SPRITE |
| 5 | NO_SPRITE_DATA |
| 6 | CLIPPED |
| 7 | BAD_SLOT |
| 8 | SLOT_FULL |
| 9 | SAVE_RANGE |
| 10 | NO_CART |
| 11 | NO_SRAM |
| 12 | NO_MEMD |
| 13 | BAD_INDEX |
| 14 | BAD_NAME |
| 15 | BAD_CRC |
| 16 | NO_RTC |
| 17 | BAD_BATTERY |
| 18 | BAD_MODE |
| 19 | BUFFER_FULL |
| 20 | WRITE_PROTECT |
| 21 | STATE_TOO_LARGE |
| 22 | WRONG_PROGRAM |
| 23 | SLOT_EMPTY |
| 24 | MENU_BUSY |
| 25 | CANCELLED |
| 26 | BAD_HEADER |

## 8.15. Монитор

| Команда | Назначение |
|---|---|
| HELP | справка |
| DUMP addr len | hex-дамп |
| BANK n | переключить банк |
| VIDEO low/high | режим |
| SOUND n | тест звука |
| VIB n,t | вибро |
| LED c,b,t | LED |
| SAVE | открыть меню сохранения |
| LOAD | открыть меню загрузки |
| RESET | сброс |