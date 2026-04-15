#include "layer.h"

Layer::Layer(const QString& name, int id) : m_name(name), m_id(id), m_visible(true) {}
Layer::~Layer() {
    // Не удаляем фигуры - они переходят в другой слой
    m_shapes.clear();
}

void Layer::addShape(Shape* shape) {
    if (shape && !m_shapes.contains(shape)) {
        m_shapes.append(shape);
        shape->setLayer(m_id);
    }
}

void Layer::removeShape(Shape* shape) {
    m_shapes.removeAll(shape);
}

void Layer::clearShapes() {
    m_shapes.clear();
}

LayerManager::LayerManager() : m_currentLayer(nullptr), m_nextId(0) {
    addLayer("Слой 1");
}

LayerManager::~LayerManager() {
    qDeleteAll(m_layers);
    m_layers.clear();
}

void LayerManager::addLayer(const QString& name) {
    Layer* layer = new Layer(name, m_nextId++);
    m_layers.append(layer);
    if (!m_currentLayer) m_currentLayer = layer;
}

void LayerManager::removeLayer(int id) {
    for (int i = 0; i < m_layers.size(); ++i) {
        if (m_layers[i]->getId() == id) {
            // Получаем фигуры из удаляемого слоя
            QVector<Shape*> shapesToMove = m_layers[i]->getShapes();

            // Определяем целевой слой (первый доступный)
            Layer* targetLayer = nullptr;
            for (int j = 0; j < m_layers.size(); ++j) {
                if (j != i) {
                    targetLayer = m_layers[j];
                    break;
                }
            }

            // Перемещаем фигуры в целевой слой
            if (targetLayer) {
                for (Shape* shape : shapesToMove) {
                    targetLayer->addShape(shape);
                }
            }

            // Очищаем слой перед удалением
            m_layers[i]->clearShapes();

            if (m_currentLayer == m_layers[i]) {
                m_currentLayer = targetLayer;
            }

            delete m_layers[i];
            m_layers.removeAt(i);
            break;
        }
    }
}

void LayerManager::setCurrentLayer(int id) {
    for (Layer* layer : m_layers) {
        if (layer->getId() == id) {
            m_currentLayer = layer;
            break;
        }
    }
}

void LayerManager::moveShapeToLayer(Shape* shape, int targetLayerId) {
    if (!shape) return;

    for (Layer* layer : m_layers) {
        layer->removeShape(shape);
    }

    for (Layer* layer : m_layers) {
        if (layer->getId() == targetLayerId) {
            layer->addShape(shape);
            break;
        }
    }
}

void LayerManager::reorderLayers(int from, int to) {
    if (from < 0 || from >= m_layers.size() || to < 0 || to >= m_layers.size()) return;
    Layer* temp = m_layers[from];
    m_layers.removeAt(from);
    m_layers.insert(to, temp);
}

void LayerManager::moveLayerUp(int id) {
    for (int i = 0; i < m_layers.size(); ++i) {
        if (m_layers[i]->getId() == id && i > 0) {
            Layer* temp = m_layers[i];
            m_layers[i] = m_layers[i - 1];
            m_layers[i - 1] = temp;
            break;
        }
    }
}

void LayerManager::moveLayerDown(int id) {
    for (int i = 0; i < m_layers.size(); ++i) {
        if (m_layers[i]->getId() == id && i < m_layers.size() - 1) {
            Layer* temp = m_layers[i];
            m_layers[i] = m_layers[i + 1];
            m_layers[i + 1] = temp;
            break;
        }
    }
}
