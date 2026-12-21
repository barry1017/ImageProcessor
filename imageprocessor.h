#pragma once

#include <QMainWindow>
#include <QAction>
#include <QMenu>
#include <QToolBar>
#include <QImage>
#include <QLabel>
#include <QHBoxLayout>
#include <array>

class ImageProcessor : public QMainWindow {
    Q_OBJECT

public:
    static constexpr int kHistSize = 256;
    static constexpr int kHistWidth = 256;
    static constexpr int kHistHeight = 256;

    explicit ImageProcessor(QWidget *parent = nullptr);
    ~ImageProcessor() override;

private slots:
    void showOpenFile();
    void showHistogram();
    void showThreshold();
    void enlargeImg();
    void shrinkImg();

private:
    void createActions();
    void createMenus();
    void createToolbars();
    void loadFile(const QString &filename);
    void updateActionStates();

    void calcHist(const QImage &srcImg, std::array<unsigned int, kHistSize> &histMtx) const;
    void drawHistogram(const std::array<unsigned int, kHistSize> &histMtx, QImage &rsltImg) const;
    int getThreshold(const std::array<unsigned int, kHistSize> &histMtx) const;
    void getBinaryImage(const QImage &srcImg, QImage &rsltImg, int threshold) const;

    QWidget *central = nullptr;
    QHBoxLayout *mainlay = nullptr;
    QLabel *imgWin = nullptr;
    QLabel *histWin = nullptr;
    QLabel *binWin = nullptr;

    QMenu *fileMenu = nullptr;
    QToolBar *fileTool = nullptr;

    QAction *openFileAction = nullptr;
    QAction *exitAction = nullptr;
    QAction *sizePlus = nullptr;
    QAction *sizeMinus = nullptr;
    QAction *histogramAction = nullptr;
    QAction *thresholdAction = nullptr;

    QImage original;
    QImage img;
    QImage histImg;
    QImage binImg;
    double scaleFactor = 1.0;
    std::array<unsigned int, kHistSize> mtx{};
};