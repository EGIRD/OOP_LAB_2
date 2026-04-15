#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QWheelEvent>
#include "shape.h"
#include "command.h"
#include "layer.h"

enum class DrawingMode { None, Segment, Polyline, Ellipse, Rectangle, Polygon, Select };

class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget* parent = nullptr);
    ~CanvasWidget();

    void setDrawingMode(DrawingMode mode);
    void setPen(const QPen& pen);
    void setBrush(const QBrush& brush);
    void deleteSelectedShapes();
    void deleteAllShapes();
    void copySelectedShapes();
    void pasteShapes();
    void rotateSelectedShapes(double angle);
    void rotateSelectedShapesBy(double angle);
    void changeSelectedPen(const QPen& pen);
    void changeSelectedBrush(const QBrush& brush);
    QVector<Shape*> getSelectedShapes() const { return m_selectedShapes; }
    LayerManager* getLayerManager() { return &m_layerManager; }
    void refreshView() { update(); }

public slots:
    void onUndo();
    void onRedo();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void selectShapes(const QRect& selectionRect);
    void moveSelectedShapes(int dx, int dy);
    void clearSelection();
    Shape* getShapeAt(const QPoint& point);
    void startResize(Shape* shape, const QPoint& point, int handle);
    void stopResize();
    void drawRotationArrows(QPainter& painter, const QRect& rect);
    bool isOnLeftArrow(const QPoint& pos, const QRect& rect);
    bool isOnRightArrow(const QPoint& pos, const QRect& rect);
    int getResizeHandle(const QPoint& pos, const QRect& rect);

    DrawingMode m_currentMode;
    QPen m_currentPen;
    QBrush m_currentBrush;

    QVector<Shape*> m_shapes;
    Shape* m_currentShape;
    QVector<Shape*> m_selectedShapes;

    QPoint m_startPoint;
    QPoint m_lastPoint;
    bool m_isDrawing;
    bool m_isSelecting;
    QPoint m_selectionStart;
    QRect m_selectionRect;

    QVector<Shape*> m_clipboard;
    CommandManager m_commandManager;
    LayerManager m_layerManager;

    bool m_isResizing;
    Shape* m_resizingShape;
    QPoint m_resizeStartPoint;
    int m_resizeHandle;
};

#endif // CANVASWIDGET_H
