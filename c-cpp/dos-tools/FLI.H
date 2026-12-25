void far pascal TreatFrame(void *Buffer,unsigned Chunks)
/*this is the 'workhorse' routine that takes a frame and put it on the screen }
/*chunk by chunk */
/* NO LABELS IN C/C++ INLINE ASSEMBLY...
  Color_Loop, Copy_Bytes, Copy_Bytes2, Exit, Fli_Black, Fli_Brun, Fli_Color,
  Fli_Copy, Fli_Lc, Fli_Loop, Jump_Over, Line_Loop, Line_Loop2, Next_Line,
  Next_Line2, Pack_Loop, Pack_Loop2;    */
{
 asm {
  cli                                            /*disable interrupts */
  push ds
  push es
  lds  si,Buffer                                 /*let DS:SI point at the frame to be drawn */
 }
Fli_Loop:                                        /*main loop that goes through all the chunks in a frame */
 asm {
  cmp  Chunks,0                                  /*are there any more chunks to draw? */
  je   Exit
  dec  Chunks                                    /*decrement Chunks for the chunk to process now */
  mov  ax,[word ptr ds:si+4]                     /*let AX have the ChunkType */
  add  si,6                                      /*skip the ChunkHeader */
  cmp  ax,0Bh                                    /*is it a FLI_COLOR chunk? */
  je   Fli_Color
  cmp  ax,0Ch                                    /*is it a FLI_LC chunk? */
  je   Fli_Lc
  cmp  ax,0Dh                                    /*is it a FLI_BLACK chunk? */
  je   Fli_Black
  }
  if (_AX=0x0F) goto Fli_Brun;
/*  cmp  ax,0Fh                                    /*is it a FLI_BRUN chunk? */
//  je   Fli_Brun
asm {
  cmp  ax,10h                                    /*is it a FLI_COPY chunk? */
  je   Fli_Copy
  jmp  Fli_Loop                                  /*This command should not be necessary since the program should make one - */
 }						 /*- of the other jumps */
Fli_Color:
 asm {
  mov  bx,[word ptr ds:si]                       /*number of packets in this chunk (allways 1?) */
  add  si,2                                      /*skip the NumberOfPackets */
  mov  al,0                                      /*start at color 0 */
  xor  cx,cx                                     /*reset CX */
 }
Color_Loop:
 asm {
  or   bx,bx                                     /*set flags */
  jz   Fli_Loop                                  /*/{ exit if no more packages */
  dec  bx                                        /*{ decrement NumberOfPackages for the package to process now */
  mov  cl,[byte ptr ds:si+0]                     /*{ first byte in packet tells how many colors to skip */
  add  al,cl                                     /*{ add the skiped colors to the start to get the new start */
  mov  dx,3C8h                                   /*{ PEL Address Write Mode Register */
  out  dx,al                                     /*{ tell the VGA card what color we start changing */
  inc  dx                                        /*{ at the port abow the PEL_A_W_M_R is the PEL Data Register */
  mov  cl,[byte ptr ds:si+1]                     /*{ next byte in packet tells how many colors to change */
  or   cl,cl                                     /*{ set the flags */
  jnz  Jump_Over6                                 /*{ if NumbersToChange=0 then NumbersToChange=256 */
  inc  ch                                        /*{ CH=1 and CL=0 => CX=256 */
 }
Jump_Over6:
 asm {
  add  al,cl                                     /*{ update the color to start at */
  mov  di,cx                                     /*{ since each color is made of 3 bytes (Red, Green & Blue) we have to - */
  shl  cx,1                                      /*{ - multiply CX (the data counter) with 3 */
  add  cx,di                                     /*{ - CX = old_CX shl 1 + old_CX   (the fastest way to multiply with 3) */
  add  si,2                                      /*{ skip the NumbersToSkip and NumbersToChange bytes */
  rep  outsb                                     /*{ put the color data to the VGA card FAST! */
  jmp  Color_Loop                                /*{ finish with this packet - jump back */
 }
Fli_Lc:
 asm {
  mov  ax,0A000h
  mov  es,ax                                     /*{ let ES point at the screen segment */
  mov  di,[word ptr ds:si+0]                     /*{ put LinesToSkip into DI - */
  mov  ax,di                                     /*{ - to get the offset address to this line we have to multiply with 320 - */
  shl  ax,8                                      /*{ - DI = old_DI shl 8 + old_DI shl 6 - */
  shl  di,6                                      /*{ - it is the same as DI = old_DI*256 + old_DI*64 = old_DI*320 - */
  add  di,ax                                     /*{ - but this way is faster than a plain mul */
  mov  bx,[word ptr ds:si+2]                     /*{ put LinesToChange into BX */
  add  si,4                                      /*{ skip the LinesToSkip and LinesToChange words */
  xor  cx,cx                                     /*{ reset cx */
 }
Line_Loop:
 asm {
  or   bx,bx                                     /*{ set flags */
  jz  Fli_Loop                                   /*{ exit if no more lines to change */
  dec  bx
  mov  dl,[byte ptr ds:si]                       /*{ put PacketsInLine into DL */
  inc  si                                        /*{ skip the PacketsInLine byte */
  push di                                        /*{ save the offset address of this line */
 }
Pack_Loop:
 asm {
  or   dl,dl                                     /*{ set flags */
  jz   Next_Line                                 /*{ exit if no more packets in this line */
  dec  dl
  mov  cl,[byte ptr ds:si+0]                     /*{ put BytesToSkip into CL */
  add  di,cx                                     /*{ update the offset address */
  mov  cl,[byte ptr ds:si+1]                     /*{ put BytesOfDataToCome into CL */
  or   cl,cl                                     /*{ set flags */
  jns  Copy_Bytes                                /*{ no SIGN means that CL number of data is to come - */
  mov  al,[byte ptr ds:si+2]                     /*{ put the byte to be repeated into AL */
  add  si,3                                      /*{ skip the packet */
  neg  cl                                        /*{ repeat -CL times */
  rep  stosb
  jmp  Pack_Loop                                 /*{ finish with this packet */
 }
Copy_Bytes:
 asm {
  add  si,2                                      /*{ skip the two count bytes at the start of the packet */
  rep  movsb
  jmp  Pack_Loop                                 /*{ finish with this packet */
 }
Next_Line:
 asm {
  pop  di                                        /*{ restore the old offset address of the current line */
  add  di,320                                    /*{ offset address to the next line */
  jmp  Line_Loop
 }
Fli_Black:
 asm {
  mov  ax,0A000h
  mov  es,ax                                     /*{ let ES:DI point to the start of the screen */
  xor  di,di
  mov  cx,32000                                  /*{ number of words in a screen */
  xor  ax,ax                                     /*{ color 0 is to be put on the screen */
  rep  stosw
  jmp  Fli_Loop                                  /*{ jump back to main loop */
 }
Fli_Brun:
 asm {
  mov  ax,0A000h
  mov  es,ax                                     /*{ let ES:DI point at the start of the screen */
  xor  di,di
  mov  bx,200                                    /*{ numbers of lines in a screen */
  xor  cx,cx
 }
Line_Loop2:
 asm {
  mov  dl,[byte ptr ds:si]                       /*{ put PacketsInLine into DL */
  inc  si                                        /*{ skip the PacketsInLine byte */
  push di                                        /*{ save the offset address of this line */
 }
Pack_Loop2:
 asm {
  or   dl,dl                                     /*{ set flags*/
  jz   Next_Line2                                /*{ exit if no more packets in this line */
  dec  dl                                        /**/
  mov  cl,[byte ptr ds:si]                       /*{ put BytesOfDataToCome into CL */
  or   cl,cl                                     /*{ set flags */
  js   Copy_Bytes2                               /*{ SIGN meens that CL number of data is to come - */
  mov  al,[byte ptr ds:si+1]                     /*{ put the byte to be repeated into AL */
  add  si,2                                      /*{ skip the packet }        */
  rep  stosb                                     /*                           */
  jmp  Pack_Loop2                                /*{ finish with this packet }*/
 }
Copy_Bytes2:
 asm {
  inc  si                                        /*{ skip the count byte at the start of the packet }*/
  neg  cl                                        /*{ repeat -CL times }*/
  rep  movsb
  jmp  Pack_Loop2                                /*{ finish with this packet }*/
 }
Next_Line2:
 asm {
  pop  di                                        /*{ restore the old offset address of the current line }*/
  add  di,320                                    /*{ offset address to the next line }*/
  dec  bx                                        /*{ any more lines to draw? }*/
  jnz  Line_Loop2
  jmp  Fli_Loop                                  /*{ jump back to main loop }*/
 }

Fli_Copy:
 asm {
  mov  ax,0A000h
  mov  es,ax                                     /*{ let ES:DI point to the start of the screen }*/
  xor  di,di
  mov  cx,32000                                  /*{ number of words in a screen }*/
  rep  movsw
  jmp  Fli_Loop                                  /*{ jump back to main loop }*/
 }
Exit:
 asm {
  sti                                            /*{ enable interrupts */
  pop  es
  pop  ds
 }
}

