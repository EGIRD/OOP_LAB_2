#ifndef SHAPE_H
#define SHAPE_H

#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QPoint>
#include <QRect>

class Shape {
public:
    Shape();
    virtual ~Shape();

    virtual void draw(QPainter& painter) = 0;
    virtual void drawPreview(QPainter& painter, const QPoint& currentPoint) = 0;
    virtual void setStartPoint(const QPoint& point) = 0;
    virtual void setEndPoint(const QPoint& point) = 0;
    virtual bool contains(const QPoint& point) const = 0;
    virtual void move(int dx, int dy) = 0;
    virtual void rotate(double angle, const QPoint& center) = 0;
    virtual void resize(const QPoint& delta, int handle, const QRect& originalRect) = 0;
    virtual QRect getBoundingRect() const = 0;
    virtual QString getType() const = 0;
    virtual Shape* clone() const = 0;
    virtual QPoint getCenter() const = 0;

    void setPen(const QPen& pen) { m_pen = pen; }
    void setBrush(const QBrush& brush) { m_brush = brush; }
    QPen getPen() const { return m_pen; }
    QBrush getBrush() const { return m_brush; }
    void setSelected(bool selected) { m_selected = selected; }
    bool isSelected() const { return m_selected; }
    void setLayer(int layer) { m_layer = layer; }
    int getLayer() const { return m_layer; }

protected:
    QPen m_pen;
    QBrush m_brush;
    bool m_selected;
    int m_layer;
};

#endif // SHAPE_H
