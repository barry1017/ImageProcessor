#include "imageprocessor.h"
#include <QHBoxLayout>
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QColor>
#include <QDebug>

ImageProcessor::ImageProcessor(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("影像處理"));
    central = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    imgWin = new QLabel(central);
    QPixmap initPixmap(300, 200);
    initPixmap.fill(QColor(255, 255, 255));
    imgWin->resize(300, 200);
    imgWin->setScaledContents(true);
    imgWin->setPixmap(initPixmap);

    mainLayout->addWidget(imgWin);
    setCentralWidget(central);

    createActions();
    createMenus();
    createToolBars();
}

void ImageProcessor::createActions()
{
    openFileAction = new QAction(QStringLiteral("開啟檔案(&O)"), this);
    openFileAction->setShortcut(tr("Ctrl+O"));
    openFileAction->setStatusTip(QStringLiteral("開啟影像檔案"));
    connect(openFileAction, &QAction::triggered, this, &ImageProcessor::showOpenFile);

    exitAction = new QAction(QStringLiteral("結束(&Q)"), this);
    exitAction->setShortcut(tr("Ctrl+Q"));
    exitAction->setStatusTip(QStringLiteral("退出程式"));
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);
}

void ImageProcessor::createMenus()
{
    fileMenu = menuBar()->addMenu(QStringLiteral("檔案(&F)"));
    fileMenu->addAction(openFileAction);
    fileMenu->addAction(exitAction);
}

void ImageProcessor::createToolBars()
{
    fileTool = addToolBar(QStringLiteral("file"));
    fileTool->addAction(openFileAction);
}

void ImageProcessor::loadFile(const QString &filePath)
{
    qDebug() << "file name:" << filePath;
    if (!img.load(filePath)) {
        QMessageBox::warning(this, QStringLiteral("錯誤"), QStringLiteral("無法開啟影像檔案。"));
        return;
    }
    filename = filePath;
    imgWin->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::showOpenFile()
{
    QString selectedFile = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("開啟影像"),
        QStringLiteral("."),
        QStringLiteral("BMP (*.bmp);;PNG (*.png);;JPEG (*.jpg *.jpeg)")
        );

    if (!selectedFile.isEmpty()) {
        if (img.isNull()) {
            loadFile(selectedFile);
        } else {
            ImageProcessor *newIpWin = new ImageProcessor();
            newIpWin->setAttribute(Qt::WA_DeleteOnClose);
            newIpWin->show();
            newIpWin->loadFile(selectedFile);
        }
    }
}