#include <mcga.h>
#include <conio.h>
#include <fstream.h>
#include <fcntl.h>
void main(void)
{
 PCXHeader PcxH;
 setgraphmode(0x13);
 while (!kbhit())
   box(rand()%320,rand()%200,rand()%320,rand()%200,rand()%256);
//   box(0,0,320,200,1);
 PcxH.Signature=10;
 PcxH.Version=5;
 PcxH.Encoding=1;
 PcxH.BitsPerPixel=8;
 PcxH.XMin=0;
 PcxH.YMin=0;
 PcxH.XMax=319;
 PcxH.YMax=199;
 PcxH.HRes=0;
 PcxH.VRes=0;
 int x,y;
 for (x=0;x<48;PcxH.Palette[x]=0,x++);
 PcxH.Reserved=0;
 PcxH.Planes=1;
 PcxH.BytesPerLine=320;
 PcxH.PaletteType=1;
 for (x=0;x<58;PcxH.Filler[x]=0,x++);
 fstream pcxf("test.pcx",ios::out|ios::binary);
 pcxf.write((unsigned char *)&PcxH,sizeof(PcxH));
 unsigned char color,scolor,times=255;
 pcxf.write((unsigned char *)&times,1);
 color=getpixel(63,0);
 for (y=0;y<200;y++)
   for (x=0;x<319;x--) {
     if ((y==0)&&(x==0)) x=63;
     for (scolor=getpixel(x,y),times=0;(times<64)&&(scolor==color)&&(x<320);x++,times++) {
       scolor=color;
       color=getpixel(x,y);
     }
     times--;
     if (x!=320) times=255;
     else        times=197;
     pcxf.write((unsigned char *)&color,1);
     pcxf.write((unsigned char *)&times,1);
   }

 for (x=0;x<255;x++) {
   getrgbcolor(x,color,scolor,times),
   pcxf.write((unsigned char *)&color,1);
   pcxf.write((unsigned char *)&scolor,1);
   pcxf.write((unsigned char *)&times,1);
 }
 pcxf.close();
 setgraphmode(0x3);
}