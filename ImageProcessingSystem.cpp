#include "Image_Class.h"
#include <iostream>
using namespace std;
// SHADOW

void Grayscale(Image& image);
void FlipImage (Image& image);

int main()
{
    cout << "write image name and it extintion\n";
    string n; cin >> n;
    Image image(n);

    cout << "[1] for Grayscale\n[2] for FlipImage\n";
    char c; cin >> c;
    if (c == '1')
    {
        Grayscale(image);
    }
    else if (c == '2')
    {
        FlipImage(image);
    }
    else
    {
        cout << "Try Again Later\n";
    }
    
    if (image.saveImage("GR4.jpg"))
    {
        cout << "Your image has been saved successfully\n";
    }
    

return 0;
}

void Grayscale(Image& image)
{
    for (int w = 0; w < image.width ;++w)
    {
        for (int h = 0; h < image.height ;++h)
        {
            int avr = 0;
            for (int p = 0; p < 3 ;++p)
            {
                avr += image(w,h,p);
            }
            avr /= 3;
            for (int p = 0; p < 3 ;++p)
            {
                image.setPixel(w,h,p,avr);
            }
        }
    }
}

void FlipImage(Image& image)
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
                        int holder;
                        holder = image(w,h,p);
                        image(w,h,p) = image(w,image.height-h-1,p);
                        image(w,image.height-h-1,p) = holder;
                    }
                }
            }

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
                        int holder;
                        holder = image(w,h,p);
                        image(w,h,p) = image(image.width-w-1,h,p);
                        image(image.width-w-1,h,p) = holder;
                    }
                }
            }

        return;
        }
        else
        {
            cout << "Invalid choice\n";
        }
    }
}