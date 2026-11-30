#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QMainWindow>
#include <QLabel>
#include <QImage>
#include <QString>
#include <QAction>
#include <QMenu>
#include <QToolBar>
#include <QWidget>

class ImageProcessor : public QMainWindow
{
    Q_OBJECT

public:
    explicit ImageProcessor(QWidget *parent = nullptr);
    ~ImageProcessor() override = default;

    void loadFile(const QString &filePath);

private slots:
    void showOpenFile();

private:
    void createActions();
    void createMenus();
    void createToolBars();

    QWidget *central = nullptr;
    QLabel *imgWin = nullptr;
    QImage img;
    QString filename;

    QAction *openFileAction = nullptr;
    QAction *exitAction = nullptr;
    QMenu *fileMenu = nullptr;
    QToolBar *fileTool = nullptr;
};

#endif // IMAGEPROCESSOR_H