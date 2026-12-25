class ODrawData {
  long ax,az,tz,tx;
  int sx;
  byte object;
  ODrawData(long aax,long aaz,long atz,long atx,int asx,byte aobject) {
    set(aax,aaz,atz,atx,asx,aobject);
  }
  void set(long aax,long aaz,long atz,long atx,int asx,byte aobject) {
    ax = aax;
    az = aaz;
    tz = atz;
    tx = atx;
    sx = asx;
    object = aobject;
  }
}
