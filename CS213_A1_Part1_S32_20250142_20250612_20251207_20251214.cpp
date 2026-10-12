#define _USE_MATH_DEFINES 
#include "Image_Class.h"
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
// NetRunners
using namespace std;

void loadImage();
void SaveImage();
void FiltersMenu();
void Grayscale();
void FlipImage();
void BlackWhite();
void Rotate();
void Invert();
void DarkenLighten();
void AddingFrame();
void Resizing();
void Merge();
void sunlight();
void DetectEdges();
void oldDenDen();
void Crop();
void Purple();
void blurimages();
void infraredphoto();
void Skewing();
void Oilpainting();

bool hasFilterBeenApplied = false;
bool isImageLoaded = false;
bool isImageSaved = false;
string filename;
Image image;
Image originalImage;

int main()
{
    cout << "==============================================================\n"
         << "This Image Processing System was developed by:\n"
         << "  - Gasser Ahmed,         ID: 20250142, Filters: 1, 5, 9, 13\n"
         << "  - Mahmoud Abd El-Naser, ID: 20250612, Filters: 2, 6, 10, 14\n"
         << "  - Shrouk Ibrahim,       ID: 20251207, Filters: 3, 7, 11, 15\n"
         << "  - Doha Ashraf,         ID: 20251214, Filters: 4, 8, 12, 16\n"
         << "==============================================================\n"
         << endl;

    int ChoiceNum;
    do
    {
        cout << "1.Load Image\n"
             << "2.Choose filter\n"
             << "3.Save Image\n"
             << "4.Exit\n"
             << "Enter choice number: " << flush;

        cin >> ChoiceNum;

        switch (ChoiceNum)
        {
        case 1:
            loadImage();
            break;

        case 2:
            FiltersMenu();
            break;

        case 3:
            SaveImage();
            break;

        case 4:
            if (!isImageSaved && isImageLoaded)
            {
                cout << "You haven't saved the image. Do you want to save it before exiting? (y/n): ";
                char ans; cin >> ans;
                if (ans == 'y' || ans == 'Y')
                {
                    SaveImage();
                }
            }
            cout << "\nThank you for using our app. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please select an option between 1 and 4.\n";
            break;
        }

    } while (ChoiceNum != 4);

return 0;
}


void loadImage()
{
    cout << "Enter image name with its extension (.jpg, .bmp, .png, .tga): ";
    cin >> filename;
    try
    {
        image.loadNewImage(filename);
        originalImage=image;
        isImageLoaded = true;
        hasFilterBeenApplied = false;
        cout << "\nImage loaded succeflly!\nDimension: " << image.width << "x" << image.height << "\n\n";
    }
    catch(...)
    {
        cout << "\nFalid to load image. Check if the file exits.\n";
        isImageLoaded = false;
    }
}

void SaveImage()
{
    if (!isImageLoaded)
    {
        cout << "\nNo image loaded to save. Please load an image first!\n\n";
        return;
    }
    
    cout << "Please enter the file name to save the new image (specify extension: .jpg, .bmp, .png, .tga): ";
    cin >> filename;

    if (image.saveImage(filename))
    {
        cout << "\nImage saved successfully as: " << filename << "\n\n";
        isImageSaved = true;
    }
    else
    {
        cout << "\nError: Failed to save image!\n\n";
    }
}

void FiltersMenu()
{
    if (!isImageLoaded)
    {
        cout << "\nPlease load an image first!\n\n";
        return;
    }
    if (hasFilterBeenApplied)
    {
        int choice;
        cout << "\nYou have already applied a filter to this image.\n"
             << "Do you want to apply the new filter on:\n"
             << "1. Original Image\n"
             << "2. Currently Edited Image\n"
             << "Enter choice (1 or 2): ";
        cin >> choice;

        if (choice == 1)
        {
            image = originalImage; 
            cout << ">> Reset to Original Image.\n";
        }
        else if (choice == 2)
        {
            cout << ">> Continuing with current edited image.\n";
        }
        else
        {
            cout << "Invalid choice! Continuing with current image by default.\n";
        }
    }

    int FilterChoice;
    cout << "\n    ----Select a filter----    \n"
         << "1. Grayscale Filter \n"
         << "2. Black and White Filter\n"
         << "3. Invert Filter \n"
         << "4. Adding a Frame Filter\n"
         << "5. Flip Filter\n"
         << "6. Rotate Filter\n"
         << "7. Brightness Filter\n"
         << "8. Resizing Filter\n"
         << "9. Merge Filter\n"
         << "10. Detect Edges Filter\n"
         << "11. Croping Filter\n"
         << "12. Blur Filter\n"
         << "13. Adding Sunlight Filter\n"
         << "14. Old Den Den Mushi Filter\n"
         << "15. Purple Filter\n"
         << "16. Infrared Filter\n"
         << "17. Skewing Filter\n"
         << "18. Oil Painting Filter\n"
         << "19. Back to Main Menu\n"
         << "Please select a filter between 1 and 19: ";
    cin >> FilterChoice;

    switch (FilterChoice)
    {
    case 1:
        Grayscale();
        break;
    case 2:
        BlackWhite();    
        break;
    case 3:
        Invert();
        break;
    case 4:
        AddingFrame();
        break;
    case 5:
        FlipImage();
        break;
    case 6:
        Rotate();
        break;
    case 7:
        DarkenLighten();
        break;
    case 8:
        Resizing();
        break;
    case 9:
        Merge();
        break;
    case 10:
        DetectEdges();
        break;
    case 11:
        Crop(); 
        break;
    case 12:
        blurimages();
        break;
    case 13:
        sunlight();
        break;
    case 14:
        oldDenDen();
        break;
    case 15:
        Purple();
        break;      
    case 16:
        infraredphoto();
        break;
    case 17:
        Skewing();
        break;
    case 18:
        Oilpainting();
        break;
    case 19:
        cout<<"\nReturning to Main Menu...\n\n";
        return;
    default:
        cout<<"\nInvalid filter choice!\n";
        return;
    }
    
    hasFilterBeenApplied = true;
    isImageSaved = false;
    
}

void Grayscale()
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
    cout<<"filter hasbeen applied successfully\n\n";
}

void FlipImage()
{
    char c;
    while (true)
    {
        cout << "Please enter 'V' for vertical or 'H' for horizontal: \n";
        cin >> c;
        if (c == 'V' || c == 'v')
        {
            for (int w = 0; w < image.width ;++w)
            {
                for (int h = 0; h < (image.height)/2 ;++h)
                {
                    for(int p = 0; p < 3 ;++p)
                    {
                        unsigned char holder;
                        holder = image(w,h,p);
                        image(w,h,p) = image(w,image.height-h-1,p);
                        image(w,image.height-h-1,p) = holder;
                    }
                }
            }
        cout<<"filter hasbeen applied successfully\n\n";
        return;
        }
        else if (c == 'H' || c == 'h')
        {
            for (int w = 0; w < (image.width)/2 ;++w)
            {
                for (int h = 0; h < image.height ;++h)
                {
                    for(int p = 0; p < 3 ;++p)
                    {
                        unsigned char holder;
                        holder = image(w,h,p);
                        image(w,h,p) = image(image.width-w-1,h,p);
                        image(image.width-w-1,h,p) = holder;
                    }
                }
            }
        cout<<"filter hasbeen applied successfully\n\n";
        return;
        }
        else
        {
        cout << "Invalid choice\n";
        }
    }
}

void BlackWhite()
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
     cout<<"filter hasbeen applied successfully\n\n";
}

void Rotate()
{
    Image image2;
    cout <<"Enter the degree of rotation (90, 180, 270): ";
    int degree;
    cin >> degree;
    if ( degree == 180) {
        
        int newheight = image.height;
        int newwidth = image.width;
        image2=Image (newwidth, newheight);
        for (int i = 0; i < image2.width; ++i) {
            for (int j = 0; j < image2.height; ++j) {
                for (int c = 0; c < image2.channels; ++c) {
                    image2(i, j, c) = image(image.width-1-i, image.height-1-j, c);

                }   

          
            }
        }
        image = image2;
        cout<<"filter hasbeen applied successfully\n\n";
        return;
   
    }
    else if (degree == 90) {
        int newheight = image.width;
        int newwidth = image.height;
        image2=Image (newwidth, newheight);
        for (int i = 0; i < image2.width; ++i) {
            for (int j = 0; j < image2.height; ++j) {
                for (int c = 0; c < image2.channels; ++c) {
                    image2(i, j, c) = image(j, image.height-1-i, c);
                }
            }
        }
        image = image2;
        cout<<"filter hasbeen applied successfully\n\n";
        return;
    }
     else if (degree == 270) {
        int newheight = image.width;
        int newwidth = image.height;
        image2=Image (newwidth, newheight);
        for (int i = 0; i < image2.width; ++i) {
            for (int j = 0; j < image2.height; ++j) {
                for (int c = 0; c < image2.channels; ++c) {
                    image2(i, j, c) = image(image.width-1-j,i, c);
                }
            }
        }
        image = image2;
        cout<<"filter hasbeen applied successfully\n\n";
        return;
    }
    else {
        cout << "Invalid degree of rotation. Please enter 90, 180, or 270." << endl;
    
    }
}

void Invert()
{
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < 3; ++k)
            {
                image(i, j, k) = 255 - image(i, j, k);
            }
        }
    }
    cout<<"filter hasbeen applied successfully\n\n";
}

void DarkenLighten()
{
    int choice;
    cout << "\n -------Brightness Adjusment -------\n";
    cout << "1. Lighten Image (by 50%)\n";
    cout << "2. Darken Image (by 50%)\n";
    cout << "Enter choice (1-2): ";
    cin >> choice;
    if (choice != 1 && choice != 2)
    {
        cout << "\n Invalid choice!\n";
        return;
    }
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                if (choice == 1)
                {
                    image(i, j, k) = min(255, (int)(image(i, j, k) * 1.5));
                }
                else if (choice == 2)
                {
                    image(i, j, k) = max(0, (int)(image(i, j, k) * 0.5));
                }
            }
        }
    }
    if (choice == 1)
    {
        cout << "\nImage lightened by 50%!\n";
        cout<<"filter hasbeen applied successfully\n\n";
    }
    else
    {
        cout << "\nImage darkened by 50%!\n";
        cout<<"filter hasbeen applied successfully\n\n";
    }
}

void AddingFrame()
{
    
string type ;cout<<"Enter the frame type\n";
cin>>type;
string color;
cout<<"Enter the color\n";
cin>>color;

int borderwidth =20;
int borderheight =20;
cout<<"Enter the (RGB)values of color\n";

int rvalue =0;cin>>rvalue;
int gvalue=0;cin>>gvalue;
int bvalue=0;cin>>bvalue;
if (255<rvalue ||rvalue<0 ||255<gvalue ||gvalue<0 || 255<bvalue ||bvalue<0){

    cout<<"invalid input\n";
    return;
}
int r2value=0, g2value=0, b2value=0;

bool typ=false;bool determin=false;
if (type =="simple") typ=true;
else{
    cout<<"Do You Want to determine the other color\n";
      
    char t;cin>>t;
    if (t=='y' || t=='Y'){
        cout<<"Enter the (RGD)values of other color\n";
        determin=true;
        cin>>r2value;
        cin>>g2value;
        cin>>b2value;
    }
}
    if (255<r2value ||r2value<0 ||255<g2value ||g2value<0 || 255<b2value ||b2value<0){

        cout<<"invalid input\n";
        return;
    }
     
  
    for (int i=0;i<image.width;i++){
        for (int j=0;j<image.height;j++){
            if (i<borderwidth || i>=image.width-borderwidth || j<borderheight ||j>=image.height-borderheight){
                if (typ){
                   image.setPixel( i,j,0 ,rvalue);
                   image.setPixel(i,j,1,gvalue);
                   image.setPixel(i,j,2,bvalue);
                }
                else {
                    if (determin){
                      if((i+j)%10 <5){
                        image.setPixel(i,j,0 ,rvalue);
                        image.setPixel(i,j,1,gvalue);
                        image.setPixel(i ,j,2,bvalue);
                      }
                      else {
                        image.setPixel(i,j,0,r2value);
                        image.setPixel(i,j,1,g2value);
                        image.setPixel(i,j,2,b2value);
                      }
                    }
                    else {
                      if((i+j)%10 <5){
                         image.setPixel(i,j,0 ,rvalue);
                         image.setPixel(i,j,1,gvalue);
                         image.setPixel(i ,j,2,bvalue);
                      }
                      else {
                         image.setPixel(i,j,0,255);
                         image.setPixel(i,j,1,255);
                         image.setPixel(i,j,2,255);
                      }
                    }
                } 
            }

                  
        }
            
    }
    cout<<"filter hasbeen applied successfully\n\n";
}

void Resizing()
{

    int newwidth;
    cout<<"Enter the new width: "; 
    cin>>newwidth;

    cout<<"Enter the new height: "; 
    int newheight;cin>>newheight;

    int orgwidth=image.width;
    int orgheight=image.height;
    
    Image newimg (newwidth,newheight);
    double ratiowid=double(orgwidth)/newwidth;
    double ratioheig=double(orgheight)/newheight;
    for(int i=0;i<newwidth;i++){
        for(int j=0;j<newheight;j++){
            int orgI=i*ratiowid;
            int orgJ=j*ratioheig;
            for(int k=0;k<3;k++){
                newimg(i,j,k)=image(orgI,orgJ,k);
                // newimage.setPixel(i,j,k,mario.getPixel(orgI,orgJ,k));

            }
        }

    }

    image=newimg;
    cout<<"filter hasbeen applied successfully\n\n";
}

void Merge()
{
    Image image2;
    cout << "Enter image name to merge with (including extension .jpg, .bmp, .png, .tga): ";
    cin >> filename;
    try
    {
        image2.loadNewImage(filename);
        cout << "\nImage loaded succeflly!\nDimension: " << image2.width << "x" << image2.height << "\n\n";
    }
    catch(...)
    {
        cout << "\nFalid to load image. Check if the file exits.\n";
        FiltersMenu();
    }

    if (image.width != image2.width || image.height != image2.height)
    {
        int newwidth = image.width, newheight = image.height, orgwidth=image2.width, orgheight=image2.height;
        Image newimg (newwidth,newheight);
        double ratiowid = double(orgwidth) / newwidth;
        double ratioheig = double(orgheight) / newheight;

        for(int i = 0; i < newwidth ;++i)
        {
            for(int j = 0; j < newheight ;++j)
            {
                int orgI = i * ratiowid;
                int orgJ = j * ratioheig;

                for(int k = 0; k < 3 ;++k)
                {
                    newimg(i,j,k)=image2(orgI,orgJ,k);
                }
            }
        }

        image2=newimg;
    }
    
    for (int w = 0; w < image.width ;++w)
    {
        for (int h = 0; h < image.height ;++h)
        {
            unsigned int avg = 0;
            for (int p = 0; p < 3 ;++p)
            {
                avg = image(w,h,p) + image2(w,h,p);
                avg /= 2;
                image.setPixel(w,h,p,avg);
            }
        }
    }
    cout<<"filter hasbeen applied successfully\n\n";
}

void sunlight()
{
    for (int w = 0; w < image.width ;++w)
        {
            for (int h = 0; h < image.height ;++h)
            {
                image(w,h,0) = min(255, (int)(1.3*image(w,h,0)));
                image(w,h,1) = min(255, (int)(1.2*image(w,h,1)));
                image(w,h,2) = 0.7*image(w,h,2);
            }
        }
        cout<<"filter hasbeen applied successfully\n\n";
}

void DetectEdges()
{
    Image image2 (image.width, image.height);
    vector<vector<int>> gry(image.width, vector<int>(image.height));
    vector<vector<int>> state(image.width, vector<int>(image.height));
    vector<vector<int>> str(image.width, vector<int>(image.height));
    vector<vector<int>> thi(image.width, vector<int>(image.height));
    vector<vector<int>> blur(image.width, vector<int>(image.height));
    int high = 50;
    int low =20;
     for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            int ave = 0;

            for (int c = 0; c < 3; ++c) {
                ave += image(i, j, c);
            }

            gry[i][j] = ave / 3;   
        }
    }
        
       for (int i = 1; i < image.width-1; ++i) {
                for (int j = 1; j < image.height-1; ++j) {
                  int sum = gry[i-1][j+1] + gry[i][j+1] + gry[i+1][j+1] +gry[i-1][j-1] + gry[i][j-1] + gry[i+1][j-1]  
                            + gry[i-1][j] + gry[i][j] + gry[i+1][j];
                    blur[i][j] = sum / 9;
                }
            }
        for (int i = 1; i < image.width-1; ++i) {
                for (int j = 1; j < image.height-1; ++j) {
                    int x = blur[i+1][j-1] + 2*blur[i+1][j] + blur[i+1][j+1] - (blur[i-1][j-1] + 2*blur[i-1][j] + blur[i-1][j+1]);
                    int y = blur[i-1][j+1] + 2*blur[i][j+1] + blur[i+1][j+1] - (blur[i-1][j-1] + 2*blur[i][j-1] + blur[i+1][j-1]);
                    str[i][j] = abs(x) + abs(y);     
                }
            }

            for (int i = 1; i < image.width-1; ++i) {
                for (int j = 1; j < image.height-1; ++j) {
                    int dx = abs(str[i+1][j] - str[i-1][j]);
                    int dy = abs(str[i][j+1] - str[i][j-1]);

                    bool Max;
                    if (dx>dy){
                        Max = (str[i][j] >= str[i+1][j] && str[i][j] >= str[i-1][j]);
                    }
                    else{
                        Max = (str[i][j] >= str[i][j+1] && str[i][j] >= str[i][j-1]);
                    }
                    if (Max && str[i][j] >= high) state[i][j] = 2;
                    else if (Max && str[i][j] >= low) state[i][j] = 1;
                    else state[i][j] = 0;
                }
            }
            for(int p = 0; p < 10;++p){
                for (int i =1; i< image.width-1; ++i){
                    for (int j = 1; j < image.height-1; ++j){
                        if (state[i][j] == 1){
                            for (int k = -1; k <= 1; ++k){
                                for (int l = -1; l <= 1; ++l){
                                    if (state[i+k][j+l] == 2) state[i][j] = 2;
                                }
                            }
                        }
                    }
                }
            }

            for (int i =1; i< image.width-1; ++i){
                for (int j = 1; j < image.height-1; ++j){
                    if (state[i][j] == 2){
                        for (int k = 0; k <= 1; ++k){ 
                            for (int l = 0; l <= 1; ++l){
                                    thi[i+k][j+l] = 2;   
                            }
                        }             
                    }
                }
            }
            for(int i = 3; i < image.width-3; ++i){
                for (int j = 3; j < image.height-3; ++j){
                    for (int c =0; c <3; ++c){
                        image2(i, j, c) = (thi[i][j] == 2) ? 0 : 255;
                    }
                }
            }
    image = image2;
    cout<<"filter hasbeen applied successfuly\n\n";
}

void oldDenDen()
{
    for (int i =0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            int ave = 0;
            for (int c = 0; c < 3; ++c) {
                ave += image(i, j, c);
            }
            ave /= 3;
            float br = ave / 255.0;
            for (int c =0; c <3; ++c){
                if (j % 6 < 3){
                    image(i, j, c) = image(i, j, c)*br;
                }
            }
        }
    }
    cout<<"filter hasbeen applied successfully\n\n";
}

void Crop()
{
    int x,y,W,H;
    cout<<"please enter starting points x (width) and y (hight)\n";
    cin>>x>>y;
    cout<<"Enter target Width (W) and hight (H) to crop :\n";
    cin>>W>>H;
    if (x < 0 || y < 0 || W <=0 || H <= 0 || x >=image.width || (x+W)>image.width || y >= image.height || (y+H) > image.height )
    {
        cout<<"Error : Invalid dimensions ! The cropped region goes outside the image boundaries .\n\n";
        return;
    }
    Image croppedimage(W,H);
    for (int i = 0; i < W; i++)
    {
        for (int j = 0; j < H; j++)
        {
            for (int k = 0; k < image.channels; k++)
            {
                croppedimage(i,j,k)=image(i+x,j+y,k);
            }   
        }
    }
    image=croppedimage;
    cout<<"filter hasbeen applied successfully\n\n";
}

void Purple()
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            image(i, j, 0) = min(255, (int)(image(i, j, 0) * 1.2));
            image(i, j, 1) = max(0, (int)(image(i, j, 1) * 0.5));
            image(i, j, 2) = min(255, (int)(image(i, j, 2) * 1.4));
        }
    }
    cout<<"filter hasbeen applied successfully\n\n";
}

void blurimages(){
    
    // Image newimg(image.width,image.height);
    // Image newimage(image.width,image.height);
    // int radius;cout<<"Enter radius: \n";
    // cin>>radius;

    //  if (radius<0 || radius >24){
    //     cout<<"invalid input\n";
    //     return ;

    // }
    
    // for(int i=0;i<image.width;i++){
    //     for (int j=0;j<image.height;j++){
    //         int nwidth=0,sumr=0,sumg=0,sumb=0,count=0;
    //         for(int ki=-radius;ki<=radius;ki++){
              
    //             nwidth=i+ki;
    //             if (nwidth>=0 && nwidth<image.width) {
    //                 sumr+=image.getPixel(nwidth,j,0);
    //                 sumg+=image.getPixel(nwidth,j,1);
    //                 sumb+=image.getPixel(nwidth,j,2);
    //                 count++;
    //             }
    //         }
    //         newimg.setPixel(i,j,0,sumr/count);
    //         newimg.setPixel(i,j,1,sumg/count);
    //         newimg.setPixel(i,j,2,sumb/count);
                
    //     }
    // }
    // for(int i=0;i<image.width;i++){
    //     for (int j=0;j<image.height;j++){
    //         int nheight=0,sumr=0,sumg=0,sumb=0,count=0;
            
    //         for(int kj=-radius;kj<=radius;kj++){
    //             nheight=j+kj;
    //             if(nheight>=0 && nheight<image.height){
    //                 sumr+=newimg.getPixel(i,nheight,0);
    //                 sumg+=newimg.getPixel(i,nheight,1);
    //                 sumb+=newimg.getPixel(i,nheight,2);
    //                 count++;
    //             }
    //         }
                
    //         newimage.setPixel(i,j,0,sumr/count);
    //         newimage.setPixel(i,j,1,sumg/count);
    //         newimage.setPixel(i,j,2,sumb/count);
                
    //     }
    // }
    // image=newimage;
    // cout<<"filter hasbeen applied successfully\n\n";

    Image newimg(image.width,image.height);
    int radius;cout<<"Enter radius: \n";
    cin>>radius;
    if (radius<0 || radius >24){
        cout<<"invalid input\n";
        return ;

    }
    
    for(int i=0;i<image.width;i++){
        for (int j=0;j<image.height;j++){
            int nwidth=0,nheight=0,sumr=0,sumg=0,sumb=0,count=0;
            for(int ki=-radius;ki<=radius;ki++){
                for(int kj=-radius;kj<=radius;kj++){

                    nwidth=i+ki;
                    nheight=j+kj;
                    if ((nwidth>=0 && nwidth<image.width) && (nheight>=0 && nheight<image.height)){
                        sumr+=image.getPixel(nwidth,nheight,0);
                        sumg+=image.getPixel(nwidth,nheight,1);
                        sumb+=image.getPixel(nwidth,nheight,2);
                        count++;
                    }

                }
            }
            newimg.setPixel(i,j,0,sumr/count);
            newimg.setPixel(i,j,1,sumg/count);
            newimg.setPixel(i,j,2,sumb/count);
        }
    }
    image=newimg;
    cout<<"filter hasbeen applied successfully\n\n";
}

void infraredphoto(){
    for(int i=0;i<image.width;i++){
        for(int j=0;j<image.height;j++){
            int avg=0;
            avg=(image.getPixel(i,j,0)+image.getPixel(i,j,1)+image.getPixel(i,j,2))/3;
            image.setPixel(i,j,0,255);
            image.setPixel(i,j,1,255-avg);
            image.setPixel(i,j,2,255-avg);
        }
    }
    cout<<"filter hasbeen applied successfully\n\n";

}

void Skewing()
{
    double angledegrees;
    cout << "Enter the skew angle in degrees (-89 to 89): ";
    cin>>angledegrees;
    int W=image.width;
    int H=image.height;
    double rad=angledegrees*(M_PI/180.0);
    int maxshift=static_cast<int>(H-1*(tan(rad)));
    int NewWidth=W+abs(maxshift);
    int NewHeight=H;
    Image NewImage=Image(NewWidth,NewHeight);
    for (int y= 0; y < NewWidth; y++)
    {
        for (int x = 0; x < NewHeight; x++)
        {
            NewImage(y, x, 0) = 255;
            NewImage(y, x, 1) = 255;
            NewImage(y, x, 2) = 255;
        }
    }
    for (int y = 0; y < H; y++)
    {
        int offset=static_cast<int>((H-1-y)*tan(rad));
        for (int x = 0; x < W; x++)
        {
            int NewX=x+offset;
            if (NewX>=0&&NewX<NewWidth)
            {
                NewImage(NewX, y, 0) = image(x, y, 0);
                NewImage(NewX, y, 1) = image(x, y, 1);
                NewImage(NewX, y, 2) = image(x, y, 2);
            }
        }
    }
   image=NewImage; 
   cout<<"filter hasbeen applied successfully\n\n";
}

void Oilpainting()
{
    int radius=3;
    int NumLevels=20;
    int W=image.width;
    int H=image.height;
    Image ResultImage=Image(W,H);
    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            int CountBucket[100]={0};
            int SumR[100]={0};
            int SumG[100]={0};
            int SumB[100]={0};
            for (int ny = max(0,y-radius); ny <= min(H-1,y+radius); ny++)
            {
                for (int nx = max(0,x-radius); nx <= min(W-1,x+radius); nx++)
                {
                    int r=image(nx,ny,0);
                    int g=image(nx,ny,1);
                    int b=image(nx,ny,2);
                    int intesity=(r+g+b)/3;
                    int bucket=(intesity*NumLevels)/256;
                    if (bucket>=NumLevels)
                    {
                        bucket=NumLevels-1;
                    }
                    CountBucket[bucket]++;
                    SumR[bucket]+=r;
                    SumG[bucket]+=g;
                    SumB[bucket]+=b;
                }
                
            }
        int maxcount=0;
        int maxbucket=0;
        for (int i = 0; i < NumLevels; i++)
        {
            if (CountBucket[i]>maxcount)
            {
                maxcount=CountBucket[i];
                maxbucket=i;
            } 
        }
        ResultImage(x,y,0)=SumR[maxbucket]/maxcount;
        ResultImage(x,y,1)=SumG[maxbucket]/maxcount;
        ResultImage(x,y,2)=SumB[maxbucket]/maxcount;
        }
    }
    image=ResultImage;
    cout<<"filter hasbeen applied successfully\n\n";
}

