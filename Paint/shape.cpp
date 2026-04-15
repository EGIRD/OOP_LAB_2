#include "shape.h"

Shape::Shape() : m_selected(false), m_layer(0) {
    m_pen = QPen(Qt::black, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    m_brush = QBrush(Qt::white, Qt::SolidPattern);
}

Shape::~Shape() {}
