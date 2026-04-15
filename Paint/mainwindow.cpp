#include "mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QColorDialog>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), m_lineColor(Qt::black), m_fillColor(Qt::white) {
    setWindowTitle("Paint - Графический редактор");
    setMinimumSize(1200, 800);

    m_canvas = new CanvasWidget(this);
    setCentralWidget(m_canvas);

    createMenuBar();
    createToolBars();
    createDockWindows();
    setupConnections();

    statusBar()->showMessage("Готов");
}

MainWindow::~MainWindow() {}

void MainWindow::createMenuBar() {
    QMenu* fileMenu = menuBar()->addMenu("&Файл");
    fileMenu->addAction("Выход", this, &QWidget::close);

    QMenu* editMenu = menuBar()->addMenu("&Правка");
    m_undoAction = editMenu->addAction("Отменить (Ctrl+Z)");
    m_redoAction = editMenu->addAction("Повторить (Ctrl+Y)");
    editMenu->addSeparator();
    m_copyAction = editMenu->addAction("Копировать (Ctrl+C)");
    m_pasteAction = editMenu->addAction("Вставить (Ctrl+V)");
    editMenu->addSeparator();
    m_deleteAction = editMenu->addAction("Удалить (Del)");
    editMenu->addSeparator();
    m_rotateAction = editMenu->addAction("Повернуть на 90°");

    QMenu* helpMenu = menuBar()->addMenu("&Справка");
    helpMenu->addAction("О программе", [this]() {
        QMessageBox::about(this, "О программе",
                           "<h3>Paint - Графический редактор</h3>"
                           "<p>Версия 2.0</p>"
                           "<p><b>Функции:</b></p>"
                           "<ul>"
                           "<li>Рисование фигур (отрезок, ломаная, эллипс, прямоугольник, многоугольник)</li>"
                           "<li>Изменение цвета, толщины, размера</li>"
                           "<li>Перемещение мышью и клавишами (стрелки)</li>"
                           "<li>Вращение фигур (мышью или кнопками)</li>"
                           "<li>Слои (создание, удаление, порядок отображения)</li>"
                           "<li>Мультиселект (Ctrl+клик для добавления)</li>"
                           "<li>Отмена/повтор (Ctrl+Z/Ctrl+Y)</li>"
                           "</ul>");
    });
}

void MainWindow::createToolBars() {
    QToolBar* shapeToolBar = addToolBar("Фигуры");
    m_segmentAction = shapeToolBar->addAction("📏 Отрезок");
    m_polylineAction = shapeToolBar->addAction("📈 Ломаная");
    m_ellipseAction = shapeToolBar->addAction("⚪ Эллипс");
    m_rectangleAction = shapeToolBar->addAction("⬛ Прямоугольник");
    m_polygonAction = shapeToolBar->addAction("⬡ Шестиугольник");
    shapeToolBar->addSeparator();
    m_selectAction = shapeToolBar->addAction("🖱️ Выделение");

    QToolBar* propertyToolBar = addToolBar("Свойства");
    propertyToolBar->addWidget(new QLabel("Толщина:"));
    m_thicknessSpinBox = new QSpinBox();
    m_thicknessSpinBox->setRange(1, 20);
    m_thicknessSpinBox->setValue(2);
    propertyToolBar->addWidget(m_thicknessSpinBox);

    QPushButton* lineColorBtn = new QPushButton("🎨 Цвет линии");
    QPushButton* fillColorBtn = new QPushButton("🖌️ Цвет заливки");
    propertyToolBar->addWidget(lineColorBtn);
    propertyToolBar->addWidget(fillColorBtn);

    QToolBar* editToolBar = addToolBar("Правка");
    editToolBar->addAction(m_undoAction);
    editToolBar->addAction(m_redoAction);
    editToolBar->addSeparator();
    editToolBar->addAction(m_copyAction);
    editToolBar->addAction(m_pasteAction);
    editToolBar->addSeparator();
    editToolBar->addAction(m_deleteAction);

    QAction* deleteAllAction = editToolBar->addAction("🗑️ Удалить все");
    deleteAllAction->setToolTip("Удалить все фигуры с холста");
    connect(deleteAllAction, &QAction::triggered, this, &MainWindow::onDeleteAllShapes);

    editToolBar->addSeparator();

    QAction* rotateLeftAction = editToolBar->addAction("↺ -15°");
    QAction* rotateRightAction = editToolBar->addAction("↻ +15°");
    rotateLeftAction->setToolTip("Повернуть выделенные фигуры на 15° влево");
    rotateRightAction->setToolTip("Повернуть выделенные фигуры на 15° вправо");
    connect(rotateLeftAction, &QAction::triggered, [this]() { m_canvas->rotateSelectedShapesBy(-15.0); });
    connect(rotateRightAction, &QAction::triggered, [this]() { m_canvas->rotateSelectedShapesBy(15.0); });
    editToolBar->addAction(rotateLeftAction);
    editToolBar->addAction(rotateRightAction);

    editToolBar->addSeparator();
    editToolBar->addAction(m_rotateAction);

    connect(lineColorBtn, &QPushButton::clicked, this, &MainWindow::onColorLine);
    connect(fillColorBtn, &QPushButton::clicked, this, &MainWindow::onColorFill);

    m_segmentAction->setToolTip("Рисование отрезка");
    m_polylineAction->setToolTip("Рисование ломаной (ЛКМ - точки, ПКМ - завершить)");
    m_ellipseAction->setToolTip("Рисование эллипса");
    m_rectangleAction->setToolTip("Рисование прямоугольника");
    m_polygonAction->setToolTip("Рисование правильного шестиугольника");
    m_selectAction->setToolTip("Выделение фигур (Ctrl+клик - добавить к выделению)");
    m_undoAction->setToolTip("Отменить действие (Ctrl+Z)");
    m_redoAction->setToolTip("Повторить действие (Ctrl+Y)");
    m_rotateAction->setToolTip("Повернуть выделенные фигуры на 90°");
    m_deleteAction->setToolTip("Удалить выделенные фигуры");
    deleteAllAction->setToolTip("Удалить все фигуры");
}

void MainWindow::createDockWindows() {
    QDockWidget* layerDock = new QDockWidget("Слои", this);
    layerDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);

    QWidget* layerWidget = new QWidget();
    QVBoxLayout* layerLayout = new QVBoxLayout(layerWidget);

    layerLayout->addWidget(new QLabel("📁 Список слоев:"));
    m_layerListWidget = new QListWidget();
    m_layerListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    m_layerListWidget->setMaximumHeight(200);
    layerLayout->addWidget(m_layerListWidget);

    QHBoxLayout* orderLayout = new QHBoxLayout();
    m_layerUpBtn = new QPushButton("↑ Вверх");
    m_layerDownBtn = new QPushButton("↓ Вниз");
    m_layerUpBtn->setToolTip("Переместить слой выше");
    m_layerDownBtn->setToolTip("Переместить слой ниже");
    orderLayout->addWidget(m_layerUpBtn);
    orderLayout->addWidget(m_layerDownBtn);
    layerLayout->addLayout(orderLayout);

    layerLayout->addSpacing(10);
    layerLayout->addWidget(new QLabel("🎯 Текущий слой:"));
    m_layerComboBox = new QComboBox();
    m_layerComboBox->setToolTip("Выберите слой для рисования");
    layerLayout->addWidget(m_layerComboBox);

    layerLayout->addSpacing(10);

    QPushButton* createLayerBtn = new QPushButton("➕ Создать слой");
    QPushButton* deleteLayerBtn = new QPushButton("❌ Удалить слой");
    QPushButton* moveToLayerBtn = new QPushButton("📎 Переместить в слой");

    createLayerBtn->setToolTip("Создать новый слой");
    deleteLayerBtn->setToolTip("Удалить выбранный слой");
    moveToLayerBtn->setToolTip("Переместить выделенные фигуры в выбранный слой");

    layerLayout->addWidget(createLayerBtn);
    layerLayout->addWidget(deleteLayerBtn);
    layerLayout->addWidget(moveToLayerBtn);
    layerLayout->addStretch();

    layerDock->setWidget(layerWidget);
    addDockWidget(Qt::RightDockWidgetArea, layerDock);

    updateLayerList();

    connect(createLayerBtn, &QPushButton::clicked, this, &MainWindow::onCreateLayer);
    connect(deleteLayerBtn, &QPushButton::clicked, this, &MainWindow::onDeleteLayer);
    connect(moveToLayerBtn, &QPushButton::clicked, this, &MainWindow::onMoveToLayer);
    connect(m_layerUpBtn, &QPushButton::clicked, this, &MainWindow::onLayerUp);
    connect(m_layerDownBtn, &QPushButton::clicked, this, &MainWindow::onLayerDown);
    connect(m_layerListWidget, &QListWidget::currentRowChanged, this, &MainWindow::onLayerSelected);
    connect(m_layerComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onCurrentLayerChanged);
}

void MainWindow::setupConnections() {
    connect(m_segmentAction, &QAction::triggered, this, &MainWindow::onShapeSelected);
    connect(m_polylineAction, &QAction::triggered, this, &MainWindow::onShapeSelected);
    connect(m_ellipseAction, &QAction::triggered, this, &MainWindow::onShapeSelected);
    connect(m_rectangleAction, &QAction::triggered, this, &MainWindow::onShapeSelected);
    connect(m_polygonAction, &QAction::triggered, this, &MainWindow::onShapeSelected);
    connect(m_selectAction, &QAction::triggered, this, &MainWindow::onShapeSelected);

    connect(m_undoAction, &QAction::triggered, m_canvas, &CanvasWidget::onUndo);
    connect(m_redoAction, &QAction::triggered, m_canvas, &CanvasWidget::onRedo);
    connect(m_copyAction, &QAction::triggered, m_canvas, &CanvasWidget::copySelectedShapes);
    connect(m_pasteAction, &QAction::triggered, m_canvas, &CanvasWidget::pasteShapes);
    connect(m_deleteAction, &QAction::triggered, m_canvas, &CanvasWidget::deleteSelectedShapes);
    connect(m_rotateAction, &QAction::triggered, this, &MainWindow::onRotateShape);
    connect(m_thicknessSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::onThicknessChanged);
}

void MainWindow::updateLayerList() {
    m_layerListWidget->clear();
    m_layerComboBox->clear();
    for (Layer* layer : m_canvas->getLayerManager()->getLayers()) {
        QString name = layer->getName();
        m_layerListWidget->addItem(name);
        m_layerComboBox->addItem(name);
    }
    if (m_canvas->getLayerManager()->getCurrentLayer()) {
        int id = m_canvas->getLayerManager()->getCurrentLayer()->getId();
        for (int i = 0; i < m_canvas->getLayerManager()->getLayers().size(); ++i) {
            if (m_canvas->getLayerManager()->getLayers()[i]->getId() == id) {
                m_layerComboBox->setCurrentIndex(i);
                m_layerListWidget->setCurrentRow(i);
                break;
            }
        }
    }
}

void MainWindow::onShapeSelected() {
    QAction* action = qobject_cast<QAction*>(sender());
    DrawingMode mode = DrawingMode::None;
    QString modeName;

    if (action == m_segmentAction) {
        mode = DrawingMode::Segment;
        modeName = "Отрезок";
    } else if (action == m_polylineAction) {
        mode = DrawingMode::Polyline;
        modeName = "Ломаная";
    } else if (action == m_ellipseAction) {
        mode = DrawingMode::Ellipse;
        modeName = "Эллипс";
    } else if (action == m_rectangleAction) {
        mode = DrawingMode::Rectangle;
        modeName = "Прямоугольник";
    } else if (action == m_polygonAction) {
        mode = DrawingMode::Polygon;
        modeName = "Многоугольник";
    } else if (action == m_selectAction) {
        mode = DrawingMode::Select;
        modeName = "Выделение";
    }

    m_canvas->setDrawingMode(mode);
    statusBar()->showMessage(QString("Режим: %1").arg(modeName), 2000);
}

void MainWindow::onColorLine() {
    QColor color = QColorDialog::getColor(m_lineColor, this, "Выберите цвет линии");
    if (color.isValid()) {
        m_lineColor = color;
        QPen pen(m_lineColor, m_thicknessSpinBox->value());
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        m_canvas->changeSelectedPen(pen);
        m_canvas->setPen(pen);
        statusBar()->showMessage("Цвет линии изменен", 1500);
    }
}

void MainWindow::onColorFill() {
    QColor color = QColorDialog::getColor(m_fillColor, this, "Выберите цвет заливки");
    if (color.isValid()) {
        m_fillColor = color;
        QBrush brush(m_fillColor, Qt::SolidPattern);
        m_canvas->changeSelectedBrush(brush);
        m_canvas->setBrush(brush);
        statusBar()->showMessage("Цвет заливки изменен", 1500);
    }
}

void MainWindow::onThicknessChanged(int value) {
    QPen pen(m_lineColor, value);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    m_canvas->changeSelectedPen(pen);
    m_canvas->setPen(pen);
    statusBar()->showMessage(QString("Толщина линии: %1").arg(value), 1000);
}

void MainWindow::onDeleteShape() {
    m_canvas->deleteSelectedShapes();
    statusBar()->showMessage("Выделенные фигуры удалены", 1500);
}

void MainWindow::onDeleteAllShapes() {
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Удалить все",
        "Вы действительно хотите удалить все фигуры?",
        QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        m_canvas->deleteAllShapes();
        statusBar()->showMessage("Все фигуры удалены", 2000);
    }
}

void MainWindow::onCopyShape() {
    m_canvas->copySelectedShapes();
    statusBar()->showMessage("Фигуры скопированы", 1500);
}

void MainWindow::onPasteShape() {
    m_canvas->pasteShapes();
    statusBar()->showMessage("Фигуры вставлены", 1500);
}

void MainWindow::onRotateShape() {
    m_canvas->rotateSelectedShapes(90.0);
    statusBar()->showMessage("Фигуры повернуты на 90°", 1500);
}

void MainWindow::onCreateLayer() {
    bool ok;
    QString name = QInputDialog::getText(this, "Новый слой", "Название:", QLineEdit::Normal,
                                         QString("Слой %1").arg(m_layerComboBox->count() + 1), &ok);
    if (ok && !name.isEmpty()) {
        m_canvas->getLayerManager()->addLayer(name);
        updateLayerList();
        statusBar()->showMessage(QString("Создан слой: %1").arg(name), 2000);
    }
}

void MainWindow::onDeleteLayer() {
    int row = m_layerListWidget->currentRow();
    if (row >= 0 && m_canvas->getLayerManager()->getLayers().size() > 1) {
        QString layerName = m_canvas->getLayerManager()->getLayers()[row]->getName();
        int shapeCount = m_canvas->getLayerManager()->getLayers()[row]->getShapes().size();

        QString targetLayerName = m_canvas->getLayerManager()->getLayers()[row == 0 ? 1 : 0]->getName();

        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "Удаление слоя",
            QString("Вы действительно хотите удалить слой \"%1\"?\n%2 фигур будут перемещены в слой \"%3\".")
                .arg(layerName).arg(shapeCount).arg(targetLayerName),
            QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            int id = m_canvas->getLayerManager()->getLayers()[row]->getId();
            m_canvas->getLayerManager()->removeLayer(id);
            updateLayerList();
            m_canvas->refreshView();
            statusBar()->showMessage(QString("✓ Слой удален: %1, фигуры перемещены в слой \"%2\"")
                                         .arg(layerName).arg(targetLayerName), 3000);
        }
    } else if (m_canvas->getLayerManager()->getLayers().size() <= 1) {
        statusBar()->showMessage("⚠ Нельзя удалить последний слой", 2000);
    } else {
        statusBar()->showMessage("⚠ Выберите слой для удаления", 1500);
    }
}

void MainWindow::onLayerUp() {
    int row = m_layerListWidget->currentRow();
    if (row > 0) {
        int id = m_canvas->getLayerManager()->getLayers()[row]->getId();
        m_canvas->getLayerManager()->moveLayerUp(id);
        updateLayerList();
        m_layerListWidget->setCurrentRow(row - 1);
        statusBar()->showMessage("Слой перемещен вверх", 1000);
        m_canvas->refreshView();
    }
}

void MainWindow::onLayerDown() {
    int row = m_layerListWidget->currentRow();
    if (row >= 0 && row < m_canvas->getLayerManager()->getLayers().size() - 1) {
        int id = m_canvas->getLayerManager()->getLayers()[row]->getId();
        m_canvas->getLayerManager()->moveLayerDown(id);
        updateLayerList();
        m_layerListWidget->setCurrentRow(row + 1);
        statusBar()->showMessage("Слой перемещен вниз", 1000);
        m_canvas->refreshView();
    }
}

void MainWindow::onLayerSelected(int row) {
    if (row >= 0 && row < m_canvas->getLayerManager()->getLayers().size()) {
        int id = m_canvas->getLayerManager()->getLayers()[row]->getId();
        m_canvas->getLayerManager()->setCurrentLayer(id);
        m_layerComboBox->setCurrentIndex(row);
        statusBar()->showMessage(QString("Выбран слой: %1").arg(m_layerListWidget->item(row)->text()), 1000);
        m_canvas->refreshView();
    }
}

void MainWindow::onCurrentLayerChanged(int index) {
    if (index >= 0 && index < m_canvas->getLayerManager()->getLayers().size()) {
        int id = m_canvas->getLayerManager()->getLayers()[index]->getId();
        m_canvas->getLayerManager()->setCurrentLayer(id);
        m_layerListWidget->setCurrentRow(index);
        statusBar()->showMessage(QString("Текущий слой: %1").arg(m_layerComboBox->currentText()), 1000);
    }
}

void MainWindow::onMoveToLayer() {
    if (m_canvas->getSelectedShapes().isEmpty()) {
        statusBar()->showMessage("Сначала выберите фигуры", 2000);
        return;
    }

    int targetLayer = m_layerComboBox->currentIndex();
    if (targetLayer >= 0) {
        QString layerName = m_layerComboBox->currentText();
        int targetId = m_canvas->getLayerManager()->getLayers()[targetLayer]->getId();
        int count = 0;

        for (Shape* shape : m_canvas->getSelectedShapes()) {
            m_canvas->getLayerManager()->moveShapeToLayer(shape, targetId);
            count++;
        }

        m_canvas->refreshView();
        statusBar()->showMessage(QString("Перемещено %1 фигур в слой: %2").arg(count).arg(layerName), 2000);
    }
}
