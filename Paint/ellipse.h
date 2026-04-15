#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "shape.h"

class EllipseShape : public Shape {
public:
    EllipseShape();
    ~EllipseShape();

    void draw(QPainter& painter) override;
    void drawPreview(QPainter& painter, const QPoint& currentPoint) override;
    void setStartPoint(const QPoint& point) override { m_topLeft = point; }
    void setEndPoint(const QPoint& point) override;
    bool contains(const QPoint& point) const override;
    void move(int dx, int dy) override;
    void rotate(double angle, const QPoint& center) override;
    void resize(const QPoint& delta, int handle, const QRect& originalRect) override;
    QRect getBoundingRect() const override;
    QString getType() const override { return "Ellipse"; }
    Shape* clone() const override;
    QPoint getCenter() const override;

private:
    QPoint m_topLeft;
    int m_width;
    int m_height;
    double m_angle;
};

#endif // ELLIPSE_H
