/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *topLayout;
    QPushButton *btnLoad;
    QComboBox *comboFilter;
    QPushButton *btnApply;
    QPushButton *btnSave;
    QLabel *labelImage;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        topLayout = new QHBoxLayout();
        topLayout->setObjectName("topLayout");
        btnLoad = new QPushButton(centralwidget);
        btnLoad->setObjectName("btnLoad");

        topLayout->addWidget(btnLoad);

        comboFilter = new QComboBox(centralwidget);
        comboFilter->setObjectName("comboFilter");

        topLayout->addWidget(comboFilter);

        btnApply = new QPushButton(centralwidget);
        btnApply->setObjectName("btnApply");

        topLayout->addWidget(btnApply);

        btnSave = new QPushButton(centralwidget);
        btnSave->setObjectName("btnSave");

        topLayout->addWidget(btnSave);


        verticalLayout->addLayout(topLayout);

        labelImage = new QLabel(centralwidget);
        labelImage->setObjectName("labelImage");
        labelImage->setFrameShape(QFrame::Box);
        labelImage->setAlignment(Qt::AlignCenter);
        labelImage->setScaledContents(true);

        verticalLayout->addWidget(labelImage);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Image Filter GUI", nullptr));
        btnLoad->setText(QCoreApplication::translate("MainWindow", "Load\342\200\246", nullptr));
        btnApply->setText(QCoreApplication::translate("MainWindow", "Apply", nullptr));
        btnSave->setText(QCoreApplication::translate("MainWindow", "Save As\342\200\246", nullptr));
        labelImage->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
