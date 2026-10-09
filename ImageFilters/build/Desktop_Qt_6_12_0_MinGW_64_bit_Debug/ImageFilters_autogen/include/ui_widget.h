/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BackGround
{
public:
    QStackedWidget *stackedWidget;
    QWidget *page;
    QLabel *Welcom;
    QPushButton *StartButton;
    QWidget *page_2;
    QPushButton *UploadImage;
    QPushButton *ChooseFilter;
    QPushButton *SaveImage;
    QPushButton *Exit;
    QWidget *page_3;
    QPushButton *Back;
    QPushButton *Grayscale;
    QPushButton *DetectEdges;
    QPushButton *OilPainting;
    QPushButton *Skewing;
    QPushButton *DenDen;
    QPushButton *Sunlight;
    QPushButton *Merge;
    QPushButton *Purple;
    QPushButton *Croping;
    QPushButton *Infrared;
    QPushButton *Blur;
    QPushButton *Resizing;
    QPushButton *Brightness;
    QPushButton *Rotate;
    QPushButton *Flip;
    QPushButton *Frame;
    QPushButton *Invert;
    QPushButton *BlackAndWhite;
    QWidget *page_4;
    QLabel *ImageLabel;
    QPushButton *MainMenu;
    QLabel *Team;

    void setupUi(QWidget *BackGround)
    {
        if (BackGround->objectName().isEmpty())
            BackGround->setObjectName("BackGround");
        BackGround->resize(1024, 576);
        stackedWidget = new QStackedWidget(BackGround);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(0, 0, 1021, 571));
        stackedWidget->setCursor(QCursor(Qt::CursorShape::ArrowCursor));
        page = new QWidget();
        page->setObjectName("page");
        Welcom = new QLabel(page);
        Welcom->setObjectName("Welcom");
        Welcom->setGeometry(QRect(150, 190, 781, 61));
        Welcom->setAutoFillBackground(false);
        StartButton = new QPushButton(page);
        StartButton->setObjectName("StartButton");
        StartButton->setGeometry(QRect(400, 370, 241, 51));
        StartButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        UploadImage = new QPushButton(page_2);
        UploadImage->setObjectName("UploadImage");
        UploadImage->setGeometry(QRect(180, 90, 641, 61));
        UploadImage->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        ChooseFilter = new QPushButton(page_2);
        ChooseFilter->setObjectName("ChooseFilter");
        ChooseFilter->setGeometry(QRect(180, 210, 641, 61));
        ChooseFilter->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        SaveImage = new QPushButton(page_2);
        SaveImage->setObjectName("SaveImage");
        SaveImage->setGeometry(QRect(180, 340, 641, 61));
        SaveImage->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Exit = new QPushButton(page_2);
        Exit->setObjectName("Exit");
        Exit->setGeometry(QRect(890, 460, 101, 61));
        Exit->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        stackedWidget->addWidget(page_2);
        page_3 = new QWidget();
        page_3->setObjectName("page_3");
        Back = new QPushButton(page_3);
        Back->setObjectName("Back");
        Back->setGeometry(QRect(30, 480, 111, 61));
        Back->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Grayscale = new QPushButton(page_3);
        Grayscale->setObjectName("Grayscale");
        Grayscale->setGeometry(QRect(210, 70, 141, 51));
        Grayscale->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        DetectEdges = new QPushButton(page_3);
        DetectEdges->setObjectName("DetectEdges");
        DetectEdges->setGeometry(QRect(390, 230, 141, 51));
        DetectEdges->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        OilPainting = new QPushButton(page_3);
        OilPainting->setObjectName("OilPainting");
        OilPainting->setGeometry(QRect(570, 390, 141, 51));
        OilPainting->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Skewing = new QPushButton(page_3);
        Skewing->setObjectName("Skewing");
        Skewing->setGeometry(QRect(390, 390, 141, 51));
        Skewing->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        DenDen = new QPushButton(page_3);
        DenDen->setObjectName("DenDen");
        DenDen->setGeometry(QRect(390, 310, 141, 51));
        DenDen->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Sunlight = new QPushButton(page_3);
        Sunlight->setObjectName("Sunlight");
        Sunlight->setGeometry(QRect(210, 310, 141, 51));
        Sunlight->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Merge = new QPushButton(page_3);
        Merge->setObjectName("Merge");
        Merge->setGeometry(QRect(210, 230, 141, 51));
        Merge->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Purple = new QPushButton(page_3);
        Purple->setObjectName("Purple");
        Purple->setGeometry(QRect(570, 310, 141, 51));
        Purple->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Croping = new QPushButton(page_3);
        Croping->setObjectName("Croping");
        Croping->setGeometry(QRect(570, 230, 141, 51));
        Croping->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Infrared = new QPushButton(page_3);
        Infrared->setObjectName("Infrared");
        Infrared->setGeometry(QRect(750, 310, 141, 51));
        Infrared->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Blur = new QPushButton(page_3);
        Blur->setObjectName("Blur");
        Blur->setGeometry(QRect(750, 230, 141, 51));
        Blur->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Resizing = new QPushButton(page_3);
        Resizing->setObjectName("Resizing");
        Resizing->setGeometry(QRect(750, 150, 141, 51));
        Resizing->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Brightness = new QPushButton(page_3);
        Brightness->setObjectName("Brightness");
        Brightness->setGeometry(QRect(570, 150, 141, 51));
        Brightness->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Rotate = new QPushButton(page_3);
        Rotate->setObjectName("Rotate");
        Rotate->setGeometry(QRect(390, 150, 141, 51));
        Rotate->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Flip = new QPushButton(page_3);
        Flip->setObjectName("Flip");
        Flip->setGeometry(QRect(210, 150, 141, 51));
        Flip->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Frame = new QPushButton(page_3);
        Frame->setObjectName("Frame");
        Frame->setGeometry(QRect(750, 70, 141, 51));
        Frame->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Invert = new QPushButton(page_3);
        Invert->setObjectName("Invert");
        Invert->setGeometry(QRect(570, 70, 141, 51));
        Invert->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        BlackAndWhite = new QPushButton(page_3);
        BlackAndWhite->setObjectName("BlackAndWhite");
        BlackAndWhite->setGeometry(QRect(390, 70, 141, 51));
        BlackAndWhite->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        stackedWidget->addWidget(page_3);
        page_4 = new QWidget();
        page_4->setObjectName("page_4");
        ImageLabel = new QLabel(page_4);
        ImageLabel->setObjectName("ImageLabel");
        ImageLabel->setGeometry(QRect(20, 60, 711, 471));
        MainMenu = new QPushButton(page_4);
        MainMenu->setObjectName("MainMenu");
        MainMenu->setGeometry(QRect(800, 258, 161, 61));
        MainMenu->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        stackedWidget->addWidget(page_4);
        Team = new QLabel(BackGround);
        Team->setObjectName("Team");
        Team->setGeometry(QRect(0, 0, 191, 51));
        Team->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        retranslateUi(BackGround);

        stackedWidget->setCurrentIndex(0);
        StartButton->setDefault(true);
        UploadImage->setDefault(true);
        ChooseFilter->setDefault(true);
        SaveImage->setDefault(true);
        Exit->setDefault(true);
        Back->setDefault(true);
        Grayscale->setDefault(true);
        DetectEdges->setDefault(true);
        OilPainting->setDefault(true);
        Skewing->setDefault(true);
        DenDen->setDefault(true);
        Sunlight->setDefault(true);
        Merge->setDefault(true);
        Purple->setDefault(true);
        Croping->setDefault(true);
        Infrared->setDefault(true);
        Blur->setDefault(true);
        Resizing->setDefault(true);
        Brightness->setDefault(true);
        Rotate->setDefault(true);
        Flip->setDefault(true);
        Frame->setDefault(true);
        Invert->setDefault(true);
        BlackAndWhite->setDefault(true);
        MainMenu->setDefault(true);


        QMetaObject::connectSlotsByName(BackGround);
    } // setupUi

    void retranslateUi(QWidget *BackGround)
    {
        BackGround->setWindowTitle(QCoreApplication::translate("BackGround", "Widget", nullptr));
        Welcom->setText(QCoreApplication::translate("BackGround", "<html><head/><body><p><span style=\" font-size:20pt; font-weight:700;\">Welcome to NetRunners Image Processing System</span></p></body></html>", nullptr));
        StartButton->setText(QCoreApplication::translate("BackGround", " Click here to start", nullptr));
        UploadImage->setText(QCoreApplication::translate("BackGround", "Upload Image", nullptr));
        ChooseFilter->setText(QCoreApplication::translate("BackGround", "Choose filter", nullptr));
        SaveImage->setText(QCoreApplication::translate("BackGround", "Save Image", nullptr));
        Exit->setText(QCoreApplication::translate("BackGround", "Exit", nullptr));
        Back->setText(QCoreApplication::translate("BackGround", "Back", nullptr));
        Grayscale->setText(QCoreApplication::translate("BackGround", "Grayscale", nullptr));
        DetectEdges->setText(QCoreApplication::translate("BackGround", "Detect Edges", nullptr));
        OilPainting->setText(QCoreApplication::translate("BackGround", "Oil Painting", nullptr));
        Skewing->setText(QCoreApplication::translate("BackGround", "Skewing", nullptr));
        DenDen->setText(QCoreApplication::translate("BackGround", "Den Den", nullptr));
        Sunlight->setText(QCoreApplication::translate("BackGround", "Sunlight", nullptr));
        Merge->setText(QCoreApplication::translate("BackGround", "Merge", nullptr));
        Purple->setText(QCoreApplication::translate("BackGround", "Purple", nullptr));
        Croping->setText(QCoreApplication::translate("BackGround", "Croping", nullptr));
        Infrared->setText(QCoreApplication::translate("BackGround", "Infrared", nullptr));
        Blur->setText(QCoreApplication::translate("BackGround", "Blur", nullptr));
        Resizing->setText(QCoreApplication::translate("BackGround", "Resizing", nullptr));
        Brightness->setText(QCoreApplication::translate("BackGround", "Brightness", nullptr));
        Rotate->setText(QCoreApplication::translate("BackGround", "Rotate", nullptr));
        Flip->setText(QCoreApplication::translate("BackGround", "Flip", nullptr));
        Frame->setText(QCoreApplication::translate("BackGround", "Frame", nullptr));
        Invert->setText(QCoreApplication::translate("BackGround", "Invert", nullptr));
        BlackAndWhite->setText(QCoreApplication::translate("BackGround", "Black&&White", nullptr));
        ImageLabel->setText(QString());
        MainMenu->setText(QCoreApplication::translate("BackGround", "Next", nullptr));
        Team->setText(QCoreApplication::translate("BackGround", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><a href=\"https://github.com/xXSHADOW4Xx/Image-Processing-System\"><span style=\" font-size:18pt; font-weight:700; text-decoration: underline; color:#0000ff;\">NetRunners</span></a></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class BackGround: public Ui_BackGround {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
