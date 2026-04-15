#include "polygon.h"
#include <QtMath>

PolygonShape::PolygonShape() : m_radius(50), m_isDrawing(false) {
    m_center = QPoint(0, 0);
    m_angle = 0;
    makeHexagon(m_center, m_radius);
}
PolygonShape::~PolygonShape() {}

void PolygonShape::draw(QPainter& painter) {
    if (m_points.size() >= 3) {
        painter.save();
        QPoint center = getCenter();
        painter.translate(center);
        painter.rotate(m_angle);
        painter.translate(-center);

        QPolygon polygon(m_points);
        painter.drawPolygon(polygon);

        painter.restore();
    }
}

void PolygonShape::drawPreview(QPainter& painter, const QPoint& currentPoint) {
    if (!m_isDrawing) return;

    QPoint center = m_startPoint;
    int radius = sqrt(pow(currentPoint.x() - center.x(), 2) + pow(currentPoint.y() - center.y(), 2));
    if (radius < 10) radius = 10;

    QVector<QPoint> hexagonPoints;
    for (int i = 0; i < 6; ++i) {
        double angle = i * 60 * M_PI / 180;
        int x = center.x() + radius * cos(angle);
        int y = center.y() + radius * sin(angle);
        hexagonPoints.append(QPoint(x, y));
    }

    QPolygon previewPolygon(hexagonPoints);
    painter.drawPolygon(previewPolygon);
}

void PolygonShape::setStartPoint(const QPoint& point) {
    m_startPoint = point;
    m_isDrawing = true;
}

void PolygonShape::setEndPoint(const QPoint& point) {
    if (m_isDrawing) {
        int radius = sqrt(pow(point.x() - m_startPoint.x(), 2) + pow(point.y() - m_startPoint.y(), 2));
        if (radius < 10) radius = 10;
        m_center = m_startPoint;
        m_radius = radius;
        m_angle = 0;
        makeHexagon(m_center, m_radius);
        m_isDrawing = false;
    }
}

void PolygonShape::addPoint(const QPoint& /*point*/) {}

bool PolygonShape::contains(const QPoint& point) const {
    if (m_points.size() < 3) return false;

    // Поворачиваем точку обратно
    QPoint center = getCenter();
    double rad = qDegreesToRadians(-m_angle);
    double cosA = qCos(rad), sinA = qSin(rad);
    double x = point.x() - center.x();
    double y = point.y() - center.y();
    double newX = x * cosA - y * sinA;
    double newY = x * sinA + y * cosA;
    QPoint rotatedPoint(center.x() + newX, center.y() + newY);

    QPolygon polygon(m_points);
    return polygon.containsPoint(rotatedPoint, Qt::OddEvenFill);
}

void PolygonShape::move(int dx, int dy) {
    m_center += QPoint(dx, dy);
    for (QPoint& p : m_points)
        p += QPoint(dx, dy);
}

void PolygonShape::rotate(double angle, const QPoint& /*center*/) {
    m_angle += angle;
    if (m_angle >= 360) m_angle -= 360;
    if (m_angle < 0) m_angle += 360;
}

void PolygonShape::resize(const QPoint& delta, int handle, const QRect& originalRect) {
    Q_UNUSED(originalRect);

    int newRadius = m_radius;

    switch(handle) {
    case 0: // top-left
        newRadius = m_radius - (delta.x() + delta.y()) / 2;
        break;
    case 1: // top-right
        newRadius = m_radius + (delta.x() - delta.y()) / 2;
        break;
    case 2: // bottom-left
        newRadius = m_radius - (delta.x() - delta.y()) / 2;
        break;
    case 3: // bottom-right
        newRadius = m_radius + (delta.x() + delta.y()) / 2;
        break;
    default:
        newRadius = m_radius + (delta.x() + delta.y()) / 2;
        break;
    }

    if (newRadius >= 10) {
        m_radius = newRadius;
        makeHexagon(m_center, m_radius);
    }
}

QRect PolygonShape::getBoundingRect() const {
    if (m_points.isEmpty()) return QRect();
    int minX = m_points[0].x(), maxX = m_points[0].x();
    int minY = m_points[0].y(), maxY = m_points[0].y();
    for (const QPoint& p : m_points) {
        minX = qMin(minX, p.x()); maxX = qMax(maxX, p.x());
        minY = qMin(minY, p.y()); maxY = qMax(maxY, p.y());
    }
    return QRect(minX, minY, maxX - minX, maxY - minY);
}

Shape* PolygonShape::clone() const {
    PolygonShape* p = new PolygonShape();
    p->m_points = m_points;
    p->m_center = m_center;
    p->m_radius = m_radius;
    p->m_angle = m_angle;
    p->m_isDrawing = false;
    p->setPen(m_pen);
    p->setBrush(m_brush);
    return p;
}

QPoint PolygonShape::getCenter() const {
    return getBoundingRect().center();
}

void PolygonShape::makeHexagon(const QPoint& center, int radius) {
    m_points.clear();
    m_center = center;
    m_radius = radius;
    for (int i = 0; i < 6; ++i) {
        double angle = i * 60 * M_PI / 180;
        int x = center.x() + radius * cos(angle);
        int y = center.y() + radius * sin(angle);
        m_points.append(QPoint(x, y));
    }
    m_isDrawing = false;
}
