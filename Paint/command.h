#ifndef COMMAND_H
#define COMMAND_H

#include <QVector>
#include "shape.h"

class Command {
public:
    virtual ~Command() {}
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual void redo() = 0;
};

class AddShapeCommand : public Command {
public:
    AddShapeCommand(Shape* shape, QVector<Shape*>& shapes);
    void execute() override;
    void undo() override;
    void redo() override;
private:
    Shape* m_shape;
    QVector<Shape*>& m_shapes;
};

class RemoveShapeCommand : public Command {
public:
    RemoveShapeCommand(const QVector<Shape*>& shapes, QVector<Shape*>& allShapes);
    ~RemoveShapeCommand();
    void execute() override;
    void undo() override;
    void redo() override;
private:
    QVector<Shape*> m_shapes;
    QVector<Shape*>& m_allShapes;
};

class RemoveAllShapesCommand : public Command {
public:
    RemoveAllShapesCommand(QVector<Shape*>& allShapes);
    ~RemoveAllShapesCommand();
    void execute() override;
    void undo() override;
    void redo() override;
private:
    QVector<Shape*> m_shapes;
    QVector<Shape*>& m_allShapes;
};

class MoveShapeCommand : public Command {
public:
    MoveShapeCommand(const QVector<Shape*>& shapes, int dx, int dy);
    void execute() override;
    void undo() override;
    void redo() override;
private:
    QVector<Shape*> m_shapes;
    int m_dx;
    int m_dy;
};

class ModifyShapeCommand : public Command {
public:
    ModifyShapeCommand(Shape* shape, const QPen& newPen, const QBrush& newBrush);
    void execute() override;
    void undo() override;
    void redo() override;
private:
    Shape* m_shape;
    QPen m_oldPen;
    QPen m_newPen;
    QBrush m_oldBrush;
    QBrush m_newBrush;
};

class ResizeShapeCommand : public Command {
public:
    ResizeShapeCommand(Shape* shape, const QPoint& delta, int handle, const QRect& originalRect);
    void execute() override;
    void undo() override;
    void redo() override;
private:
    Shape* m_shape;
    QPoint m_delta;
    int m_handle;
    QRect m_originalRect;
    QRect m_oldRect;
    QRect m_newRect;
};

class RotateShapeCommand : public Command {
public:
    RotateShapeCommand(const QVector<Shape*>& shapes, double angle);
    void execute() override;
    void undo() override;
    void redo() override;
private:
    QVector<Shape*> m_shapes;
    double m_angle;
    QPoint m_center;
};

class CommandManager {
public:
    void executeCommand(Command* command);
    void undo();
    void redo();
    void clearRedoStack();
private:
    QVector<Command*> m_undoStack;
    QVector<Command*> m_redoStack;
};

#endif // COMMAND_H
