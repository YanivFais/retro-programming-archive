#include <ct-voice.h>

int main(int argc,char *argv[])
{
  VOC trump(argv[1]);
  SB pro;
  if (argc!=2)
  {
    printf("%s\n","Usage: DEMO [d:\path\]filename.voc");
    return 1;
  }
    trump.Play();
    trump.Wait();
    return 0;
}
