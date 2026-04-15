#include "rectangle.h"
#include <QtMath>

RectangleShape::RectangleShape() : m_width(100), m_height(100), m_angle(0) {
    m_topLeft = QPoint(0, 0);
}
RectangleShape::~RectangleShape() {}

void RectangleShape::setEndPoint(const QPoint& point) {
    m_width = point.x() - m_topLeft.x();
    m_height = point.y() - m_topLeft.y();
    if (m_width < 5) m_width = 5;
    if (m_height < 5) m_height = 5;
}

void RectangleShape::draw(QPainter& painter) {
    painter.save();
    QRect rect = getBoundingRect();
    QPoint center = rect.center();
    painter.translate(center);
    painter.rotate(m_angle);
    painter.translate(-center);

    painter.drawRect(m_topLeft.x(), m_topLeft.y(), m_width, m_height);

    painter.restore();
}

void RectangleShape::drawPreview(QPainter& painter, const QPoint& currentPoint) {
    int w = currentPoint.x() - m_topLeft.x();
    int h = currentPoint.y() - m_topLeft.y();
    if (w < 5) w = 5;
    if (h < 5) h = 5;
    painter.drawRect(m_topLeft.x(), m_topLeft.y(), w, h);
}

bool RectangleShape::contains(const QPoint& point) const {
    QRect rect = getBoundingRect();
    QPoint center = rect.center();

    double rad = qDegreesToRadians(-m_angle);
    double cosA = qCos(rad), sinA = qSin(rad);
    double x = point.x() - center.x();
    double y = point.y() - center.y();
    double newX = x * cosA - y * sinA;
    double newY = x * sinA + y * cosA;
    QPoint rotatedPoint(center.x() + newX, center.y() + newY);

    return QRect(m_topLeft.x(), m_topLeft.y(), m_width, m_height).contains(rotatedPoint);
}

void RectangleShape::move(int dx, int dy) {
    m_topLeft += QPoint(dx, dy);
}

void RectangleShape::rotate(double angle, const QPoint& /*center*/) {
    m_angle += angle;
    if (m_angle >= 360) m_angle -= 360;
    if (m_angle < 0) m_angle += 360;
}

void RectangleShape::resize(const QPoint& delta, int handle, const QRect& originalRect) {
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

QRect RectangleShape::getBoundingRect() const {
    return QRect(m_topLeft.x(), m_topLeft.y(), m_width, m_height);
}

Shape* RectangleShape::clone() const {
    RectangleShape* r = new RectangleShape();
    r->m_topLeft = m_topLeft;
    r->m_width = m_width;
    r->m_height = m_height;
    r->m_angle = m_angle;
    r->setPen(m_pen);
    r->setBrush(m_brush);
    return r;
}

QPoint RectangleShape::getCenter() const {
    return getBoundingRect().center();
}
