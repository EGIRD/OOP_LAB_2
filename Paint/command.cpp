#include "command.h"
#include <QtMath>

AddShapeCommand::AddShapeCommand(Shape* shape, QVector<Shape*>& shapes) : m_shape(shape), m_shapes(shapes) {}
void AddShapeCommand::execute() { m_shapes.append(m_shape); }
void AddShapeCommand::undo() { m_shapes.removeAll(m_shape); }
void AddShapeCommand::redo() { execute(); }

RemoveShapeCommand::RemoveShapeCommand(const QVector<Shape*>& shapes, QVector<Shape*>& allShapes) : m_shapes(shapes), m_allShapes(allShapes) {}
RemoveShapeCommand::~RemoveShapeCommand() {}
void RemoveShapeCommand::execute() { for (Shape* s : m_shapes) m_allShapes.removeAll(s); }
void RemoveShapeCommand::undo() { for (Shape* s : m_shapes) m_allShapes.append(s); }
void RemoveShapeCommand::redo() { execute(); }

RemoveAllShapesCommand::RemoveAllShapesCommand(QVector<Shape*>& allShapes) : m_allShapes(allShapes) {
    m_shapes = allShapes;
}
RemoveAllShapesCommand::~RemoveAllShapesCommand() {}
void RemoveAllShapesCommand::execute() { m_allShapes.clear(); }
void RemoveAllShapesCommand::undo() { for (Shape* s : m_shapes) m_allShapes.append(s); }
void RemoveAllShapesCommand::redo() { execute(); }

MoveShapeCommand::MoveShapeCommand(const QVector<Shape*>& shapes, int dx, int dy) : m_shapes(shapes), m_dx(dx), m_dy(dy) {}
void MoveShapeCommand::execute() { for (Shape* s : m_shapes) s->move(m_dx, m_dy); }
void MoveShapeCommand::undo() { for (Shape* s : m_shapes) s->move(-m_dx, -m_dy); }
void MoveShapeCommand::redo() { execute(); }

ModifyShapeCommand::ModifyShapeCommand(Shape* shape, const QPen& newPen, const QBrush& newBrush) : m_shape(shape), m_newPen(newPen), m_newBrush(newBrush) {
    m_oldPen = shape->getPen();
    m_oldBrush = shape->getBrush();
}
void ModifyShapeCommand::execute() { m_shape->setPen(m_newPen); m_shape->setBrush(m_newBrush); }
void ModifyShapeCommand::undo() { m_shape->setPen(m_oldPen); m_shape->setBrush(m_oldBrush); }
void ModifyShapeCommand::redo() { execute(); }

ResizeShapeCommand::ResizeShapeCommand(Shape* shape, const QPoint& delta, int handle, const QRect& originalRect)
    : m_shape(shape), m_delta(delta), m_handle(handle), m_originalRect(originalRect) {
    m_oldRect = shape->getBoundingRect();
}
void ResizeShapeCommand::execute() {
    m_shape->resize(m_delta, m_handle, m_originalRect);
    m_newRect = m_shape->getBoundingRect();
}
void ResizeShapeCommand::undo() {
    QPoint reverseDelta(m_oldRect.width() - m_newRect.width(), m_oldRect.height() - m_newRect.height());
    m_shape->resize(reverseDelta, m_handle, m_newRect);
}
void ResizeShapeCommand::redo() {
    m_shape->resize(m_delta, m_handle, m_originalRect);
}

RotateShapeCommand::RotateShapeCommand(const QVector<Shape*>& shapes, double angle) : m_shapes(shapes), m_angle(angle) {
    QRect boundingRect;
    for (Shape* s : m_shapes) {
        boundingRect = boundingRect.united(s->getBoundingRect());
    }
    m_center = boundingRect.center();
}
void RotateShapeCommand::execute() {
    for (Shape* s : m_shapes) {
        s->rotate(m_angle, m_center);
    }
}
void RotateShapeCommand::undo() {
    for (Shape* s : m_shapes) {
        s->rotate(-m_angle, m_center);
    }
}
void RotateShapeCommand::redo() {
    for (Shape* s : m_shapes) {
        s->rotate(m_angle, m_center);
    }
}

void CommandManager::executeCommand(Command* command) {
    command->execute();
    m_undoStack.append(command);
    clearRedoStack();
}
void CommandManager::undo() {
    if (!m_undoStack.isEmpty()) {
        Command* cmd = m_undoStack.takeLast();
        cmd->undo();
        m_redoStack.append(cmd);
    }
}
void CommandManager::redo() {
    if (!m_redoStack.isEmpty()) {
        Command* cmd = m_redoStack.takeLast();
        cmd->redo();
        m_undoStack.append(cmd);
    }
}
void CommandManager::clearRedoStack() { qDeleteAll(m_redoStack); m_redoStack.clear(); }
