#ifndef FILTERS_H
#define FILTERS_H
#pragma once
#define _USE_MATH_DEFINES
#include "Image_Class.h"
#include <vector>
#include <cmath>

using namespace std;

#endif // FILTERS_H

inline void applyGrayscale (Image &image)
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
}

inline void applyBlackAndWhite (Image &image)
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
}

inline void applyInvert (Image &image)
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
}

inline void applyFlip (Image &image, bool ans)
{

    if (ans)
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
    }
    else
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
    }
}
inline void applyRotate (Image &image, int degree)
{
    Image image2;
    if (degree == 180) {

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
        return;
    }
}
inline void applyBrightness (Image &image, bool ans)
{
    if (ans)
    {
        for (int i = 0; i < image.width; i++)
        {
            for (int j = 0; j < image.height; j++)
            {
                for (int k = 0; k < 3; k++)
                {
                    image(i, j, k) = min(255, (int)(image(i, j, k) * 1.5));
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < image.width; i++)
        {
            for (int j = 0; j < image.height; j++)
            {
                for (int k = 0; k < 3; k++)
                {
                    image(i, j, k) = max(0, (int)(image(i, j, k) * 0.5));
                }
            }
        }
    }
}
inline void applyResizing (Image &image, int newwidth, int newheight)
{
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
}
inline void applyMerge (Image &image,Image image2)
{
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
}
inline void applyDetectEdges (Image &image)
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
}
inline void applyCroping (Image &image,int x, int y, int W, int H)
{
    Image cropprdimage(W,H);
    for (int i = 0; i < W; i++)
    {
        for (int j = 0; j < H; j++)
        {
            for (int k = 0; k < image.channels; k++)
            {
                cropprdimage(i,j,k) = image(i+x,j+y,k);
            }
        }
    }
    image = cropprdimage;
}
inline void applyBlur (Image &image, int radius)
{
    Image newimg(image.width,image.height);
    Image newimage(image.width,image.height);

    for(int i=0;i<image.width;i++){
        for (int j=0;j<image.height;j++){
            int nwidth=0,sumr=0,sumg=0,sumb=0,count=0;
            for(int ki=-radius;ki<=radius;ki++){

                nwidth=i+ki;
                if (nwidth>=0 && nwidth<image.width) {
                    sumr+=image.getPixel(nwidth,j,0);
                    sumg+=image.getPixel(nwidth,j,1);
                    sumb+=image.getPixel(nwidth,j,2);
                    count++;
                }
            }
            newimg.setPixel(i,j,0,sumr/count);
            newimg.setPixel(i,j,1,sumg/count);
            newimg.setPixel(i,j,2,sumb/count);

        }
    }

    for(int i=0;i<image.width;i++){
        for (int j=0;j<image.height;j++){
            int nheight=0,sumr=0,sumg=0,sumb=0,count=0;

            for(int kj=-radius;kj<=radius;kj++){
                nheight=j+kj;
                if(nheight>=0 && nheight<image.height){
                    sumr+=newimg.getPixel(i,nheight,0);
                    sumg+=newimg.getPixel(i,nheight,1);
                    sumb+=newimg.getPixel(i,nheight,2);
                    count++;
                }
            }

            newimage.setPixel(i,j,0,sumr/count);
            newimage.setPixel(i,j,1,sumg/count);
            newimage.setPixel(i,j,2,sumb/count);

        }
    }

    image=newimage;
}
inline void applySunlight (Image &image)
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
}
inline void applyDenDen (Image &image)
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
}
inline void applyPurple (Image &image)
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
}
inline void applyInfrared (Image &image)
{
    for(int i=0;i<image.width;i++){
        for(int j=0;j<image.height;j++){
            int avg=0;
            avg=(image.getPixel(i,j,0)+image.getPixel(i,j,1)+image.getPixel(i,j,2))/3;
            image.setPixel(i,j,0,255);
            image.setPixel(i,j,1,255-avg);
            image.setPixel(i,j,2,255-avg);
        }
    }
}
inline void applySkewing (Image &image, double angledegrees)
{
    int W=image.width;
    int H=image.height;
    double rad=angledegrees*(M_PI/180.0);
    int maxshift=static_cast<int>(ceil((H-1)*(tan(rad))));
    int NewWidth=W+static_cast<int>(ceil(abs(maxshift)));
    int NewHeight=H;
    Image NewImage=Image(NewWidth,NewHeight);
    for (int y= 0; y < NewHeight; y++)
    {
        for (int x = 0; x < NewWidth; x++)
        {
            NewImage(x, y, 0) = 255;
            NewImage(x, y, 1) = 255;
            NewImage(x, y, 2) = 255;
        }
    }
    int shiftbase=static_cast<int>(ceil(max(0,-maxshift)));
    for (int y = 0; y < H; y++)
    {
        int offset=static_cast<int>((H-1-y)*tan(rad));
        for (int x = 0; x < W; x++)
        {
            int NewX=x+offset+shiftbase;
            if (NewX >=0 && NewX < NewWidth)
            {
                NewImage(NewX, y, 0) = image(x, y, 0);
                NewImage(NewX, y, 1) = image(x, y, 1);
                NewImage(NewX, y, 2) = image(x, y, 2);
            }
        }
    }
    image=NewImage;
}
inline void applyOilPainting (Image &image)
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
}

