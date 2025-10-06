#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnLoad_clicked();
    void on_btnApply_clicked();
    void on_btnSave_clicked();

private:
    Ui::MainWindow *ui;
    QImage originalImage;
    QImage processedImage;
    int imgWidth  = 0;
    int imgHeight = 0;
};

#endif // MAINWINDOW_H
