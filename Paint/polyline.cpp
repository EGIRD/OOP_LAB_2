#include "polyline.h"
#include <QtMath>

Polyline::Polyline() : m_isDrawing(true) {}
Polyline::~Polyline() {}

void Polyline::draw(QPainter& painter) {
    for (int i = 0; i < m_points.size() - 1; ++i)
        painter.drawLine(m_points[i], m_points[i + 1]);
}

void Polyline::drawPreview(QPainter& painter, const QPoint& currentPoint) {
    if (m_points.isEmpty()) return;
    draw(painter);
    painter.drawLine(m_points.last(), currentPoint);
}

void Polyline::setStartPoint(const QPoint& point) {
    m_points.clear();
    m_points.append(point);
    m_isDrawing = true;
}

void Polyline::setEndPoint(const QPoint& /*point*/) {}

void Polyline::addPoint(const QPoint& point) {
    if (m_isDrawing) m_points.append(point);
}

bool Polyline::contains(const QPoint& point) const {
    int tolerance = 8;
    for (int i = 0; i < m_points.size() - 1; ++i) {
        QLineF line(m_points[i], m_points[i + 1]);
        double len = line.length();
        if (len == 0) continue;
        double t = QLineF(m_points[i], point).length() / len;
        if (t < 0 || t > 1) continue;
        if (QLineF(point, line.pointAt(t)).length() <= tolerance) return true;
    }
    return false;
}

void Polyline::move(int dx, int dy) {
    for (QPoint& p : m_points)
        p += QPoint(dx, dy);
}

void Polyline::rotate(double angle, const QPoint& center) {
    double rad = qDegreesToRadians(angle);
    double cosA = qCos(rad), sinA = qSin(rad);

    for (QPoint& p : m_points) {
        double x = p.x() - center.x();
        double y = p.y() - center.y();
        double newX = x * cosA - y * sinA;
        double newY = x * sinA + y * cosA;
        p = QPoint(center.x() + newX, center.y() + newY);
    }
}

void Polyline::resize(const QPoint& delta, int handle, const QRect& originalRect) {
    if (m_points.size() < 2) return;

    QRect rect = originalRect;
    if (rect.isEmpty() || rect.width() == 0 || rect.height() == 0) {
        rect = getBoundingRect();
    }

    QPoint center = rect.center();

    // Вычисляем новые размеры
    double newWidth = rect.width();
    double newHeight = rect.height();

    switch(handle) {
    case 0: // top-left
        newWidth = rect.width() - delta.x();
        newHeight = rect.height() - delta.y();
        center = QPoint(rect.left() + delta.x() + newWidth/2, rect.top() + delta.y() + newHeight/2);
        break;
    case 1: // top-right
        newWidth = rect.width() + delta.x();
        newHeight = rect.height() - delta.y();
        center = QPoint(rect.left() + newWidth/2, rect.top() + delta.y() + newHeight/2);
        break;
    case 2: // bottom-left
        newWidth = rect.width() - delta.x();
        newHeight = rect.height() + delta.y();
        center = QPoint(rect.left() + delta.x() + newWidth/2, rect.top() + newHeight/2);
        break;
    case 3: // bottom-right
        newWidth = rect.width() + delta.x();
        newHeight = rect.height() + delta.y();
        center = QPoint(rect.left() + newWidth/2, rect.top() + newHeight/2);
        break;
    default:
        return;
    }

    if (newWidth < 5) newWidth = 5;
    if (newHeight < 5) newHeight = 5;

    // Вычисляем масштаб
    double scaleX = newWidth / rect.width();
    double scaleY = newHeight / rect.height();

    // Применяем масштабирование ко всем точкам относительно нового центра
    for (QPoint& p : m_points) {
        double x = p.x() - center.x();
        double y = p.y() - center.y();
        p = QPoint(center.x() + x * scaleX, center.y() + y * scaleY);
    }
}

QRect Polyline::getBoundingRect() const {
    if (m_points.isEmpty()) return QRect();
    int minX = m_points[0].x(), maxX = m_points[0].x();
    int minY = m_points[0].y(), maxY = m_points[0].y();
    for (const QPoint& p : m_points) {
        minX = qMin(minX, p.x()); maxX = qMax(maxX, p.x());
        minY = qMin(minY, p.y()); maxY = qMax(maxY, p.y());
    }
    return QRect(minX, minY, maxX - minX, maxY - minY);
}

Shape* Polyline::clone() const {
    Polyline* p = new Polyline();
    p->m_points = m_points;
    p->m_isDrawing = false;
    p->setPen(m_pen);
    p->setBrush(m_brush);
    return p;
}

QPoint Polyline::getCenter() const {
    return getBoundingRect().center();
}
