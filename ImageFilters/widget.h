#ifndef WIDGET_H
#define WIDGET_H
#include <QWidget>
#include "Image_Class.h"

using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class BackGround;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;

private slots:
    void on_Team_linkActivated(const QString &link);

    void on_StartButton_clicked();

    void on_UploadImage_clicked();

    void on_ChooseFilter_clicked();

    void on_SaveImage_clicked();

    void on_Exit_clicked();

    void on_stackedWidget_currentChanged(int arg1);

    void on_Back_clicked();

    void on_MainMenu_clicked();

    void on_Filters_currentIndexChanged(int index);

    void on_Grayscale_clicked();

    void on_BlackAndWhite_clicked();

    void on_Invert_clicked();

    void on_Frame_clicked();

    void on_Flip_clicked();

    void on_Rotate_clicked();

    void on_Brightness_clicked();

    void on_Resizing_clicked();

    void on_Merge_clicked();

    void on_DetectEdges_clicked();

    void on_Croping_clicked();

    void on_Blur_clicked();

    void on_Sunlight_clicked();

    void on_DenDen_clicked();

    void on_Purple_clicked();

    void on_Infrared_clicked();

    void on_Skewing_clicked();

    void on_OilPainting_clicked();

    void on_Apply_clicked();

    void on_Back_2_clicked();

    void on_Undo_clicked();

private:
    Ui::BackGround *ui;
    Image image;
    Image originalImage;
    string currentFilter;
    bool isImageLoaded = false;
    bool isImageSaved = false;
    void showImage();
    void saveimage();
};
#endif // WIDGET_H
