#include "ellipse.h"
#include <QtMath>

EllipseShape::EllipseShape() : m_width(100), m_height(100), m_angle(0) {
    m_topLeft = QPoint(0, 0);
}
EllipseShape::~EllipseShape() {}

void EllipseShape::setEndPoint(const QPoint& point) {
    m_width = point.x() - m_topLeft.x();
    m_height = point.y() - m_topLeft.y();
    if (m_width < 5) m_width = 5;
    if (m_height < 5) m_height = 5;
}

void EllipseShape::draw(QPainter& painter) {
    painter.save();
    QRect rect = getBoundingRect();
    QPoint center = rect.center();
    painter.translate(center);
    painter.rotate(m_angle);
    painter.translate(-center);

    painter.drawEllipse(m_topLeft.x(), m_topLeft.y(), m_width, m_height);

    painter.restore();
}

void EllipseShape::drawPreview(QPainter& painter, const QPoint& currentPoint) {
    int w = currentPoint.x() - m_topLeft.x();
    int h = currentPoint.y() - m_topLeft.y();
    if (w < 5) w = 5;
    if (h < 5) h = 5;
    painter.drawEllipse(m_topLeft.x(), m_topLeft.y(), w, h);
}

bool EllipseShape::contains(const QPoint& point) const {
    QRect rect = getBoundingRect();
    QPoint center = rect.center();

    double rad = qDegreesToRadians(-m_angle);
    double cosA = qCos(rad), sinA = qSin(rad);
    double x = point.x() - center.x();
    double y = point.y() - center.y();
    double newX = x * cosA - y * sinA;
    double newY = x * sinA + y * cosA;
    QPoint rotatedPoint(center.x() + newX, center.y() + newY);

    double rx = rect.width() / 2.0;
    double ry = rect.height() / 2.0;
    if (rx == 0 || ry == 0) return false;

    double dx = (rotatedPoint.x() - center.x()) / rx;
    double dy = (rotatedPoint.y() - center.y()) / ry;
    return (dx * dx + dy * dy) <= 1.0;
}

void EllipseShape::move(int dx, int dy) {
    m_topLeft += QPoint(dx, dy);
}

void EllipseShape::rotate(double angle, const QPoint& /*center*/) {
    m_angle += angle;
    if (m_angle >= 360) m_angle -= 360;
    if (m_angle < 0) m_angle += 360;
}

void EllipseShape::resize(const QPoint& delta, int handle, const QRect& originalRect) {
    int newWidth = m_width;
    int newHeight = m_height;
    QPoint newTopLeft = m_topLeft;

    switch(handle) {
    case 0: // top-left
        newWidth = originalRect.width() - delta.x();
        newHeight = originalRect.height() - delta.y();
        newTopLeft = QPoint(originalRect.left() + delta.x(), originalRect.top() + delta.y());
        break;
    case 1: // top-right
        newWidth = originalRect.width() + delta.x();
        newHeight = originalRect.height() - delta.y();
        newTopLeft = QPoint(originalRect.left(), originalRect.top() + delta.y());
        break;
    case 2: // bottom-left
        newWidth = originalRect.width() - delta.x();
        newHeight = originalRect.height() + delta.y();
        newTopLeft = QPoint(originalRect.left() + delta.x(), originalRect.top());
        break;
    case 3: // bottom-right
        newWidth = originalRect.width() + delta.x();
        newHeight = originalRect.height() + delta.y();
        newTopLeft = originalRect.topLeft();
        break;
    }

    if (newWidth >= 10 && newHeight >= 10) {
        m_width = newWidth;
        m_height = newHeight;
        m_topLeft = newTopLeft;
    }
}

QRect EllipseShape::getBoundingRect() const {
    return QRect(m_topLeft.x(), m_topLeft.y(), m_width, m_height);
}

Shape* EllipseShape::clone() const {
    EllipseShape* e = new EllipseShape();
    e->m_topLeft = m_topLeft;
    e->m_width = m_width;
    e->m_height = m_height;
    e->m_angle = m_angle;
    e->setPen(m_pen);
    e->setBrush(m_brush);
    return e;
}

QPoint EllipseShape::getCenter() const {
    return getBoundingRect().center();
}
