Я бы оформил `TradingPlatform` как **модульный монорепозиторий**, в котором общая инфраструктура отделена от бизнес-модулей, а приложение собирает их вместе.

При этом отправной точкой будет `order_manager_module`: актуальная реализация OMS переносится практически без изменений. Компоненты из `trading_core` добавляются в эту структуру по мере необходимости.

# 1. Предлагаемая структура TradingPlatform

```text
TradingPlatform/
│
├── CMakeLists.txt
│
├── cmake/
│   ├── CompilerOptions.cmake
│   ├── Dependencies.cmake
│   └── ProjectSettings.cmake
│
├── libraries/
│   │
│   ├── Core/
│   │   ├── CMakeLists.txt
│   │   ├── types.hpp
│   │   ├── types.cpp
│   │   ├── instrument.hpp
│   │   ├── price.hpp
│   │   ├── quantity.hpp
│   │   ├── scaled_value.hpp
│   │   └── timestamp.hpp
│   │
│   ├── Common/
│   │   ├── CMakeLists.txt
│   │   ├── common.hpp
│   │   ├── error_code.hpp
│   │   ├── queue.hpp
│   │   ├── condition_variable_queue.hpp
│   │   ├── ring_buffer.hpp
│   │   └── worker.hpp
│   │
│   ├── Logging/
│   │   ├── CMakeLists.txt
│   │   ├── logger.hpp
│   │   ├── logger_factory.hpp
│   │   ├── logger_factory.cpp
│   │   ├── logging_configuration.hpp
│   │   ├── spdlog_logger.hpp
│   │   └── spdlog_logger.cpp
│   │
│   ├── Metrics/
│   │   ├── CMakeLists.txt
│   │   ├── counter.hpp
│   │   ├── high_resolution_timer.hpp
│   │   ├── metric_type.hpp
│   │   ├── metrics.hpp
│   │   ├── metrics_collector.hpp
│   │   └── metrics_collector.cpp
│   │
│   ├── Configuration/
│   │   ├── CMakeLists.txt
│   │   ├── config.hpp
│   │   ├── config_utils.hpp
│   │   ├── config_utils.cpp
│   │   ├── json_config_loader.hpp
│   │   └── json_config_loader.cpp
│   │
│   ├── Network/
│   │   ├── CMakeLists.txt
│   │   ├── network_runtime.hpp
│   │   └── network_runtime.cpp
│   │
│   └── Contracts/
│       ├── CMakeLists.txt
│       │
│       ├── Execution/
│       │   ├── execution_command.hpp
│       │   ├── execution_event.hpp
│       │   └── execution_report.hpp
│       │
│       ├── Strategy/
│       │   └── strategy_event.hpp
│       │
│       └── MarketData/
│           └── market_event.hpp
│
│
├── modules/
│   │
│   ├── OMS/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   │   └── trading/
│   │   │       └── order_management/
│   │   │           ├── order_management_system.hpp
│   │   │           ├── model/
│   │   │           │   ├── order.hpp
│   │   │           │   └── gateway_event.hpp
│   │   │           └── interfaces/
│   │   │
│   │   ├── src/
│   │   │   ├── order_management_system.cpp
│   │   │   │
│   │   │   ├── position/
│   │   │   │   ├── position.hpp
│   │   │   │   ├── position.cpp
│   │   │   │   ├── position_manager.hpp
│   │   │   │   └── position_manager.cpp
│   │   │   │
│   │   │   └── risk/
│   │   │       ├── risk.hpp
│   │   │       ├── risk_limits.hpp
│   │   │       ├── risk_manager.hpp
│   │   │       └── risk_manager.cpp
│   │   │
│   │   └── tests/
│   │       ├── test_order_creation.cpp
│   │       ├── test_order_validation.cpp
│   │       ├── test_order_submission.cpp
│   │       ├── test_order_lifecycle.cpp
│   │       ├── test_order_modification.cpp
│   │       ├── test_execution_reports.cpp
│   │       ├── test_oms_events.cpp
│   │       ├── test_mass_operations.cpp
│   │       ├── test_position_management.cpp
│   │       ├── test_risk_management.cpp
│   │       ├── test_robustness_edge_cases.cpp
│   │       ├── test_strategy_events.cpp
│   │       └── oms_fixture.hpp
│   │
│   ├── MarketData/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   ├── src/
│   │   └── tests/
│   │
│   ├── BookBuilder/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   ├── src/
│   │   └── tests/
│   │
│   ├── Execution/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   ├── src/
│   │   │   └── interfaces/
│   │   │       ├── execution_report_handler.hpp
│   │   │       └── execution_report_source.hpp
│   │   ├── exchanges/
│   │   │   └── mock_exchange/
│   │   └── tests/
│   │
│   ├── Strategy/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   ├── src/
│   │   └── tests/
│   │
│   ├── Trade/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   ├── src/
│   │   └── tests/
│   │
│   └── Recording/
│       ├── CMakeLists.txt
│       ├── include/
│       │   └── trading/
│       │       └── recording/
│       │           ├── recorder.hpp
│       │           └── recording_event.hpp
│       ├── src/
│       │   ├── recording_module.cpp
│       │   └── trade_recorder.cpp
│       └── tests/
│
│
├── applications/
│   │
│   └── TradingPlatform/
│       ├── CMakeLists.txt
│       ├── include/
│       └── src/
│           └── main.cpp
│
│
├── tests/
│   ├── CMakeLists.txt
│   ├── integration/
│   └── test_support/
│       └── testing.hpp
│
│
├── benchmarks/
│   ├── CMakeLists.txt
│   └── ...
│
│
├── docs/
│   ├── architecture/
│   └── ...
│
│
└── third_party/
```

---

# 2. Куда переносим существующие файлы

Теперь самое важное — конкретное распределение уже существующего кода.

### Из `order_manager_module`

| Текущий каталог | Новое расположение |
|---|---|
| `core/` | `libraries/Core/` |
| `common/` | `libraries/Common/` |
| `logging/` | `libraries/Logging/` |
| `metrics/` | `libraries/Metrics/` |
| `config/` | `libraries/Configuration/` |
| `network/` | `libraries/Network/` |
| `execution/model/` | `libraries/Contracts/Execution/` |
| `strategy/model/` | `libraries/Contracts/Strategy/` |
| `market_data/model/` | `libraries/Contracts/MarketData/` |
| `order_management/` | `modules/OMS/` |
| `position/` | `modules/OMS/src/position/` |
| `risk/` | `modules/OMS/src/risk/` |
| `exchanges/mock_exchange/` | `modules/Execution/exchanges/mock_exchange/` |
| `execution/interfaces/` | `modules/Execution/src/interfaces/` |
| `recording/` | `modules/Recording/` |
| `tests/oms/` | `modules/OMS/tests/` |
| `tests/test_support/` | `tests/test_support/` |
| `main.cpp` | `applications/TradingPlatform/src/` |

### Из `trading_core`

Основные компоненты будут размещаться следующим образом:

| Компонент `trading_core` | Новое расположение |
|---|---|
| Application | `applications/TradingPlatform/` |
| MarketDataModule | `modules/MarketData/` |
| BookBuilderModule | `modules/BookBuilder/` |
| StrategyModule | `modules/Strategy/` |
| TradeModule | `modules/Trade/` |
| Binance integration | `modules/Execution/exchanges/binance/` |

Общие компоненты из `trading_core` не копируем автоматически: сначала сравниваем с соответствующими библиотеками из `order_manager_module`.

Например, если в обоих проектах есть `core/price.hpp`, выбираем одну актуальную реализацию, а не создаём две библиотеки Core.

---

# 3. Почему именно такое разделение

Я бы выделил четыре уровня.

### Уровень 1. Libraries

Общая инфраструктура, не содержащая бизнес-логики конкретных модулей.

```text
libraries/
    Core
    Common
    Logging
    Metrics
    Configuration
    Network
    Contracts
```

Эти библиотеки могут использоваться разными модулями.

### Уровень 2. Modules

Самостоятельные бизнес-компоненты TradingPlatform.

```text
modules/
    OMS
    MarketData
    BookBuilder
    Execution
    Strategy
    Trade
    Recording
```

Каждый модуль имеет собственный CMake target.

OMS на первом этапе включает внутренние Position и Risk. Не нужно создавать для них отдельные модули только ради красивого дерева каталогов.

### Уровень 3. Applications

```text
applications/
    TradingPlatform/
```

Здесь находится `main.cpp` и код инициализации системы.

Application отвечает за:
- загрузку конфигурации;
- создание модулей;
- создание и связывание очередей;
- настройку зависимостей;
- запуск и остановку системы.

Бизнес-логика здесь не размещается.

### Уровень 4. Tests и Benchmarks

Unit-тесты принадлежат соответствующим модулям.

Интеграционные тесты находятся отдельно, поскольку проверяют взаимодействие нескольких модулей.

Benchmarks также отдельно от production-кода.

---

# 4. Зависимости между компонентами

Предлагаемая схема:

```text
                    TradingPlatform Application
                              |
          +-------------------+-------------------+
          |                   |                   |
         OMS              Execution             Strategy
          |                   |                   |
          |                   |                   |
      BookBuilder         MarketData            Trade
          |                   |
          +-------------------+
                  |
             Core / Common
```

Это иллюстрация логических компонентов, а не полный dependency graph.

Общие библиотеки:

```text
                 +----------------+
                 |      Core      |
                 +----------------+
                         |
          +--------------+--------------+
          |              |              |
       Common         Contracts      Metrics
          |              |              |
          +--------------+--------------+
                         |
                   Business Modules
```

При этом важно:

- `OMS` не зависит от реализации `Execution`.
- `Execution` не зависит от реализации `OMS`.
- Оба используют общие Execution Contracts.
- `Strategy` использует Strategy Contracts.
- `MarketData` публикует данные, которые потребляет `BookBuilder`.
- Application связывает модули между собой.

---

# 5. Несколько важных решений

Я бы сразу зафиксировал следующие правила для нового репозитория.

**1. У каждого модуля собственный CMakeLists.txt.**

Например:

```text
modules/OMS/CMakeLists.txt
modules/Execution/CMakeLists.txt
modules/Strategy/CMakeLists.txt
```

**2. У каждой библиотеки собственный CMakeLists.txt.**

**3. Public headers и implementation разделены.**

```text
Module/
├── include/
│   └── trading/
│       └── module/
├── src/
└── tests/
```

**4. Не должно быть общих глобальных include directories.**

Зависимости должны задаваться через CMake targets.

**5. Не копируем одинаковые компоненты из двух проектов.**

Сначала выбираем единственную реализацию, затем переносим.

---

## Мой итоговый вариант

Я бы взял именно эту структуру за основу `TradingPlatform`.

При этом есть один принципиальный момент: **необязательно создавать все каталоги модулей сразу**.[

На первом этапе реальный проект будет выглядеть примерно так:

```text
TradingPlatform/
│
├── CMakeLists.txt
│
├── cmake/
│
├── libraries/
│   ├── Core/
│   ├── Common/
│   ├── Logging/
│   ├── Metrics/
│   ├── Configuration/
│   ├── Network/
│   └── Contracts/
│
├── modules/
│   └── OMS/
│
├── applications/
│   └── TradingPlatform/
│
├── tests/
│
├── benchmarks/
│
├── docs/
│
└── third_party/
```

То есть сначала получаем чистый `TradingPlatform` с актуальной OMS и общими библиотеками. Затем добавляем `Execution`, `MarketData`, `BookBuilder`, `Strategy` и остальные компоненты из `trading_core`.

**Это позволит не просто объединить два проекта, а получить нормальную основу для дальнейшего развития HFT-платформы.**]()