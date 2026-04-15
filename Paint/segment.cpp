#include "segment.h"
#include <QtMath>

Segment::Segment() {}
Segment::~Segment() {}

void Segment::draw(QPainter& painter) { painter.drawLine(m_start, m_end); }
void Segment::drawPreview(QPainter& painter, const QPoint& currentPoint) { painter.drawLine(m_start, currentPoint); }

bool Segment::contains(const QPoint& point) const {
    int tolerance = 8;
    QLineF line(m_start, m_end);
    double lineLength = line.length();
    if (lineLength == 0) return false;

    double t = ((point.x() - m_start.x()) * (m_end.x() - m_start.x()) +
                (point.y() - m_start.y()) * (m_end.y() - m_start.y())) / (lineLength * lineLength);

    if (t < 0) t = 0;
    if (t > 1) t = 1;

    double closestX = m_start.x() + t * (m_end.x() - m_start.x());
    double closestY = m_start.y() + t * (m_end.y() - m_start.y());

    double dist = sqrt((point.x() - closestX) * (point.x() - closestX) +
                       (point.y() - closestY) * (point.y() - closestY));

    return dist <= tolerance;
}

void Segment::move(int dx, int dy) {
    m_start += QPoint(dx, dy);
    m_end += QPoint(dx, dy);
}

void Segment::rotate(double angle, const QPoint& center) {
    double rad = qDegreesToRadians(angle);
    double cosA = qCos(rad), sinA = qSin(rad);

    double startX = m_start.x() - center.x();
    double startY = m_start.y() - center.y();
    double newStartX = startX * cosA - startY * sinA;
    double newStartY = startX * sinA + startY * cosA;
    m_start = QPoint(center.x() + newStartX, center.y() + newStartY);

    double endX = m_end.x() - center.x();
    double endY = m_end.y() - center.y();
    double newEndX = endX * cosA - endY * sinA;
    double newEndY = endX * sinA + endY * cosA;
    m_end = QPoint(center.x() + newEndX, center.y() + newEndY);
}

void Segment::resize(const QPoint& delta, int handle, const QRect& originalRect) {
    Q_UNUSED(originalRect);
    switch(handle) {
    case 0: // start point
        m_start += delta;
        break;
    case 1: // end point
        m_end += delta;
        break;
    case 2: // both
        m_start += delta;
        m_end += delta;
        break;
    case 3: // center
        m_start += delta;
        m_end += delta;
        break;
    }
}

QRect Segment::getBoundingRect() const {
    return QRect(qMin(m_start.x(), m_end.x()), qMin(m_start.y(), m_end.y()),
                 qAbs(m_end.x() - m_start.x()), qAbs(m_end.y() - m_start.y()));
}

Shape* Segment::clone() const {
    Segment* s = new Segment();
    s->m_start = m_start;
    s->m_end = m_end;
    s->setPen(m_pen);
    s->setBrush(m_brush);
    return s;
}

QPoint Segment::getCenter() const {
    return QPoint((m_start.x() + m_end.x()) / 2, (m_start.y() + m_end.y()) / 2);
}
