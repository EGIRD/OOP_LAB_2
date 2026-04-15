#ifndef SEGMENT_H
#define SEGMENT_H

#include "shape.h"

class Segment : public Shape {
public:
    Segment();
    ~Segment();

    void draw(QPainter& painter) override;
    void drawPreview(QPainter& painter, const QPoint& currentPoint) override;
    void setStartPoint(const QPoint& point) override { m_start = point; }
    void setEndPoint(const QPoint& point) override { m_end = point; }
    bool contains(const QPoint& point) const override;
    void move(int dx, int dy) override;
    void rotate(double angle, const QPoint& center) override;
    void resize(const QPoint& delta, int handle, const QRect& originalRect) override;
    QRect getBoundingRect() const override;
    QString getType() const override { return "Segment"; }
    Shape* clone() const override;
    QPoint getCenter() const override;

private:
    QPoint m_start;
    QPoint m_end;
};

#endif // SEGMENT_H
