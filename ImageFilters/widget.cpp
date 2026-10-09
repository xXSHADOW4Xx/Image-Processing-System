#include "widget.h"
#include "ui_widget.h"
#include <QDesktopServices>
#include <QUrl>
#include <iostream>
#include <QMessageBox>
#include <QFileDialog>

using namespace std;

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BackGround)
{
    ui->setupUi(this);

    this->setStyleSheet(R"(
        QWidget {
            background-color: #1E1E2E;
            color: #F8F8F2;
            font-family: "Segoe UI", Arial, sans-serif;
        }

        QLabel#Team {
            color: #89B4FA;
            font-size: 14px;
            font-weight: bold;
            text-decoration: none;
        }
        QLabel#Team:hover {
            color: #B4BEFE;
            text-decoration: underline;
        }

        QLabel#WelcomeLabel {
            font-size: 26px;
            font-weight: bold;
            color: #FFFFFF;
        }

        QPushButton#StartButton,
        QPushButton#UploadImage,
        QPushButton#ChooseFilter,
        QPushButton#SaveImage,
        QPushButton#Exit,
        QPushButton#Back,
        QPushButton#MainMenu,
        QPushButton#Grayscale,
        QPushButton#BlackAndWhite,
        QPushButton#Invert,
        QPushButton#Frame,
        QPushButton#Flip,
        QPushButton#Rotate,
        QPushButton#Brightness,
        QPushButton#Resizing,
        QPushButton#Merge,
        QPushButton#DetectEdges,
        QPushButton#Croping,
        QPushButton#Blur,
        QPushButton#Sunlight,
        QPushButton#DenDen,
        QPushButton#Purple,
        QPushButton#Infrared,
        QPushButton#Skewing,
        QPushButton#OilPainting {
            background-color: #89B4FA;
            color: #11111B;
            font-size: 15px;
            font-weight: bold;
            border-radius: 8px;
            padding: 8px 14px;
            border: none;
        }

        QPushButton#StartButton:hover,
        QPushButton#UploadImage:hover,
        QPushButton#ChooseFilter:hover,
        QPushButton#SaveImage:hover,
        QPushButton#Exit:hover,
        QPushButton#Back:hover,
        QPushButton#MainMenu:hover,
        QPushButton#Grayscale:hover,
        QPushButton#BlackAndWhite:hover,
        QPushButton#Invert:hover,
        QPushButton#Frame:hover,
        QPushButton#Flip:hover,
        QPushButton#Rotate:hover,
        QPushButton#Brightness:hover,
        QPushButton#Resizing:hover,
        QPushButton#Merge:hover,
        QPushButton#DetectEdges:hover,
        QPushButton#Croping:hover,
        QPushButton#Blur:hover,
        QPushButton#Sunlight:hover,
        QPushButton#DenDen:hover,
        QPushButton#Purple:hover,
        QPushButton#Infrared:hover,
        QPushButton#Skewing:hover,
        QPushButton#OilPainting:hover {
            background-color: #B4BEFE;
        }

        QPushButton#StartButton:pressed,
        QPushButton#UploadImage:pressed,
        QPushButton#ChooseFilter:pressed,
        QPushButton#SaveImage:pressed,
        QPushButton#Exit:pressed,
        QPushButton#Back:pressed,
        QPushButton#MainMenu:pressed,
        QPushButton#Grayscale:pressed,
        QPushButton#BlackAndWhite:pressed,
        QPushButton#Invert:pressed,
        QPushButton#Frame:pressed,
        QPushButton#Flip:pressed,
        QPushButton#Rotate:pressed,
        QPushButton#Brightness:pressed,
        QPushButton#Resizing:pressed,
        QPushButton#Merge:pressed,
        QPushButton#DetectEdges:pressed,
        QPushButton#Croping:pressed,
        QPushButton#Blur:pressed,
        QPushButton#Sunlight:pressed,
        QPushButton#DenDen:pressed,
        QPushButton#Purple:pressed,
        QPushButton#Infrared:pressed,
        QPushButton#Skewing:pressed,
        QPushButton#OilPainting:pressed {
            background-color: #74C7EC;
        }
    )");

}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_Team_linkActivated(const QString &link)
{
    QDesktopServices::openUrl(QUrl("https://github.com/xXSHADOW4Xx/Image-Processing-System"));
}

void Widget::on_StartButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void Widget::on_UploadImage_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "Open Image", "",
                                                "Images (*.jpg *.jpeg *.png *.bmp *.tga)");

    try {

        image.loadNewImage(path.toStdString());

        originalImage = image;

        isImageLoaded = true;

        ui->ImageLabel->show();
        showImage();
        ui->stackedWidget->setCurrentIndex(3);
    }
    catch (...) {
        isImageLoaded = false;
        QMessageBox::warning(this, "Error", "Failed to load image.");
    }
}

void Widget::showImage()
{
    QImage q(image.width, image.height, QImage::Format_RGB888);

    for (int y = 0; y < image.height; ++y)
        for (int x = 0; x < image.width; ++x)
            q.setPixel(x, y, qRgb(image(x, y, 0), image(x, y, 1), image(x, y, 2)));

    ui->ImageLabel->setPixmap(QPixmap::fromImage(q).scaled(
        ui->ImageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void Widget::on_ChooseFilter_clicked()
{
    if (!isImageLoaded)
    {
        QMessageBox::warning(this, "Error", "Please load an image first!");
    }
    else
    {
        ui->stackedWidget->setCurrentIndex(2);
    }
}

void Widget::on_SaveImage_clicked()
{
    if (!isImageLoaded)
    {
        QMessageBox::warning(this, "Error", "Please load an image first!");
    }
}

void Widget::on_Exit_clicked()
{
    delete ui;
}
void Widget::on_stackedWidget_currentChanged(int arg1)
{

}

void Widget::on_Back_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void Widget::on_MainMenu_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void Widget::on_Filters_currentIndexChanged(int index)
{

}


void Widget::on_Grayscale_clicked()
{
    for (int w = 0; w < image.width ;++w)
    {
        for (int h = 0; h < image.height ;++h)
        {
            unsigned int avg = 0;
            for (int p = 0; p < 3 ;++p)
            {
                avg += image(w,h,p);
            }
            avg /= 3;
            for (int p = 0; p < 3 ;++p)
            {
                image.setPixel(w,h,p,avg);
            }
        }
    }
    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);

}

void Widget::on_BlackAndWhite_clicked()
{
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int ave = 0;

            for (int c = 0; c < 3; ++c) {
                ave += image(i, j, c);
            }

            ave = ave / 3;


            for (int c = 0; c < 3; ++c) {
                image(i, j, c) = ave;

            }
            for (int c = 0; c < 3; ++c) {
                image(i, j, c) = image(i, j, c);
                if(image(i,j,c)>128){
                    image(i,j,c) = 255;
                }
                else{
                    image(i,j,c) = 0;
                }
            }
        }
    }
    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Invert_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Frame_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Flip_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Rotate_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Brightness_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Resizing_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Merge_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_DetectEdges_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Croping_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Blur_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Sunlight_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_DenDen_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Purple_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Infrared_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Skewing_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_OilPainting_clicked()
{

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

