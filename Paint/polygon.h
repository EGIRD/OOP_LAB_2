#ifndef POLYGON_H
#define POLYGON_H

#include "shape.h"

class PolygonShape : public Shape {
public:
    PolygonShape();
    ~PolygonShape();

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
    QString getType() const override { return "Polygon"; }
    Shape* clone() const override;
    void finishDrawing() { m_isDrawing = false; }
    bool isDrawing() const { return m_isDrawing; }
    QVector<QPoint> getPoints() const { return m_points; }
    QPoint getCenter() const override;
    void makeHexagon(const QPoint& center, int radius);

private:
    QVector<QPoint> m_points;
    QPoint m_center;
    int m_radius;
    double m_angle;
    bool m_isDrawing;
    QPoint m_startPoint;
};

#endif // POLYGON_H
