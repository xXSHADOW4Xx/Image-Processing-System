int newwidth;
    cout<<"Enter the new width: \n"; 
    cin>>newwidth;

    cout<<"Enter the new height: "; 
    int newheight;cin>>newheight;

    int orgwidth=img.width;
    int orgheight=img.height;
    
    Image newimg (newwidth,newheight);
    double ratiowid=double(orgwidth)/newwidth;
    double ratioheig=double(orgheight)/newheight;
    for(int i=0;i<newwidth;i++){
        for(int j=0;j<newheight;j++){
            int orgI=i*ratiowid;
            int orgJ=j*ratioheig;
            for(int k=0;k<3;k++){
                newimg(i,j,k)=img(orgI,orgJ,k);
                // newimg.setPixel(i,j,k,mario.getPixel(orgI,orgJ,k));
            }
        }
    }