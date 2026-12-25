#include <mcga.h>
#include <fcntl.h>
void load(char *name)
{
    unsigned int x,y,i;
    unsigned char row[320];
    fstream File(name,ios::in|ios::binary);
    File.read((unsigned char *)&x,7);
    for (y=0;y<=200;y++) {
      File.read((unsigned char *)&row,320);
      for (x=0;x<320;x++)
	setpixel(x,y,row[x]);
    }
    File.close();
}
