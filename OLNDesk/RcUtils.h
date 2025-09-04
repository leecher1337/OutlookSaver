#ifndef RcUtils_H
#define RcUtils_H

    BOOL
    BitmapFromPNGResource(
        UINT        pngResourceID, 
        HBITMAP     *phbm
        );

    BOOL
    BitmapFromJPGFile(
        LPCWSTR     JPGFile, 
        HBITMAP     *phbm,
        IPicture    **ppPicture
        );
    BOOL
    BitmapFromJPGFile2(
        LPCWSTR     JPGFile, 
        HBITMAP     *phbm
        );

#endif  //  RcUtils_H
