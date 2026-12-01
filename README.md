# TableViewFooter

Компонент `QTableView` с футером для отображения статистики по таблице.
Футер автоматически обновляется при добавлении/удалении строк и при
изменении данных модели.

Демонстрирует компонентный подход к виджетам Qt: таблица и футер —
отдельные классы, которые можно переиспользовать независимо.

## 📁 Структура

```text
TableViewFooter/
├── CMakeLists.txt
├── main.cpp
├── MainWindow.h / .cpp
├── models/
│   ├── TableModel.h / .cpp          # QAbstractTableModel с данными
├── widgets/
│   ├── TableFooterWidget.h / .cpp   # виджет футера (QLabel'ы в QHBoxLayout)
│   └── TableViewWithFooter.h / .cpp # QTableView + футер, автообновление
```

## 🚀 Сборка

Требования:
- Qt 5.15+ (Widgets, Core)
- CMake 3.10+
- Компилятор с поддержкой C++17

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
./build/TableViewFooter
```

## 🧩 Компоненты

### `TableModel`

`QAbstractTableModel` с данными в `QVector<QVector<QVariant>>`. Колонки:
ID, Имя, Возраст, Город, Зарплата. Умеет:
- `addRow()` — добавить строку с `beginInsertRows`/`endInsertRows`;
- `setData()` — заменить все данные с `beginResetModel`/`endResetModel`;
- `getColumnAverages()` — средние значения по указанным колонкам.

### `TableFooterWidget`

Виджет футера: `QHBoxLayout` с `QLabel`'ами по числу колонок. Умеет:
- `setColumnCount(n)` — пересоздать лейблы под n колонок;
- `setFooterText(column, text)` / `setFooterTexts(texts)` — установить текст;
- `applyStyle(Style)` — предустановленные стили (`LightStyle`, `DarkStyle`,
  `HighlightStyle`, `ModernStyle`, `CompactStyle`);
- `setStyle(styleSheet)` — кастомный стиль через QSS.

### `TableViewWithFooter`

`QWidget` с `QTableView` и `TableFooterWidget` в `QVBoxLayout`. Умеет:
- `setModel(model)` — подключить модель и автообновление футера;
- `setFooterVisible(bool)` — скрыть/показать футер;
- `updateFooter()` — обновить статистику (вызывается автоматически);
- `applyTheme(Theme)` — темы (`DefaultTheme`, `DarkTheme`, `BlueTheme`);
- `updateFooterStatistics()` — **виртуальный** метод для переопределения
  в наследниках.

## 🔄 Автообновление футера

Ключевой момент: `TableViewWithFooter::connectModelSignals()` подключает
сигналы модели **напрямую** к `updateFooter()`:

```cpp
connect(m_model, &QAbstractTableModel::dataChanged,
        this, &TableViewWithFooter::updateFooter);
connect(m_model, &QAbstractTableModel::rowsInserted,
        this, &TableViewWithFooter::updateFooter);
connect(m_model, &QAbstractTableModel::rowsRemoved,
        this, &TableViewWithFooter::updateFooter);
connect(m_model, &QAbstractTableModel::modelReset,
        this, &TableViewWithFooter::updateFooter);
connect(m_model, &QAbstractTableModel::layoutChanged,
        this, &TableViewWithFooter::updateFooter);
```

`updateFooter()` вызывает виртуальный `updateFooterStatistics()` —
поэтому наследник (`CustomTableWidget` в `MainWindow.cpp`) может
переопределить статистику, и она будет обновляться при каждом изменении
модели.

**Важно:** `updateFooter()` обновляет статистику **даже если футер
скрыт**. При показе футера тексты уже актуальны.

## 🎨 Кастомизация статистики

В `MainWindow.cpp` есть `CustomTableWidget` — наследник
`TableViewWithFooter`, который переопределяет `updateFooterStatistics()`:

```cpp
void updateFooterStatistics() override
{
    if (!model()) return;
    TableModel *tableModel = dynamic_cast<TableModel*>(model());
    if (!tableModel) return;

    int totalRows = tableModel->getTotalRows();
    int columns = model()->columnCount();

    if (footer()->columnCount() != columns) {
        footer()->setColumnCount(columns);
    }

    QVector<int> columnsToAverage = {2, 4};
    QVector<double> averages = tableModel->getColumnAverages(columnsToAverage);

    QVector<QString> footerTexts(columns);
    if (columns > 0)
        footerTexts[0] = QString("Всего: %1 строк").arg(totalRows);
    if (averages.size() > 0 && columns > 2)
        footerTexts[2] = QString("Ср. возраст: %1").arg(averages[0], 0, 'f', 1);
    if (averages.size() > 1 && columns > 4)
        footerTexts[4] = QString("Ср. зарплата: %1").arg(averages[1], 0, 'f', 0);

    footer()->setFooterTexts(footerTexts);
}
```

## 🎛 Управление

В `MainWindow` есть панель управления:
- **Добавить строку** — `TableModel::addRow()`, футер обновляется через
  `rowsInserted`.
- **Удалить строку** — удаляет выбранную строку через `setData()`, футер
  обновляется через `modelReset`.
- **Скрыть/Показать футер** — `setFooterVisible()`.
- **Тема** — `DefaultTheme` / `DarkTheme` / `BlueTheme`.
- **Обновить футер** — ручное обновление с произвольным текстом.

## 📌 Замечания

1. **`updateFooterStatistics()` должен быть `virtual`** в
   `TableViewWithFooter.h`. Иначе переопределение в `CustomTableWidget`
   не сработает, и футер будет показывать только «Всего: N строк».

2. **Синхронизация числа колонок.** Если модель сбросилась и число
   колонок изменилось, `updateFooterStatistics()` вызывает
   `footer()->setColumnCount(columns)`. Без этого `setFooterTexts()`
   обрежет тексты по старому числу лейблов.

3. **Футер обновляется даже когда скрыт.** Это сделано намеренно:
   при показе футера не нужно ждать следующего изменения модели.

4. **`layoutChanged`** подключён на случай, если модель меняет структуру
   без `modelReset` (например, `QSortFilterProxyModel`).

## 📄 License

MIT