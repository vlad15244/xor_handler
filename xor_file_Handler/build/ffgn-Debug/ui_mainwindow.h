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
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLineEdit *lineEditXor;
    QLineEdit *lineEditInterval;
    QLabel *labelInputMask;
    QCheckBox *checkBoxOverwrite;
    QLabel *labelInputMask_3;
    QCheckBox *checkBoxTimer;
    QPushButton *btnBrowseMask;
    QPushButton *btnStart;
    QLineEdit *lineEditMask;
    QLineEdit *lineEditOutputDir;
    QListWidget *listWidgetLogs;
    QLabel *labelInputMask_2;
    QPushButton *btnBrowseOutput;
    QLabel *labelInputMask_4;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(688, 374);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        lineEditXor = new QLineEdit(centralwidget);
        lineEditXor->setObjectName("lineEditXor");
        lineEditXor->setGeometry(QRect(170, 100, 113, 22));
        lineEditInterval = new QLineEdit(centralwidget);
        lineEditInterval->setObjectName("lineEditInterval");
        lineEditInterval->setGeometry(QRect(550, 130, 113, 22));
        labelInputMask = new QLabel(centralwidget);
        labelInputMask->setObjectName("labelInputMask");
        labelInputMask->setGeometry(QRect(20, 20, 131, 16));
        checkBoxOverwrite = new QCheckBox(centralwidget);
        checkBoxOverwrite->setObjectName("checkBoxOverwrite");
        checkBoxOverwrite->setGeometry(QRect(170, 130, 231, 20));
        labelInputMask_3 = new QLabel(centralwidget);
        labelInputMask_3->setObjectName("labelInputMask_3");
        labelInputMask_3->setGeometry(QRect(20, 60, 131, 16));
        checkBoxTimer = new QCheckBox(centralwidget);
        checkBoxTimer->setObjectName("checkBoxTimer");
        checkBoxTimer->setGeometry(QRect(320, 130, 171, 20));
        btnBrowseMask = new QPushButton(centralwidget);
        btnBrowseMask->setObjectName("btnBrowseMask");
        btnBrowseMask->setGeometry(QRect(450, 20, 81, 24));
        btnStart = new QPushButton(centralwidget);
        btnStart->setObjectName("btnStart");
        btnStart->setGeometry(QRect(170, 160, 101, 24));
        lineEditMask = new QLineEdit(centralwidget);
        lineEditMask->setObjectName("lineEditMask");
        lineEditMask->setGeometry(QRect(170, 20, 271, 22));
        lineEditOutputDir = new QLineEdit(centralwidget);
        lineEditOutputDir->setObjectName("lineEditOutputDir");
        lineEditOutputDir->setGeometry(QRect(170, 60, 271, 22));
        listWidgetLogs = new QListWidget(centralwidget);
        listWidgetLogs->setObjectName("listWidgetLogs");
        listWidgetLogs->setGeometry(QRect(20, 200, 641, 131));
        labelInputMask_2 = new QLabel(centralwidget);
        labelInputMask_2->setObjectName("labelInputMask_2");
        labelInputMask_2->setGeometry(QRect(20, 100, 131, 16));
        btnBrowseOutput = new QPushButton(centralwidget);
        btnBrowseOutput->setObjectName("btnBrowseOutput");
        btnBrowseOutput->setGeometry(QRect(450, 60, 81, 24));
        labelInputMask_4 = new QLabel(centralwidget);
        labelInputMask_4->setObjectName("labelInputMask_4");
        labelInputMask_4->setGeometry(QRect(460, 130, 81, 16));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 688, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        lineEditInterval->setText(QString());
        labelInputMask->setText(QCoreApplication::translate("MainWindow", "\320\230\321\201\321\205\320\276\320\264\320\275\320\260\321\217 \320\264\320\270\321\200\320\265\320\272\321\202\320\276\321\200\320\270\321\217", nullptr));
        checkBoxOverwrite->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\320\260\320\267\320\260\320\277\320\270\321\201\321\214 \321\204\320\260\320\271\320\273\320\276\320\262", nullptr));
        labelInputMask_3->setText(QCoreApplication::translate("MainWindow", "\320\224\320\270\321\200\320\265\320\272\321\202\320\276\321\200\320\270\321\217 \321\200\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202\320\260", nullptr));
        checkBoxTimer->setText(QCoreApplication::translate("MainWindow", "\320\240\320\260\320\261\320\276\321\202\320\260 \320\277\320\276 \321\202\320\260\320\271\320\274\320\265\321\200\321\203", nullptr));
        btnBrowseMask->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\261\321\200\320\260\321\202\321\214", nullptr));
        btnStart->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\277\321\203\321\201\320\272", nullptr));
        labelInputMask_2->setText(QCoreApplication::translate("MainWindow", "\320\221\320\270\321\202\320\276\320\262\321\213\320\271 \320\272\320\273\321\216\321\207", nullptr));
        btnBrowseOutput->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\261\321\200\320\260\321\202\321\214", nullptr));
        labelInputMask_4->setText(QCoreApplication::translate("MainWindow", "\320\230\320\275\321\202\320\265\321\200\320\262\320\260\320\273, \321\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
