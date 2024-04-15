/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QPushButton *SelectButton;
    QPushButton *RunElectionButton;
    QPushButton *ExitButton;
    QLabel *Title;
    QListWidget *listWidget;
    QLabel *AuditFilePath;
    QLabel *Title_2;
    QPlainTextEdit *plainTextEdit;
    QStatusBar *statusbar;
    QMenuBar *menubar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1224, 607);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        SelectButton = new QPushButton(centralwidget);
        SelectButton->setObjectName(QString::fromUtf8("SelectButton"));
        SelectButton->setGeometry(QRect(120, 410, 87, 27));
        RunElectionButton = new QPushButton(centralwidget);
        RunElectionButton->setObjectName(QString::fromUtf8("RunElectionButton"));
        RunElectionButton->setGeometry(QRect(120, 480, 87, 27));
        ExitButton = new QPushButton(centralwidget);
        ExitButton->setObjectName(QString::fromUtf8("ExitButton"));
        ExitButton->setGeometry(QRect(120, 540, 87, 27));
        Title = new QLabel(centralwidget);
        Title->setObjectName(QString::fromUtf8("Title"));
        Title->setGeometry(QRect(80, 100, 181, 21));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(150);
        sizePolicy.setVerticalStretch(150);
        sizePolicy.setHeightForWidth(Title->sizePolicy().hasHeightForWidth());
        Title->setSizePolicy(sizePolicy);
        listWidget = new QListWidget(centralwidget);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));
        listWidget->setGeometry(QRect(10, 170, 511, 175));
        AuditFilePath = new QLabel(centralwidget);
        AuditFilePath->setObjectName(QString::fromUtf8("AuditFilePath"));
        AuditFilePath->setGeometry(QRect(560, 140, 551, 20));
        Title_2 = new QLabel(centralwidget);
        Title_2->setObjectName(QString::fromUtf8("Title_2"));
        Title_2->setGeometry(QRect(560, 100, 181, 21));
        sizePolicy.setHeightForWidth(Title_2->sizePolicy().hasHeightForWidth());
        Title_2->setSizePolicy(sizePolicy);
        plainTextEdit = new QPlainTextEdit(centralwidget);
        plainTextEdit->setObjectName(QString::fromUtf8("plainTextEdit"));
        plainTextEdit->setGeometry(QRect(560, 180, 641, 361));
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1224, 24));
        MainWindow->setMenuBar(menubar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Voting System", nullptr));
        SelectButton->setText(QCoreApplication::translate("MainWindow", "Select File", nullptr));
        RunElectionButton->setText(QCoreApplication::translate("MainWindow", "Run election", nullptr));
        ExitButton->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        Title->setText(QCoreApplication::translate("MainWindow", "Automated Voting System", nullptr));
        AuditFilePath->setText(QString());
        Title_2->setText(QCoreApplication::translate("MainWindow", "Audit File Information", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
