#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "helpers.h"
#include <QFileDialog>
#include <QMessageBox>
#include <cstdlib>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->comboFilter->addItem("Grayscale", QVariant('g'));
    ui->comboFilter->addItem("Sepia",     QVariant('s'));
    ui->comboFilter->addItem("Reflect",   QVariant('r'));
    ui->comboFilter->addItem("Blur",      QVariant('b'));
    ui->comboFilter->addItem("Edges",     QVariant('e'));

    ui->btnApply->setEnabled(false);
    ui->btnSave->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnLoad_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Open Image"),
        "",
        tr("BMP Files (*.bmp);;PNG Files (*.png);;JPEG Files (*.jpg);;All Files (*)")
        );
    if (fileName.isEmpty())
        return;

    QImage loaded(fileName);
    if (loaded.isNull())
    {
        QMessageBox::warning(this, tr("Load Error"),
                             tr("Could not load %1").arg(fileName));
        return;
    }

    originalImage = loaded.convertToFormat(QImage::Format_RGB888);
    imgWidth  = originalImage.width();
    imgHeight = originalImage.height();

    ui->labelImage->setPixmap(
        QPixmap::fromImage(originalImage)
            .scaled(ui->labelImage->size(),
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation)
        );

    ui->btnApply->setEnabled(true);
    ui->btnSave->setEnabled(false);
}

void MainWindow::on_btnApply_clicked()
{
    if (originalImage.isNull())
        return;

    RGBTRIPLE *buffer = (RGBTRIPLE*) std::calloc(imgHeight * imgWidth, sizeof(RGBTRIPLE));
    if (!buffer)
    {
        QMessageBox::critical(this, tr("Memory Error"),
                              tr("Failed to allocate pixel buffer"));
        return;
    }

    for (int y = 0; y < imgHeight; y++)
    {
        const uchar *scanLine = originalImage.scanLine(y);
        for (int x = 0; x < imgWidth; x++)
        {
            int idx = y * imgWidth + x;
            buffer[idx].rgbtRed   = scanLine[3*x + 0];
            buffer[idx].rgbtGreen = scanLine[3*x + 1];
            buffer[idx].rgbtBlue  = scanLine[3*x + 2];
        }
    }

    char flag = ui->comboFilter->currentData().toChar().toLatin1();
    switch (flag)
    {
    case 'g':
        grayscale(imgHeight, imgWidth, buffer);
        break;
    case 's':
        sepia(imgHeight, imgWidth, buffer);
        break;
    case 'r':
        reflect(imgHeight, imgWidth, buffer);
        break;
    case 'b':
        blur(imgHeight, imgWidth, buffer);
        break;
    case 'e':
        edges(imgHeight, imgWidth, buffer);
        break;
    default:
        QMessageBox::warning(this, tr("Filter Error"),
                             tr("Unknown filter selected"));
        std::free(buffer);
        return;
    }

    processedImage = QImage(imgWidth, imgHeight, QImage::Format_RGB888);
    for (int y = 0; y < imgHeight; y++)
    {
        uchar *destLine = processedImage.scanLine(y);
        for (int x = 0; x < imgWidth; x++)
        {
            int idx = y * imgWidth + x;
            const RGBTRIPLE &p = buffer[idx];
            destLine[3*x + 0] = p.rgbtRed;
            destLine[3*x + 1] = p.rgbtGreen;
            destLine[3*x + 2] = p.rgbtBlue;
        }
    }

    ui->labelImage->setPixmap(
        QPixmap::fromImage(processedImage)
            .scaled(ui->labelImage->size(),
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation)
        );

    std::free(buffer);
    ui->btnSave->setEnabled(true);
}

void MainWindow::on_btnSave_clicked()
{
    if (processedImage.isNull())
        return;

    QString outFile = QFileDialog::getSaveFileName(
        this,
        tr("Save Filtered Image"),
        "",
        tr("BMP Files (*.bmp);;PNG Files (*.png);;JPEG Files (*.jpg);;All Files (*)")
        );
    if (outFile.isEmpty())
        return;

    if (!processedImage.save(outFile))
    {
        QMessageBox::warning(this, tr("Save Error"),
                             tr("Failed to save to %1").arg(outFile));
    }
}
