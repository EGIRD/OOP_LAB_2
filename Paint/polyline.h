#ifndef POLYLINE_H
#define POLYLINE_H

#include "shape.h"

class Polyline : public Shape {
public:
    Polyline();
    ~Polyline();

    void draw(QPainter& painter) override;
    void drawPreview(QPainter& painter, const QPoint& currentPoint) override;
    void setStartPoint(const QPoint& point) override;
    void setEndPoint(const QPoint& point) override;
    void addPoint(const QPoint& point);
    bool contains(const QPoint& point) const override;
    void move(int dx, int dy) override;
    void rotate(double angle, const QPoint& center) override;
    void resize(const QPoint& delta, int handle, const QRect& originalRect) override;
    QRect getBoundingRect() const override;
    QString getType() const override { return "Polyline"; }
    Shape* clone() const override;
    void finishDrawing() { m_isDrawing = false; }
    bool isDrawing() const { return m_isDrawing; }
    QVector<QPoint> getPoints() const { return m_points; }
    QPoint getCenter() const override;

private:
    QVector<QPoint> m_points;
    bool m_isDrawing;
};

#endif // POLYLINE_H
