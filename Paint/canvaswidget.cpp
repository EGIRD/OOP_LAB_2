#include "canvaswidget.h"
#include "segment.h"
#include "polyline.h"
#include "ellipse.h"
#include "rectangle.h"
#include "polygon.h"
#include <QPainter>
#include <QtMath>
#include <QMessageBox>

CanvasWidget::CanvasWidget(QWidget* parent)
    : QWidget(parent), m_currentMode(DrawingMode::None), m_currentShape(nullptr)
    , m_isDrawing(false), m_isSelecting(false), m_isResizing(false), m_resizingShape(nullptr) {
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(800, 600);
    setStyleSheet("background-color: white;");
    m_currentPen = QPen(Qt::black, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    m_currentBrush = QBrush(Qt::white, Qt::SolidPattern);
}

CanvasWidget::~CanvasWidget() {
    qDeleteAll(m_shapes);
    qDeleteAll(m_clipboard);
}

void CanvasWidget::setDrawingMode(DrawingMode mode) {
    m_currentMode = mode;
    if (mode != DrawingMode::Select) {
        clearSelection();
    }
    update();
}

void CanvasWidget::setPen(const QPen& pen) { m_currentPen = pen; }
void CanvasWidget::setBrush(const QBrush& brush) { m_currentBrush = brush; }

void CanvasWidget::changeSelectedPen(const QPen& pen) {
    if (!m_selectedShapes.isEmpty()) {
        for (Shape* shape : m_selectedShapes) {
            m_commandManager.executeCommand(new ModifyShapeCommand(shape, pen, shape->getBrush()));
        }
        update();
    }
}

void CanvasWidget::changeSelectedBrush(const QBrush& brush) {
    if (!m_selectedShapes.isEmpty()) {
        for (Shape* shape : m_selectedShapes) {
            m_commandManager.executeCommand(new ModifyShapeCommand(shape, shape->getPen(), brush));
        }
        update();
    }
}

void CanvasWidget::deleteAllShapes() {
    if (!m_shapes.isEmpty()) {
        m_commandManager.executeCommand(new RemoveAllShapesCommand(m_shapes));
        for (Layer* layer : m_layerManager.getLayers()) {
            layer->clearShapes();
        }
        clearSelection();
        update();
    }
}

void CanvasWidget::rotateSelectedShapes(double angle) {
    if (!m_selectedShapes.isEmpty()) {
        QRect boundingRect;
        for (Shape* shape : m_selectedShapes) {
            boundingRect = boundingRect.united(shape->getBoundingRect());
        }
        QPoint center = boundingRect.center();

        for (Shape* shape : m_selectedShapes) {
            shape->rotate(angle, center);
        }
        update();
    }
}

void CanvasWidget::rotateSelectedShapesBy(double angle) {
    rotateSelectedShapes(angle);
}

void CanvasWidget::startResize(Shape* shape, const QPoint& point, int handle) {
    m_isResizing = true;
    m_resizingShape = shape;
    m_resizeStartPoint = point;
    m_resizeHandle = handle;
}

void CanvasWidget::stopResize() {
    m_isResizing = false;
    m_resizingShape = nullptr;
}

void CanvasWidget::drawRotationArrows(QPainter& painter, const QRect& rect) {
    int centerX = rect.center().x();
    int topY = rect.top() - 20;

    QPolygon leftArrow;
    leftArrow << QPoint(centerX - 20, topY)
              << QPoint(centerX - 20, topY - 8)
              << QPoint(centerX - 30, topY - 8)
              << QPoint(centerX - 30, topY - 15)
              << QPoint(centerX - 40, topY)
              << QPoint(centerX - 30, topY + 15)
              << QPoint(centerX - 30, topY + 8)
              << QPoint(centerX - 20, topY + 8);

    QPolygon rightArrow;
    rightArrow << QPoint(centerX + 20, topY)
               << QPoint(centerX + 20, topY - 8)
               << QPoint(centerX + 30, topY - 8)
               << QPoint(centerX + 30, topY - 15)
               << QPoint(centerX + 40, topY)
               << QPoint(centerX + 30, topY + 15)
               << QPoint(centerX + 30, topY + 8)
               << QPoint(centerX + 20, topY + 8);

    painter.setBrush(QBrush(Qt::green));
    painter.setPen(QPen(Qt::darkGreen, 2));
    painter.drawPolygon(leftArrow);
    painter.drawPolygon(rightArrow);
}

bool CanvasWidget::isOnLeftArrow(const QPoint& pos, const QRect& rect) {
    int centerX = rect.center().x();
    int topY = rect.top() - 20;
    return (pos.x() >= centerX - 40 && pos.x() <= centerX - 20 &&
            pos.y() >= topY - 15 && pos.y() <= topY + 15);
}

bool CanvasWidget::isOnRightArrow(const QPoint& pos, const QRect& rect) {
    int centerX = rect.center().x();
    int topY = rect.top() - 20;
    return (pos.x() >= centerX + 20 && pos.x() <= centerX + 40 &&
            pos.y() >= topY - 15 && pos.y() <= topY + 15);
}

int CanvasWidget::getResizeHandle(const QPoint& pos, const QRect& rect) {
    if (QRect(rect.left() - 5, rect.top() - 5, 10, 10).contains(pos)) return 0; // top-left
    if (QRect(rect.right() - 5, rect.top() - 5, 10, 10).contains(pos)) return 1; // top-right
    if (QRect(rect.left() - 5, rect.bottom() - 5, 10, 10).contains(pos)) return 2; // bottom-left
    if (QRect(rect.right() - 5, rect.bottom() - 5, 10, 10).contains(pos)) return 3; // bottom-right
    return -1;
}

void CanvasWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.fillRect(rect(), Qt::white);
    painter.setRenderHint(QPainter::Antialiasing);

    // Рисуем фигуры по слоям
    for (Layer* layer : m_layerManager.getLayers()) {
        if (layer->isVisible()) {
            for (Shape* shape : layer->getShapes()) {
                if (shape->isSelected()) {
                    QPen pen = shape->getPen();
                    pen.setWidth(pen.width() + 2);
                    pen.setColor(Qt::blue);
                    painter.setPen(pen);

                    QRect rect = shape->getBoundingRect();
                    painter.setPen(QPen(Qt::blue, 2));
                    painter.setBrush(Qt::white);
                    painter.drawRect(rect.left() - 4, rect.top() - 4, 8, 8);
                    painter.drawRect(rect.right() - 4, rect.top() - 4, 8, 8);
                    painter.drawRect(rect.left() - 4, rect.bottom() - 4, 8, 8);
                    painter.drawRect(rect.right() - 4, rect.bottom() - 4, 8, 8);

                    drawRotationArrows(painter, rect);
                } else {
                    painter.setPen(shape->getPen());
                }
                painter.setBrush(shape->getBrush());
                shape->draw(painter);
            }
        }
    }

    if (m_isSelecting && !m_selectionRect.isNull()) {
        painter.setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter.setBrush(QBrush(QColor(0, 0, 255, 50)));
        painter.drawRect(m_selectionRect);
    }

    if (m_isDrawing && m_currentShape) {
        painter.setPen(m_currentPen);
        painter.setBrush(m_currentBrush);
        m_currentShape->drawPreview(painter, m_lastPoint);
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        // Проверяем стрелки вращения
        if (m_currentMode == DrawingMode::Select && !m_selectedShapes.isEmpty()) {
            for (Shape* shape : m_selectedShapes) {
                QRect rect = shape->getBoundingRect();
                if (isOnLeftArrow(event->pos(), rect)) {
                    rotateSelectedShapes(-15.0);
                    return;
                }
                if (isOnRightArrow(event->pos(), rect)) {
                    rotateSelectedShapes(15.0);
                    return;
                }
            }
        }

        // Проверяем изменение размера
        if (m_currentMode == DrawingMode::Select && !m_selectedShapes.isEmpty()) {
            for (Shape* shape : m_selectedShapes) {
                QRect rect = shape->getBoundingRect();
                int handle = getResizeHandle(event->pos(), rect);
                if (handle != -1) {
                    startResize(shape, event->pos(), handle);
                    return;
                }
            }
        }

        if (m_currentMode == DrawingMode::Select) {
            Shape* clicked = getShapeAt(event->pos());
            if (clicked) {
                if (event->modifiers() & Qt::ControlModifier) {
                    clicked->setSelected(!clicked->isSelected());
                    if (clicked->isSelected()) m_selectedShapes.append(clicked);
                    else m_selectedShapes.removeAll(clicked);
                } else if (!clicked->isSelected()) {
                    clearSelection();
                    clicked->setSelected(true);
                    m_selectedShapes.append(clicked);
                }
                m_lastPoint = event->pos();
                update();
            } else if (!(event->modifiers() & Qt::ControlModifier)) {
                m_isSelecting = true;
                m_selectionStart = event->pos();
                m_selectionRect = QRect(m_selectionStart, QSize(0, 0));
            }
        }
        else if (m_currentMode == DrawingMode::Polygon) {
            // Шестиугольник - рисуется как эллипс (зажимаем и тянем)
            m_isDrawing = true;
            m_startPoint = event->pos();
            m_currentShape = new PolygonShape();
            if (m_currentShape) {
                m_currentShape->setPen(m_currentPen);
                m_currentShape->setBrush(m_currentBrush);
                m_currentShape->setStartPoint(m_startPoint);
            }
        }
        else if (m_currentMode == DrawingMode::Polyline) {
            // Ломаная - кликами добавляем точки
            if (!m_isDrawing) {
                m_isDrawing = true;
                m_startPoint = event->pos();
                m_currentShape = new Polyline();
                if (m_currentShape) {
                    m_currentShape->setPen(m_currentPen);
                    m_currentShape->setBrush(m_currentBrush);
                    m_currentShape->setStartPoint(m_startPoint);
                }
            } else {
                if (m_currentShape) {
                    dynamic_cast<Polyline*>(m_currentShape)->addPoint(event->pos());
                    update();
                }
            }
        }
        else {
            // Отрезок, эллипс, прямоугольник
            m_isDrawing = true;
            m_startPoint = event->pos();
            switch (m_currentMode) {
            case DrawingMode::Segment: m_currentShape = new Segment(); break;
            case DrawingMode::Ellipse: m_currentShape = new EllipseShape(); break;
            case DrawingMode::Rectangle: m_currentShape = new RectangleShape(); break;
            default: break;
            }
            if (m_currentShape) {
                m_currentShape->setPen(m_currentPen);
                m_currentShape->setBrush(m_currentBrush);
                m_currentShape->setStartPoint(m_startPoint);
            }
        }
    }
    else if (event->button() == Qt::RightButton && m_isDrawing &&
             m_currentMode == DrawingMode::Polyline) {
        // Завершаем ломаную правой кнопкой
        if (m_currentShape) {
            dynamic_cast<Polyline*>(m_currentShape)->finishDrawing();
            int pointCount = dynamic_cast<Polyline*>(m_currentShape)->getPoints().size();
            if (pointCount >= 2) {
                m_commandManager.executeCommand(new AddShapeCommand(m_currentShape, m_shapes));
                if (m_layerManager.getCurrentLayer()) {
                    m_layerManager.getCurrentLayer()->addShape(m_currentShape);
                }
            } else {
                delete m_currentShape;
            }
            m_currentShape = nullptr;
            m_isDrawing = false;
            update();
        }
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* event) {
    if (m_isResizing && m_resizingShape) {
        QPoint delta = event->pos() - m_resizeStartPoint;
        QRect originalRect = m_resizingShape->getBoundingRect();
        m_commandManager.executeCommand(new ResizeShapeCommand(m_resizingShape, delta, m_resizeHandle, originalRect));
        m_resizeStartPoint = event->pos();
        update();
    } else if (m_isDrawing && m_currentShape) {
        m_lastPoint = event->pos();
        update();
    } else if (m_isSelecting) {
        m_selectionRect = QRect(m_selectionStart, event->pos()).normalized();
        update();
    } else if (m_currentMode == DrawingMode::Select && !m_selectedShapes.isEmpty() && (event->buttons() & Qt::LeftButton)) {
        int dx = event->pos().x() - m_lastPoint.x();
        int dy = event->pos().y() - m_lastPoint.y();
        if (dx != 0 || dy != 0) moveSelectedShapes(dx, dy);
        m_lastPoint = event->pos();
    } else {
        m_lastPoint = event->pos();
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (m_isResizing) {
            stopResize();
        }
        else if (m_isDrawing && m_currentShape && m_currentMode == DrawingMode::Polygon) {
            // Шестиугольник - завершаем рисование
            m_currentShape->setEndPoint(event->pos());
            m_commandManager.executeCommand(new AddShapeCommand(m_currentShape, m_shapes));
            if (m_layerManager.getCurrentLayer()) {
                m_layerManager.getCurrentLayer()->addShape(m_currentShape);
            }
            m_currentShape = nullptr;
            m_isDrawing = false;
            update();
        }
        else if (m_isDrawing && m_currentShape &&
                 m_currentMode != DrawingMode::Polyline && m_currentMode != DrawingMode::Polygon) {
            // Для отрезка, эллипса, прямоугольника
            m_currentShape->setEndPoint(event->pos());
            m_commandManager.executeCommand(new AddShapeCommand(m_currentShape, m_shapes));
            if (m_layerManager.getCurrentLayer()) {
                m_layerManager.getCurrentLayer()->addShape(m_currentShape);
            }
            m_currentShape = nullptr;
            m_isDrawing = false;
            update();
        }
        else if (m_isSelecting) {
            selectShapes(m_selectionRect);
            m_isSelecting = false;
            m_selectionRect = QRect();
            update();
        }
    }
}

void CanvasWidget::wheelEvent(QWheelEvent* event) {
    if (m_currentMode == DrawingMode::Select && !m_selectedShapes.isEmpty()) {
        int delta = event->angleDelta().y();
        if (delta > 0) {
            rotateSelectedShapes(10.0);
        } else if (delta < 0) {
            rotateSelectedShapes(-10.0);
        }
    }
    event->accept();
}

void CanvasWidget::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape && m_isDrawing) {
        if (m_currentShape) delete m_currentShape;
        m_currentShape = nullptr;
        m_isDrawing = false;
        update();
    } else if (event->modifiers() & Qt::ControlModifier) {
        if (event->key() == Qt::Key_Z) onUndo();
        else if (event->key() == Qt::Key_Y) onRedo();
        else if (event->key() == Qt::Key_C) copySelectedShapes();
        else if (event->key() == Qt::Key_V) pasteShapes();
    } else if (event->key() == Qt::Key_Delete) {
        deleteSelectedShapes();
    } else if (event->key() == Qt::Key_R && !m_selectedShapes.isEmpty()) {
        rotateSelectedShapes(15.0);
    } else {
        int dx = 0, dy = 0;
        switch (event->key()) {
        case Qt::Key_Left: dx = -1; break;
        case Qt::Key_Right: dx = 1; break;
        case Qt::Key_Up: dy = -1; break;
        case Qt::Key_Down: dy = 1; break;
        }
        if (dx != 0 || dy != 0) moveSelectedShapes(dx, dy);
    }
}

void CanvasWidget::moveSelectedShapes(int dx, int dy) {
    if (!m_selectedShapes.isEmpty()) {
        m_commandManager.executeCommand(new MoveShapeCommand(m_selectedShapes, dx, dy));
        update();
    }
}

void CanvasWidget::deleteSelectedShapes() {
    if (!m_selectedShapes.isEmpty()) {
        for (Layer* layer : m_layerManager.getLayers()) {
            for (Shape* shape : m_selectedShapes) {
                layer->removeShape(shape);
            }
        }
        m_commandManager.executeCommand(new RemoveShapeCommand(m_selectedShapes, m_shapes));
        m_selectedShapes.clear();
        update();
    }
}

void CanvasWidget::copySelectedShapes() {
    qDeleteAll(m_clipboard);
    m_clipboard.clear();
    for (Shape* shape : m_selectedShapes) {
        m_clipboard.append(shape->clone());
    }
}

void CanvasWidget::pasteShapes() {
    for (Shape* shape : m_clipboard) {
        Shape* clone = shape->clone();
        clone->move(10, 10);
        m_commandManager.executeCommand(new AddShapeCommand(clone, m_shapes));
        if (m_layerManager.getCurrentLayer()) {
            m_layerManager.getCurrentLayer()->addShape(clone);
        }
    }
    update();
}

void CanvasWidget::selectShapes(const QRect& selectionRect) {
    clearSelection();
    for (Layer* layer : m_layerManager.getLayers()) {
        for (Shape* shape : layer->getShapes()) {
            QRect rect = shape->getBoundingRect();
            if (selectionRect.intersects(rect)) {
                shape->setSelected(true);
                m_selectedShapes.append(shape);
            }
        }
    }
}

void CanvasWidget::clearSelection() {
    for (Shape* shape : m_selectedShapes) {
        shape->setSelected(false);
    }
    m_selectedShapes.clear();
}

Shape* CanvasWidget::getShapeAt(const QPoint& point) {
    QVector<Layer*> layers = m_layerManager.getLayers();
    for (int l = layers.size() - 1; l >= 0; --l) {
        for (int i = layers[l]->getShapes().size() - 1; i >= 0; --i) {
            if (layers[l]->getShapes()[i]->contains(point)) {
                return layers[l]->getShapes()[i];
            }
        }
    }
    return nullptr;
}

void CanvasWidget::onUndo() {
    m_commandManager.undo();
    clearSelection();
    update();
}

void CanvasWidget::onRedo() {
    m_commandManager.redo();
    clearSelection();
    update();
}
