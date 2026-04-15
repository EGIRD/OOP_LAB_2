#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QToolBar>
#include <QMenuBar>
#include <QStatusBar>
#include <QDockWidget>
#include <QListWidget>
#include <QSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include "canvaswidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onShapeSelected();
    void onColorLine();
    void onColorFill();
    void onThicknessChanged(int value);
    void onDeleteShape();
    void onDeleteAllShapes();
    void onCopyShape();
    void onPasteShape();
    void onRotateShape();
    void onCreateLayer();
    void onDeleteLayer();
    void onLayerUp();
    void onLayerDown();
    void onMoveToLayer();
    void onLayerSelected(int row);
    void onCurrentLayerChanged(int index);

private:
    void createMenuBar();
    void createToolBars();
    void createDockWindows();
    void setupConnections();
    void updateLayerList();

    CanvasWidget* m_canvas;

    QAction* m_segmentAction;
    QAction* m_polylineAction;
    QAction* m_ellipseAction;
    QAction* m_rectangleAction;
    QAction* m_polygonAction;
    QAction* m_selectAction;

    QAction* m_undoAction;
    QAction* m_redoAction;
    QAction* m_deleteAction;
    QAction* m_copyAction;
    QAction* m_pasteAction;
    QAction* m_rotateAction;

    QSpinBox* m_thicknessSpinBox;
    QComboBox* m_layerComboBox;
    QListWidget* m_layerListWidget;

    QPushButton* m_layerUpBtn;
    QPushButton* m_layerDownBtn;

    QColor m_lineColor;
    QColor m_fillColor;
};

#endif // MAINWINDOW_H
