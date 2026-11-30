#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QMainWindow>
#include <QAction>
#include <QMenu>
#include <QToolBar>
#include <QImage>
#include <QLabel>

class ImageProcessor : public QMainWindow
{
    Q_OBJECT

public:
    explicit ImageProcessor(QWidget *parent = nullptr);
    ~ImageProcessor() override;
    void createActions();
    void createMenus();
    void createToolBars();
    void loadFile(QString filename);
private:
    QWidget  *central;
    QMenu    *fileMenu;
    QToolBar *fileTool;
    QImage   img;
    QString  *imgWin;
    QAction  *openFileAction;
    QAction  *exitAction;
};
#endif // IMAGEPROCESSOR_H
