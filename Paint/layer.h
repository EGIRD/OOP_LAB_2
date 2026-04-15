#ifndef LAYER_H
#define LAYER_H

#include <QString>
#include <QVector>
#include "shape.h"

class Layer {
public:
    Layer(const QString& name, int id);
    ~Layer();

    QString getName() const { return m_name; }
    int getId() const { return m_id; }
    bool isVisible() const { return m_visible; }
    void setVisible(bool visible) { m_visible = visible; }
    void addShape(Shape* shape);
    void removeShape(Shape* shape);
    QVector<Shape*> getShapes() const { return m_shapes; }
    void setShapes(const QVector<Shape*>& shapes) { m_shapes = shapes; }
    void clearShapes();
    void deleteAllShapes();

private:
    QString m_name;
    int m_id;
    bool m_visible;
    QVector<Shape*> m_shapes;
};

class LayerManager {
public:
    LayerManager();
    ~LayerManager();

    void addLayer(const QString& name);
    void removeLayer(int id);
    Layer* getCurrentLayer() { return m_currentLayer; }
    void setCurrentLayer(int id);
    QVector<Layer*> getLayers() const { return m_layers; }
    void moveShapeToLayer(Shape* shape, int targetLayerId);
    void reorderLayers(int from, int to);
    void moveLayerUp(int id);
    void moveLayerDown(int id);
    QVector<Shape*> getAllShapesFromLayers();

private:
    QVector<Layer*> m_layers;
    Layer* m_currentLayer;
    int m_nextId;
};

#endif // LAYER_H
