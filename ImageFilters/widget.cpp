#include "Widget.h"
#include "ui_widget.h"
#include "filters.h"
#include <QDesktopServices>
#include <QUrl>
#include <QDialog>
#include <QFormLayout>
#include <QComboBox>
#include <QSlider>
#include <QSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include <QColorDialog>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>

using namespace std;

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BackGround)
{
    ui->setupUi(this);

    this->showMaximized();

    this->setStyleSheet(R"(
        QWidget {
        background-color: #0F111A;
        color: #E2E8F0;
        font-family: "Segoe UI", Arial, sans-serif;
        }

        QLabel#Team {
        color: #38BDF8;
        font-size: 14px;
        font-weight: bold;
        }

        QLabel#Team:hover {
        color: #7DD3FC;
        text-decoration: underline;
        }

        QLabel#WelcomeLabel,
        QLabel#LabInput_1,
        QLabel#LabInput_2,
        QLabel#LabInput_3,
        QLabel#LabInput_4 {
        font-size: 24px;
        font-weight: bold;
        color: #38BDF8;
        }

        QPushButton {
        background-color: #1E293B;
        color: #38BDF8;
        font-size: 14px;
        font-weight: bold;
        border-radius: 8px;
        padding: 8px 14px;
        border: 1px solid #334155;
        }

        QPushButton:hover {
        background-color: #334155;
        color: #7DD3FC;
        border-color: #38BDF8;
        }

        QPushButton:pressed {
        background-color: #0284C7;
        color: #FFFFFF;
        }

        QLineEdit {
        background-color: #1E293B;
        color: #F8F8F2;
        border: 1px solid #334155;
        border-radius: 6px;
        padding: 6px;
        selection-background-color: #0284C7;
        }

        QLineEdit:focus {
        border: 1px solid #38BDF8;
        }

        QComboBox {
        background-color: #1E293B;
        color: #F8F8F2;
        border: 1px solid #334155;
        border-radius: 6px;
        padding: 6px;
        }

        QComboBox:hover {
        border-color: #38BDF8;
        }

        QComboBox::drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 20px;
        border-left-width: 0px;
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

    try
    {
        currentFilter = "Upload";

        image.loadNewImage(path.toStdString());

        originalImage = image;
        ui->UploadImage->setText("Upload New Image");
        isImageLoaded = true;

        ui->ImageLabel->show();
        showImage();
        ui->stackedWidget->setCurrentIndex(3);
    }
    catch (...)
    {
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
void Widget::saveimage()
{
    if (!isImageLoaded)
    {
        QMessageBox::warning(this, "Error", "Please load an image first!");
        return;
    }
    QString path = QFileDialog::getSaveFileName(this, "Save Image", "",
                                                "Images (.jpg.png .bmp.tga)");


    if (path.isEmpty()) return;


    if (image.saveImage(path.toStdString())) {
        QMessageBox::information(this, "Saved", "Image saved successfully.");
        isImageSaved = true;
    }
    else {
        QMessageBox::warning(this, "Error", "Failed to save image.");
    }
}

void Widget::on_ChooseFilter_clicked()
{
    if (!isImageLoaded)
    {
        QMessageBox::warning(this, "Error", "Please load an image first!");
    }
    else
    {
        originalImage = image;
        ui->stackedWidget->setCurrentIndex(2);
        currentFilter = "";
    }
}

void Widget::on_SaveImage_clicked()
{
    saveimage();
}

void Widget::on_Exit_clicked()
{
    if (!isImageSaved && isImageLoaded)
    {
        QMessageBox::StandardButton reply = QMessageBox::question(this, "Save Changes", "There is Unsaved Changes do you want to save it before exit?",
                                                                  QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::Yes)
        {
            saveimage();
            this->close();
            return;
        }
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Exit", "Do you want to Exit?",
                                                              QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes)
    {
        this->close();
    }

}

static QWidget* makeSliderSpin(int minV, int maxV, int val, QSpinBox *&spinOut)
{
    auto *w      = new QWidget;
    auto *lay    = new QHBoxLayout(w);
    auto *slider = new QSlider(Qt::Horizontal);
    auto *spin   = new QSpinBox;

    slider->setRange(minV, maxV);
    spin->setRange(minV, maxV);
    slider->setValue(val);
    spin->setValue(val);

    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(slider, 1);
    lay->addWidget(spin);

    QObject::connect(slider, &QSlider::valueChanged, spin, &QSpinBox::setValue);
    QObject::connect(spin, QOverload<int>::of(&QSpinBox::valueChanged),
                     slider, &QSlider::setValue);

    spinOut = spin;
    return w;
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
    applyGrayscale(image);
    isImageSaved = false;
    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);

}

void Widget::on_BlackAndWhite_clicked()
{
    applyBlackAndWhite(image);
    isImageSaved = false;
    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Invert_clicked()
{
    applyInvert(image);
    isImageSaved = false;
    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Frame_clicked()
{
    QDialog dlg(this);
    dlg.setWindowTitle("Frame");
    auto *form = new QFormLayout(&dlg);

    auto *type = new QComboBox;
    type->addItems({"Simple", "Fancy"});
    form->addRow("Type:", type);

    int maxThick = qMax(1, qMin(image.width, image.height) / 2);
    QSpinBox *thick;
    form->addRow("Thickness:",
                 makeSliderSpin(1, maxThick, qMin(20, maxThick), thick));

    QColor c1 = Qt::black, c2 = Qt::white;
    auto *btn1 = new QPushButton("Pick color");
    auto *btn2 = new QPushButton("Pick second color");
    auto *useSecond = new QCheckBox("Use a custom second color");
    btn2->setEnabled(false);

    auto paint = [](QPushButton *b, const QColor &c) {
        b->setStyleSheet(QString("background-color:%1; color:%2;")
                             .arg(c.name(), c.lightness() > 128 ? "black" : "white"));
    };
    paint(btn1, c1);

    auto pick = [&](QPushButton *b, QColor &c) {
        QColor n = QColorDialog::getColor(c, &dlg, "Choose color");
        if (n.isValid()) { c = n; paint(b, c); }
    };
    connect(btn1, &QPushButton::clicked, &dlg, [&]{ pick(btn1, c1); });
    connect(btn2, &QPushButton::clicked, &dlg, [&]{ pick(btn2, c2); });

    auto refresh = [&]{
        bool fancy = type->currentIndex() == 1;
        useSecond->setEnabled(fancy);
        btn2->setEnabled(fancy && useSecond->isChecked());
    };
    connect(type, QOverload<int>::of(&QComboBox::currentIndexChanged), &dlg, refresh);
    connect(useSecond, &QCheckBox::toggled, &dlg, refresh);
    refresh();

    form->addRow("Color:", btn1);
    form->addRow(useSecond);
    form->addRow("Second color:", btn2);

    auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    form->addRow(box);

    if (dlg.exec() != QDialog::Accepted) return;

    bool simple = (type->currentIndex() == 0);
    int  bw = thick->value(), bh = thick->value();
    if (!(useSecond->isChecked() && !simple)) c2 = Qt::white;

    for (int i = 0; i < image.width; i++)
        for (int j = 0; j < image.height; j++)
        {
            bool onBorder = i < bw || i >= image.width - bw ||
                            j < bh || j >= image.height - bh;
            if (!onBorder) continue;

            const QColor &c = (simple || (i + j) % 10 < 5) ? c1 : c2;
            image.setPixel(i, j, 0, c.red());
            image.setPixel(i, j, 1, c.green());
            image.setPixel(i, j, 2, c.blue());
        }

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Flip_clicked()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Direction");
    msgBox.setText("Please Choose flip direction");
    QPushButton *vButton = msgBox.addButton("Vertical", QMessageBox::ActionRole);
    QPushButton *hButton = msgBox.addButton("Horizontal", QMessageBox::ActionRole);
    msgBox.exec();

    if (msgBox.clickedButton() == vButton)      applyFlip(image, true);
    else if (msgBox.clickedButton() == hButton) applyFlip(image, false);
    else return;

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Rotate_clicked()
{
    currentFilter = "Rotate";

    ui->Input_2->hide(); ui->Input_3->hide();
    ui->LabInput_3->hide();
    ui->LabInput_2->show();ui->ChooseBox->show();
    ui->ChooseBox->addItems({"90", "180", "270"});

    ui->LabInput_2->setText("Rotation angle (clockwise):");

    ui->stackedWidget->setCurrentIndex(4);
}

void Widget::on_Brightness_clicked()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Brightness Adjusment");
    msgBox.setText("Please Choose Lighten Image (by 50%) or Darken Image (by 50%)");
    QPushButton *lButton = msgBox.addButton("Lighten", QMessageBox::ActionRole);
    QPushButton *dButton = msgBox.addButton("Darken", QMessageBox::ActionRole);
    msgBox.exec();

    if (msgBox.clickedButton() == lButton)      applyBrightness(image, true);
    else if (msgBox.clickedButton() == dButton) applyBrightness(image, false);
    else return;

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Resizing_clicked()
{
    currentFilter = "Resizing";

    ui->Input_2->clear();
    ui->Input_3->clear();
    ui->ChooseBox->hide();
    ui->LabInput_2->show();ui->LabInput_3->show();
    ui->Input_2->show();ui->Input_3->show();
    ui->LabInput_2->setText("Enter new width:");
    ui->LabInput_3->setText("Enter new height:");

    ui->stackedWidget->setCurrentIndex(4);
}

void Widget::on_Merge_clicked()
{
    Image image2;
    QString path = QFileDialog::getOpenFileName(this, "Open Image", "",
                                                "Images (*.jpg *.jpeg *.png *.bmp *.tga)");

    try
    {
        image2.loadNewImage(path.toStdString());
    }
    catch (...)
    {
        QMessageBox::warning(this, "Error", "Failed to load image.");
    }
    applyMerge(image, image2);

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_DetectEdges_clicked()
{
    applyDetectEdges(image);

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Croping_clicked()
{
    currentFilter = "Croping";

    ui->Input_2->clear();
    ui->Input_3->clear();
    ui->ChooseBox->hide();
    ui->LabInput_2->show();ui->LabInput_3->show();
    ui->Input_2->show();ui->Input_3->show();
    ui->LabInput_2->setText("Enter starting coordinates:");
    ui->LabInput_3->setText("Enter target coordinates:");

    ui->stackedWidget->setCurrentIndex(4);
}

void Widget::on_Blur_clicked()
{
    currentFilter = "Blur";

    ui->Input_2->clear();
    ui->LabInput_3->hide();ui->Input_3->hide();
    ui->ChooseBox->hide();
    ui->LabInput_2->show();
    ui->Input_2->show();
    ui->LabInput_2->setText("Enter radius:");

    ui->stackedWidget->setCurrentIndex(4);
}

void Widget::on_Sunlight_clicked()
{
    applySunlight(image);

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_DenDen_clicked()
{
    applyDenDen(image);

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Purple_clicked()
{
    applyPurple(image);

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Infrared_clicked()
{
    applyInfrared(image);

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}

void Widget::on_Skewing_clicked()
{
    currentFilter = "Skewing";

    ui->Input_2->clear();
    ui->LabInput_3->hide();ui->Input_3->hide();
    ui->ChooseBox->hide();
    ui->LabInput_2->show();
    ui->Input_2->show();
    ui->LabInput_2->setText("Enter the skew angle:");

    ui->stackedWidget->setCurrentIndex(4);
}

void Widget::on_OilPainting_clicked()
{
    applyOilPainting(image);

    isImageSaved = false;

    ui->ImageLabel->show();
    showImage();
    ui->stackedWidget->setCurrentIndex(3);
}


void Widget::on_Apply_clicked()
{
    if (currentFilter == "Rotate")
    {
        int input_2 = ui->ChooseBox->currentText().toInt();
        applyRotate(image, input_2);
        isImageSaved = false;
        ui->ImageLabel->show();
        showImage();
        ui->stackedWidget->setCurrentIndex(3);
    }

    else if (currentFilter == "Resizing")
    {
        int newwidth = ui->Input_2->text().toInt();
        int newheight = ui->Input_3->text().toInt();

        applyResizing(image, newwidth, newheight);

        isImageSaved = false;

        ui->ImageLabel->show();
        showImage();
        ui->stackedWidget->setCurrentIndex(3);
    }
    else if (currentFilter == "Croping")
    {
        int x = 0, y = 0, W = 0, H = 0;
        QString input = ui->Input_2->text();
        QString input2 = ui->Input_3->text();
        QStringList parts = input.split(" ");
        QStringList parts2 = input2.split(" ");

        if (parts.size() >= 2) {
            x = parts[0].toInt();
            y = parts[1].toInt();
        }
        if (parts.size() >= 2) {
            W = parts[0].toInt();
            H = parts[1].toInt();
        }

        if (x < 0 || y < 0 || W <=0 || H <= 0 || x >=image.width || (x+W)>image.width || y >= image.height || (y+H) > image.height)
        {
            QMessageBox::warning(this, "Error", "Invalid dimensions! The cropped region goes outside the image boundaries");
            return;
        }
        else
        {
            applyCroping(image, x, y, W, H);

            isImageSaved = false;

            ui->ImageLabel->show();
            showImage();
            ui->stackedWidget->setCurrentIndex(3);
        }
    }
    else if (currentFilter == "Blur")
    {
        int var = ui->Input_2->text().toInt();

        if (var <= 24 && var >= 0)
        {
            applyBlur(image, var);

            isImageSaved = false;

            ui->ImageLabel->show();
            showImage();
            ui->stackedWidget->setCurrentIndex(3);
        }
        else
        {
            QMessageBox::warning(this, "Error", "please choose between 0 and 24");
        }

    }
    else if (currentFilter == "Skewing")
    {
        int var = ui->Input_2->text().toInt();

        if (var < -89 || var > 89)
        {
            QMessageBox::warning(this, "Error", "please pick an angle between -89° and 89°");
        }
        else
        {
            applySkewing(image, var);

            isImageSaved = false;

            ui->ImageLabel->show();
            showImage();
            ui->stackedWidget->setCurrentIndex(3);
        }
    }
}


void Widget::on_Back_2_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}


void Widget::on_Undo_clicked()
{
    if (currentFilter == "Upload")
    {
        isImageLoaded = false;
        ui->stackedWidget->setCurrentIndex(1);
    }
    else
    {
        image = originalImage;
        ui->stackedWidget->setCurrentIndex(2);
    }
}

